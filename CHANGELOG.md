# Changelog

Notable changes to `kurono`. Format based on
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/); this project follows
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [2.2.0] — 2026-12-04

### Added

- Favourites. `l` adds the selected track to favourites or removes it; on an
  album, artist or directory it adds the tracks not yet in favourites, or
  removes them all when every one is, after asking when that is more than one
  track. In Now playing it acts on the playing track. Favourite tracks show
  `♥` in the Library, Directories and Playlists track lists. Favourites are the
  playlist `favorites` (`favorites.m3u8` in `KURONO_PLAYLIST_DIR`), listed
  under `Queue` once it exists, and play and edit like any playlist. If you
  followed the v2.1.0 advice and keep a playlist called `Favorites`, rename
  `Favorites.m3u8` to `favorites.m3u8`; on a case-insensitive playlist
  directory (an SD card or portable player) the two names are already the
  same file.

### Changed

- Track lists in Library, Directories and Playlists start two columns in, to
  keep room for the favourite marker.

## [2.1.0] — 2026-11-05

### Added

- Saved playlists in the Playlists view: the sources column lists `Queue`
  first, then every `.m3u8` file in `KURONO_PLAYLIST_DIR`, and selecting
  one shows its tracks. `enter` on a playlist replaces the queue and plays
  it; `enter` on one of its tracks starts there. `a` appends a playlist, or
  one of its tracks, to the queue. `d` removes a track from a saved
  playlist. Playlists are kept in Library order without duplicates.
- `w` saves the queue as a playlist under a name typed in the status bar
  (`.m3u8` is added; an existing name asks `(y/N)` before overwriting; an
  empty queue is refused). `t` adds the selected track, album or directory
  to a playlist, from Library, Directories or Playlists: the prompt offers
  the last playlist used, `tab` cycles the existing names, and a new name
  creates one. `d` on a playlist deletes it after `(y/N)`.
- The queue and its position are restored at startup, from
  `$XDG_STATE_HOME/kurono/queue.m3u8`.

### Changed

- The Playlists sources column takes focus: `←`/`→` move between it and
  the track list.
- A relative `KURONO_PLAYLIST_DIR` resolves against the working directory.
- Settings and `--paths` mark a missing playlist directory `(missing)`.
- The decode buffer's size is confirmed rather than guessed: measured over
  12 h in 8 listening sessions, its lowest headroom was 2.69 s of 2.73 s,
  with no underruns during steady playback. The size is unchanged.

## [2.0.0] — 2026-10-12

### Added

- Library view, the default: an artist column narrows an album-grouped
  track list, with the selected track's details beside it. `←`/`→` move
  between the artist column and the track list; `f` hides or shows the
  artist column. `enter` or `a` on an album heading plays or queues the
  tracks listed under it.
- Playlists view: the queue in its own column, with the details of the
  entry under the cursor beside it. `enter` plays the entry, `d` removes
  it, `C` clears the queue, `K`/`J` move it.
- Now playing view: details of the playing track.
- Settings view: the effective configuration, read-only.
- `?` opens help, like `h`. Page keys (`pgup`, `pgdn`, `home`, `end`) work
  in every list.

### Changed

- The number keys select five views: `1` Library, `2` Directories, `3`
  Playlists, `4` Now playing, `5` Settings (`1`-`3` were Directory, Artists
  and Album Artists). `tab` cycles all five.
- `v` goes to the Playlists view and back instead of opening a pane over
  the browser.
- `d` and `C` act only in the Playlists view, where the entry they act on
  is visible.
- The help overlay lists the keys of the view it was opened from.
- The Artists view is now the artist column of the Library view.
- `/` filters the focused Library column as you type, from any view.
  `enter` keeps the filter, `esc` clears it, `ctrl-c` clears it and a
  second `ctrl-c` quits. It replaces search, which jumped to a result.

### Removed

- The Album Artists view. Every track is still reachable under its own
  artist, and the album artist tag is still shown in the track details and
  matched by the Library filter.
- The queue pane. The queue is the Playlists view.

## [1.3.1] — 2026-10-09

### Fixed

- Seeking at the instant playback was paused or resumed could reset the
  playback buffer while the audio thread was still reading it, corrupting
  playback state. Seeks now wait for the audio thread in that window, and
  still return immediately while paused.

## [1.3.0] — 2026-10-02

### Changed

- The exit summary gains a second line with the decode buffer's
  steady-state headroom, so dropouts can be judged against real use rather
  than start-up.
- At the end of the queue the player now waits up to 5 s rather than 3 s for
  the buffer to drain before giving up on a stalled device. On 44.1 kHz
  devices the old bound was within one redraw tick of the buffer's length
  and could cut the last track short.

### Fixed

- Gapless playback of Ogg Vorbis files no longer leaves up to about 2 ms of
  silence at each track boundary.

## [1.2.0] — 2026-09-23

### Added

- `--play FILE --null-sink` runs the headless playback diagnostics without an
  audio device, so seeking and teardown can be checked under a sanitiser on a
  machine with no sound server.
- `--play FILE --null-sink --fault MS` simulates a decode error mid-track, to
  check that a failing file is reported and skipped rather than fatal.

### Fixed

- Losing the audio device (unplugged, or the output stalling) at the moment a
  track was starting or a paused track was seeking could let the recovery and
  the decoder reset the same playback buffer at once, corrupting playback
  state. Recovery now waits for the play or seek to finish first.

## [1.1.0] — 2026-09-15

### Changed

- The cursor now stays centred in every list — the browser's main column,
  the queue pane, and search results — instead of riding to the edge of the
  viewport and pinning there. The first and last half-viewport are the
  exception: there are no rows past the ends to centre against, so the
  cursor rides out of the centre there, same as most terminal file managers.
- A single step up or down at the top or bottom of a list now wraps to the
  other end, instead of stopping there. A page up/down still clamps at the
  end rather than wrapping. Accepted cost: holding the arrow key down at the
  end of a list now runs off the end and continues from the top, since
  nothing distinguishes a held key from repeated presses.
- Search results beyond the 200-row cap are no longer the library-wide top
  200 by relevance; they are the first 200 matches in scan order, ranked
  among themselves. Every query whose matches fit within 200 — the common
  case, including every two-token search — is unaffected.

### Fixed

- Search latency on a broad first keystroke: roughly 53 ms down to roughly
  1.5 ms at 100,000 tracks, measured on disk. Selective queries were already
  fast and are unchanged.
- A track whose file changed on disk (retagged, re-muxed, or just touched)
  now keeps its library id across a rescan instead of getting a new one. A
  queued track could previously lose its title and duration in the queue
  pane after a rescan, or be reported as "no library entry" when jumped to.

## [1.0.1] — 2026-08-28

### Fixed

- Text too long for its column now ends in `…` instead of stopping mid-word as
  if it were complete. Applies everywhere text is drawn into a bounded width:
  browser columns, the queue pane, search results, the header and the help
  overlay. Very narrow fields still cut silently, where the marker would take
  more of the field than the text.
- The header now keeps the view indicator visible while a track is playing;
  the title takes the remaining width.
- The search prompt no longer draws over the last row of a full column; it
  shares the status bar with the mode indicator while searching. A status
  message moves there too, for the same reason.
- A status message now clears itself after three seconds, so the clock, volume
  and shuffle/repeat indicators come back on their own. Sharing the status bar
  with them made a message that never expired a readout that never returned.

## [1.0.0] — 2026-08-21

First release. Everything below is new, so this entry describes what `kurono`
*is* rather than replaying the 45 commits that built it — nobody upgraded
through those.

### Playback

- Standalone audio path: `kurono` demuxes, decodes and resamples with ffmpeg
  and drives the output device itself. No daemon, no MPD protocol, no external
  player process.
- Three threads with a lock-free single-producer/single-consumer ring between
  the decoder and the audio callback. The callback never allocates, never
  locks and never blocks; an underrun plays silence and is recorded rather than
  waited on.
- Gapless transitions. The next track is opened and decoding before the
  current one ends, so album boundaries have no silence and no click. Exact on
  lossless formats; approximate on lossy ones, where encoder padding is not yet
  compensated.
- Seek, with an explicit flush handshake so the ring and the frame counters
  can never disagree about what has been played. Seeking while paused is
  handled as its own case.
- Volume, mute, shuffle, and repeat off/all/one.
- Device-loss detection and an automatic reopen ladder, so suspending or
  switching an audio device does not end playback.
- Playback position is counted from frames actually consumed by the device,
  never from the decoder, which runs up to two seconds ahead.

### Library

- SQLite index of the music tree, built with TagLib, stored as a derived cache
  under `$XDG_CACHE_HOME`. It is never written inside the music directory.
- Warm rescans compare size and mtime per file and skip everything unchanged,
  which makes them `stat`-bound.
- Full-text search over the whole library through FTS5, ranked, updating as
  you type. Raw input is escaped into a MATCH string that always parses.
- Multiple music roots, `:`-separated. Roots that do not exist are reported
  rather than silently skipped.
- Directory pruning by name through `KURONO_IGNORE_DIRS`.
- Corruption recovery: a database that fails to open, or that was built
  against different music roots, is deleted and rebuilt.
- Per-file failures are never fatal. A corrupt tag or unsupported codec is
  reported and skipped, during both scanning and playback.

### Interface

- Three-column browser with Directory, Artists and Album Artists views — the
  same widget fed by different queries, not separate screens.
- A queue you can reorder and edit while it plays, in a pane that keeps the
  transport keys live.
- Search overlay, help overlay generated from the binding tables themselves,
  and a settings menu.
- Truecolor theme with every colour behind a named slot; no colour is written
  into drawing code.
- Every key resolves through a per-mode binding table to a named action, which
  is what will make them remappable from a config file.
- `epoll` over the terminal, signals, a repaint timer and the engine's pipe, so
  the interface stays responsive while a track opens or a scan runs.

### Build and tooling

- `make` targets for release, debug, ASan+UBSan, TSan, `-fanalyzer`, and five
  standalone test binaries that run with no device, no terminal and no music.
- `make check` enforces three architectural invariants with grep: the layering
  rule, the single legal `ring_reset` call site, and the no-literal-colours
  rule.
- Header dependency tracking, so editing a header rebuilds exactly what
  included it.

### Known limitations

- Linux only, deliberately. `epoll`, `inotify`, `signalfd` and `timerfd` are
  used directly and there is no portable fallback.
- Gapless playback is exact on MP3 (with a LAME/Xing header), Opus and Ogg
  Vorbis, verified against ffmpeg 8.1 (Fedora). AAC in M4A keeps about 5-8 ms
  of encoder padding at the end of each track. Files without encoder-delay
  metadata (raw AAC, MP3 without a LAME header) play with the encoder's
  padding, a few tens of milliseconds. When a file's sample rate differs from
  the output device's, boundaries are exact to within 1 frame.
- Configuration is environment variables only; `KURONO_CONFIG` is reserved but
  unread.
- The queue is not visible while browsing; `v` switches to the Playlists view
  and back.
- Settings is read-only until v2.4.0.
- Holding a single-step cursor key at the end of a list runs off the end and
  continues from the other side, because nothing distinguishes a held key from
  repeated presses. Page keys clamp and can be used to stop at an end.
- A filtered listing shows at most 200 matching tracks, the first 200 in scan
  order, marked `200+`; the last album under the cap may be partial.
- In the Library's All listing a compilation lists as one group per
  performer, because grouping is by track artist.
- Filtering with an artist selected takes about 14 ms per keystroke at
  100,000 tracks with an artist of about 2,800 tracks (release build). It is
  unnoticeable at typical library sizes.
- Playlists are `m3u8` only; `.m3u`, `.xspf` and `.pls` files are not read.
- A saved playlist has no custom order: `K`/`J` reorder only the queue. To
  change a playlist, load it, edit the queue and `w` over the same name,
  which still saves it sorted.
- Playlists cannot be renamed (load it, `w` a new name, `d` the old one).
- Changing a playlist rewrites it in kurono's form: sorted, deduplicated,
  comments and `#EXTINF` lines from other programs dropped, entries relative.
  A playlist with lines kurono cannot read, or a symlinked one, is read-only.
- The queue is saved on exit, so a crash loses that session's queue
  changes; shuffle and repeat are not restored.
- Favourites edited outside kurono show only after kurono next changes
  favourites, or after a restart.
- The `♥` marker has no ASCII fallback until the v2.4.0 config file.
- On a case-insensitive playlist directory a playlist named `Favorites` is the
  favourites file but is listed in its sorted place, not under `Queue`.

[Unreleased]: https://gitlab.com/tri282/kurono/-/compare/v2.2.0...main
[2.2.0]: https://gitlab.com/tri282/kurono/-/compare/v2.1.0...v2.2.0
[2.1.0]: https://gitlab.com/tri282/kurono/-/compare/v2.0.0...v2.1.0
[2.0.0]: https://gitlab.com/tri282/kurono/-/compare/v1.3.1...v2.0.0
[1.3.1]: https://gitlab.com/tri282/kurono/-/compare/v1.3.0...v1.3.1
[1.3.0]: https://gitlab.com/tri282/kurono/-/compare/v1.2.0...v1.3.0
[1.2.0]: https://gitlab.com/tri282/kurono/-/compare/v1.1.0...v1.2.0
[1.1.0]: https://gitlab.com/tri282/kurono/-/compare/v1.0.1...v1.1.0
[1.0.1]: https://gitlab.com/tri282/kurono/-/compare/v1.0.0...v1.0.1
[1.0.0]: https://gitlab.com/tri282/kurono/-/tags/v1.0.0
