/* SPDX-License-Identifier: GPL-3.0-or-later */

#ifndef KURONO_UI_TUI_H
#define KURONO_UI_TUI_H

#include <stdint.h>

#include "browser.h"
#include "keymap.h"   /* UiMode, for the mode-stack accessors below */
#include "layout.h"   /* TuiLayout, for tui_layout() */

/*
 * ui/tui.c owns the terminal: it is the only translation unit that
 * defines TB_IMPL, and the only one that calls a tb_* function. Everything
 * it needs about the running player arrives in a TuiModel filled by
 * main.c, so tui.c calls into neither audio/ nor library/ -- the
 * dependency arrow points one way even though CLAUDE.md would permit the
 * other (ui/ may call audio/). Keeping it out means phase 12 can hand the
 * browser the same struct without untangling engine calls from draw code.
 */

/*
 * TuiList: one region's rows (design II.5). `scroll` is used as given
 * for MAIN, FACET and INFO; tui.c centres PARENT, QUEUE and SOURCES on
 * the cursor itself. A cursor >= n marks no row. `fav*` is filled by
 * main.c and read only by the draw code; tui.c calls neither the
 * favourites set nor the database.
 */
typedef struct {
  const BrowserRow *    rows;
  size_t                n, cursor, scroll;
  int                   playing;    /* row overdrawn in STYLE_PLAYING, -1 for none */
  const char *          empty;      /* drawn dim when n == 0; may be NULL */
  int                   capped;     /* MAIN filter hit DB_MATCH_CAP: `200+` (design IV.5) */
  int                   centre;     /* centre each row (Now playing) */
  int                   fav_col;    /* reserve LAYOUT_FAV_COL_W cells left of every row */
  const unsigned char * fav;        /* fav[k] != 0: row fav_first + k is a favourite */
  size_t                fav_first, fav_n;
} TuiList;

/*
 * What the status bar and header show. main.c fills one of these per
 * repaint from the Player it already owns. Every pointer may be NULL and
 * every count may be zero -- an idle player with no device is the normal
 * phase-11 case, not an error.
 */
typedef struct {
  const char * now_playing;   /* NULL when nothing is loaded */
  const char * message;       /* device state / last error, may be NULL */
  int64_t      pos_ms;
  int64_t      dur_ms;        /* <= 0 when unknown */
  int          playing;
  int          paused;
  int          shuffle;
  int          repeat;        /* 0 off, 1 all, 2 one */
  int          volume_pct;
  int          muted;

  /* One list per region role (design II.5); tui.c draws whichever roles
     the current layout allocated. Rows are borrowed until the next
     repaint. */
  TuiList         list[ROLE_COUNT];

  /* Header text when idle (design II.8); NULL draws the program name. */
  const char *    crumb;

  /* DESIGN.md XI.5's first-run state: MAIN is an empty index, so the
     draw adds the music directory and the variable that changes it. */
  int             library_empty;

  /* The resolved music directory, for library_empty. Borrowed from
     Config; NULL on a run with no root. */
  const char *    music_dir;

  /* DESIGN.md XI.6: a visible underrun counter is worth more than any
     amount of reasoning about whether underruns are happening. Shown
     only when non-zero. */
  unsigned      underruns;

  /* Status bar only, never arithmetic (DESIGN.md II.2's warning). */
  uint32_t      rate;
  int           internal_format;
  uint32_t      internal_channels;
} TuiModel;

int  tui_init(void);
void tui_shutdown(void);
int  tui_active(void);

/*
 * The input mode stack (amendment-04-input-modes.md decision 3). The
 * stack itself is file-scope in tui.c and nothing outside writes it --
 * main.c reads the top and asks for a change through these two calls,
 * which is what keeps input routing inside ui/.
 *
 * ui_mode returns the top of the stack; MODE_NORMAL when nothing is
 * pushed, and never anything else at depth 1.
 *
 * ui_mode_toggle pushes `m` if it is not already on top and pops it if it
 * is. Returns 1 when it pushed, 0 when it popped, and -1 when it refused:
 * the terminal is too small for an overlay to draw without clipping, the
 * stack is at its ceiling, or the mode is not one that can be pushed.
 * The caller reports a refusal; it is never fatal.
 *
 * ui_mode_pop pops one level, and is a no-op at depth 1 -- that is what
 * makes ACT_QUIT's "close the overlay, then quit" rule a dispatch rule
 * rather than a per-overlay binding.
 */
UiMode ui_mode(void);
int    ui_mode_toggle(UiMode m);
void   ui_mode_pop(void);

/*
 * View state (design II.1, II.7), owned by tui.c beside the mode stack.
 *
 * ui_view returns the current view. ui_view_set stores `v`, recomputes
 * the layout and marks the screen dirty; the caller validates the range.
 * ui_focus returns the role that owns the cursor: ROLE_FACET or
 * ROLE_MAIN in Library, ROLE_MAIN in Directories, ROLE_QUEUE or
 * ROLE_SOURCES in Playlists (initially ROLE_QUEUE), ROLE_COUNT (none) in Now playing and Settings.
 */
UiView     ui_view(void);
void       ui_view_set(UiView v);
RegionRole ui_focus(void);

/*
 * ui_focus_set: move focus to `r`: ROLE_FACET or ROLE_MAIN in Library,
 * ROLE_SOURCES or ROLE_QUEUE in Playlists; ignored in other views and for
 * a role the layout did not allocate. Takes the role, returns nothing.
 */
void       ui_focus_set(RegionRole r);

/*
 * ui_facet_on: 1 while the Library artist column is switched on (it may
 * still be dropped below 62 columns). ui_facet_toggle flips it and
 * recomputes the layout. Neither takes anything.
 */
int        ui_facet_on(void);
void       ui_facet_toggle(void);

/*
 * ui_filter: the Library filter text of FACET or MAIN, "" for any other
 * role; never NULL. Borrowed until the next key event. main.c reads it
 * at repaint (design IV.4).
 */
const char * ui_filter(RegionRole r);

/* ui_filter_editing: 1 while KEYCTX_FILTER is the chain (design II.7). */
int        ui_filter_editing(void);

/* Playlists prompt kinds (design P9). */
typedef enum { PROMPT_NONE = 0, PROMPT_TEXT, PROMPT_CONFIRM } PromptKind;

/* The arg of the ACT_CONFIRM tui.c dispatches when a prompt is answered;
   table rows bind ACT_CONFIRM with 0. */
#define UI_PROMPT_ACCEPTED 1

/*
 * ui_prompt_open: open a bottom-bar prompt with `question`, copied.
 * Returns 0, or -1 when the terminal is too small, a prompt is open, a
 * filter is being edited, or the mode stack is not at MODE_NORMAL (an
 * overlay's chain would hide the prompt from input). A TEXT prompt starts
 * with `initial` (NULL is empty), cursor at its end; CONFIRM ignores it.
 */
int ui_prompt_open(PromptKind k, const char * question, const char * initial);

/* ui_prompt_set_text: replace an open TEXT prompt's buffer (Tab cycling);
   ignored when no TEXT prompt is open. Truncates to the buffer. */
void ui_prompt_set_text(const char * text);

/* ui_prompt_text: the last TEXT prompt's buffer, never NULL; valid until
   the next ui_prompt_open. */
const char * ui_prompt_text(void);

void tui_get_fds(int * ttyfd, int * resizefd);

void tui_drain(void);
void tui_mark_dirty(void);
int  tui_dirty(void);

void tui_draw(const TuiModel * m);

const TuiLayout * tui_layout(void);

#endif // KURONO_UI_TUI_H
