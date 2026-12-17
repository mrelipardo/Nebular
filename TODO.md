# TODO — Nebular

Living task list from a repository scan (2026-12-17).

**Scope:** finish the ESP32-S3 refactor of the Nebular synthesizer: trustworthy
docs/repo, a real hardware definition, working firmware inputs/MIDI/audio, a
usable web editor, and tests that verify the actual modules.

Snapshot: PlatformIO firmware builds for
`4d_systems_esp32s3_gen4_r8n16`; native tests pass (11/11); KiCad schematic and
PCB files are still empty shells.

Priorities are the phase order. Sizes: **S** < 1 h · **M** ~half a day · **L**
multi-day.

## Phase 0 — Repository hygiene and docs

- [ ] **Consolidate `Docs/` and `docs/` into one directory** (M)

  The repo has both `Docs/` (`PINOUT.md`,
  `esp32-s3-pinout-documentation.md`) and `docs/` (`README.md`,
  `editor/index.html`, GitHub Pages). On case-insensitive filesystems
  (Windows/macOS) these collide. Keep a single lowercase `docs/` tree, move the
  pinout docs under it, and update links and the Pages workflow.

- [ ] **Write the real root `Readme.md`** (S)

  `Readme.md` is currently empty (the old README was moved to
  `software/legacy/README.md`). Add: what Nebular is, current hardware/firmware
  status, repository layout, build/flash/test commands
  (`pio run -e 4d_systems_esp32s3_gen4_r8n16`, `pio test -e native`), and links
  to docs, pinout, and the editor.

- [ ] **Fix the GitHub Pages workflow** (S)

  `.github/workflows/deploy-docs.yml` triggers only on `main`, but the
  repository branch is `master`, so pushes never deploy docs. Fix the branch,
  update the old Pages action versions (`configure-pages@v2`,
  `upload-pages-artifact@v1`, `deploy-pages@v1`), and validate the workflow.

- [ ] **Clean up and merge the duplicated editor HTML** (M)

  `docs/editor/index.html` contains two complete HTML documents concatenated
  (second `<!doctype html>` at line 200). The first editor also references CSS
  classes/variables (`--muted`, `.panel`, `.knob`, `.touchgrid`,
  `.toggles`, `.footer`) with no stylesheet and has unbalanced tags. Replace it
  with one coherent editor and validate it in a browser.

- [ ] **Sync `Docs/PINOUT.md`, `software/PINOUT.svg`, and `include/hal.h`** (M)

  The pinout doc is marked "generated" and conflicts with the code (for
  example it says hardware MIDI is not mapped, while `hal.h` defines
  `MIDI_IN 44`; it lists a record LED on GPIO 23 not defined in HAL; it says
  "keys 1..10" in some comments vs 12 touch pads). Make `hal.h` and the
  schematic authoritative and remove stale prose.

- [ ] **Add a docs landing page** (S)

  `docs/README.md` is one line and there is no `docs/index.md`; the Pages site
  only exposes the editor. Add a small landing page linking to the editor,
  hardware/pinout, firmware notes, and build instructions.

- [ ] **Get large binaries and duplicate backups out of git** (M)

  `software/legacy/Nebulophone schematic for DIY.bmp` is ~16 MB and
  `hardware/Nebular/Nebular-backups/*.zip` duplicates empty KiCad files.
  Decide what belongs in the repo, move historical assets to Git LFS or
  releases, and ignore local backups.

## Phase 1 — Hardware definition

- [ ] **Populate the KiCad schematic and PCB** (L)

  `hardware/Nebular/Nebular.kicad_pcb` is 78 bytes and
  `hardware/Nebular/Nebular.kicad_sch` has an empty `lib_symbols` section — both
  are empty KiCad shells (the backup zips contain the same empty files). Import
  or recreate the design from the legacy Eagle file
  (`software/legacy/nebulophone v8.brd`), the legacy schematic images, and the
  new ESP32-S3 pinout; assign footprints; run ERC and DRC; record the board
  revision.

- [ ] **Audit the ESP32-S3 pin map against the actual module** (M)

  `hal.h` targets a `4d_systems_esp32s3_gen4_r8n16` (16 MB flash / 8 MB
  PSRAM). Verify every pin against that module's datasheet/board schematic:
  - GPIO 3 is a strapping pin but is used for touch key 1 — check boot/flash
    behaviour and consider remapping;
  - GPIO 19/20 are native USB (USB MIDI), confirm they are not also driven
    externally;
  - GPIO 35–37 are typically reserved for octal PSRAM on R8 modules — check the
    generic `Docs/esp32-s3-pinout-documentation.md` against this variant;
  - GPIO 43/44 are UART0; confirm `MIDI_IN 44` does not conflict with serial
    console/programming;
  - GPIO 42 is audio; confirm the output circuit supports PDM/I2S (ESP32-S3
    has no DAC).

- [ ] **Decide the final audio output stage** (M)

  The code drives GPIO 42 as a PDM-ish output, but the hardware/audio path is
  not finalized. Decide between a filtered PDM pin or an external I2S DAC,
  update the schematic, `hal.h`, `Docs/PINOUT.md`, and `audio.cpp` together.

- [ ] **Decide which physical controls are fitted** (S)

  `hal.h` declares an encoder (47/48/41), OLED I2C (17/18), and
  `GLIDE_PIN`/`TEMPERMENT_BUTTON_PIN`/`SHIFT_BUTTON_PIN`, but none of the
  encoder, OLED, or glide/temperament input code exists yet. Decide what the
  v1.0 hardware includes, then update the schematic and HAL; remove unused pin
  definitions if they are not fitted.

## Phase 2 — Firmware correctness

- [ ] **Wire up physical buttons and controls** (M)

  `shiftbutton`, `glidebutton`, `recordbutton`, `restbutton`, and
  `tempermentbutton` are never sampled from GPIOs (only
  `SHIFT_BUTTON_PIN` is read once at boot for `oscswitch`). As a result shift,
  glide, record, and temperament do nothing in normal operation. Add a central
  input-polling module with debounced edge detection for the pins declared in
  `hal.h`, and remove the double `hal_initPins()` call (`main.cpp` +
  `keysBegin()`).

- [ ] **Implement temperament selection** (S)

  `src/shift.cpp` reads `TEMPERMENT_BUTTON_PIN` inside `tunemode` but the
  handler is literally a no-op (`// no-op ... actual mapping happens in
  GLIDE()`), and `temperment` is never assigned anywhere. Implement cycling
  through the temperament tables in `GLIDE()`, show mode on the LED/OLED, and
  test.

- [ ] **Fix MIDI note pitch mapping** (M)

  In `src/midi_synth.cpp`, `onNoteOn` maps a MIDI note to
  `kh = (note % 12) + 1`, throwing away the octave, and writes a frequency into
  the accumulator increments — but `src/dds.cpp` overwrites `increment*` from
  `frequencyouta` every audio-task tick. MIDI notes therefore do not produce
  the requested pitch. Route MIDI notes through the same key/octave/GLIDE
  frequency path used by touch keys (or make DDS respect MIDI voices) and add
  octave tests.

- [ ] **Fix note-off, voice gating, and polyphony** (M)

  `clearVoice()` sets the phase increment to zero but leaves the accumulator
  and release state untouched, so a released voice can hold a constant sample
  (DC/click) instead of going silent; `onNoteOff` also only clears global key
  flags for the last note. Add per-voice gate/envelope handling, proper
  release/attack behavior, and deterministic voice stealing; verify 1–5
  simultaneous voices.

- [ ] **Finish MIDI parsing and hardware MIDI transport** (M)

  - `midiBegin()` calls `Serial1.begin(31250)` without configuring the RX/TX
    pins; use `MIDI_IN` explicitly (and document the physical MIDI input
    circuit/opto-isolator).
  - Review running-status handling for System Common messages (0xF0–0xF7) and
    SysEx skipping in `src/midi_core.cpp`.
  - Implement or explicitly document optional handlers for pitch bend,
    program change, and MIDI start/continue/stop (currently empty weak
    defaults; only clock updates `arprate`).

- [ ] **Implement real audio output** (M)

  `audioWrite()` in `src/hal.cpp` currently thresholds the 8-bit sample
  (`v > 0x7F ? 255 : 0`) on an LEDC channel at 100 kHz despite the comment
  claiming first-order sigma-delta modulation. Replace it with a real
  high-rate sigma-delta/PDM bitstream or I2S output, remove misleading legacy
  DAC naming, and verify the resulting audio quality on the actual output
  filter.

- [ ] **Make audio task and ISR concurrency-safe** (M)

  The timer ISR (`audioISRBody`) and the core-1 audio task share many globals;
  most are not `volatile`/atomic. `vactrol.setTarget()`/`process()` runs in the
  task while `processISR()` runs in the ISR and both mutate `m_state`, and the
  ISR uses float math. Define ownership/volatile rules, use fixed-point or
  atomic snapshots in the ISR, and avoid `powf`/flash access in interrupt
  context. Also remove the blocking `delay(10)` from `RECORD()` inside the
  audio task (use timestamps instead).

- [ ] **Fix pot/control scaling in `control_manager.cpp`** (S)

  `raw_wave = analogRead(POT_WAVE_PIN)` is shifted `>> 6`, producing 0..63,
  while `WAVESELECT()` only handles `wavepot` values 0..15. Map the ADC range
  to 0..15 (or the intended 16 presets), check the alternate `oscswitch != 1`
  path, and add tests for the mapping/hysteresis.

- [ ] **Clean up HAL/blink/legacy details** (S)

  - Replace `analogWrite(VCA_LED_PIN, ...)` and `digitalWrite` mixing on the
    same LEDC-configured pin with one consistent API.
  - Remove or use `KEY_STROBE_PIN` (leftover from AVR scanning).
  - Resolve the PlatformIO `ARDUINO_USB_MODE redefined` warning and pin the
    `espressif32` platform version for reproducible builds.

- [ ] **Implement the web config editor backend or remove its placeholders** (M)

  `software/data/index.html` is a placeholder mentioning `/save`, but no
  firmware code starts LittleFS, HTTP server, or JSON config endpoints;
  `ESPAsyncWebServer-esphome` and `ArduinoJson` are listed in `platformio.ini`
  but unused. Either implement the LittleFS config load/save + GET/POST
  endpoints and serve the editor, or remove the placeholder and unused
  dependencies for now.

## Phase 3 — Web editor

- [ ] **Make `docs/editor/index.html` one working WebMIDI controller** (M)

  Keep the useful WebMIDI/touch-pad/CC editor (from the first document) or the
  NexusUI version, not both; add the missing CSS and fix the HTML nesting.
  Verify output selection, channel selection, keyboard/touch pads, and panic
  messages in Chromium.

- [ ] **Align editor CC numbers with firmware defaults** (S)

  The WebMIDI editor uses CC 20/21/22/23/24 for WAVE/LFO/ARP/SHIFT/GLIDE, while
  `globals.cpp` defaults are LFO=1, ARP=2, WAVE=3, polyphony=23 and firmware
  does not handle SHIFT/GLIDE CCs. Pick one mapping, document it, and implement
  matching handlers or make the mapping configurable in the UI.

- [ ] **Decide whether the editor is a static docs page or served from the device** (S)

  `docs/editor/` (GitHub Pages) and `software/data/index.html` (LittleFS)
  duplicate the concept. Document which one is supported and link the other to
  it, or make the device serve the same page.

## Phase 4 — Tests and verification

- [ ] **Replace tautological and copied tests with real module tests** (M)

  `test_dds_increment_formula` computes the same expression twice and cannot
  fail; `test_waveselect_mapping` hardcodes a copy of the switch instead of
  calling `WAVESELECT()`. Extract pure helpers where needed and test the real
  code paths (DDS increments, WAVESELECT, MIDI handler side effects, ADC
  mapping, GLIDE temperament tables).

- [ ] **Add tests for MIDI parser, keys, and controls** (M)

  Native tests currently exclude `midi_core`, `midi_synth`, `keys`, `audio`,
  and `hal`. Add stubs and tests for MIDI running status/note on/off/CC/clock,
  touch baseline/threshold/debounce logic, pot scaling, and record state
  transitions.

- [ ] **Add CI checks for both environments** (S)

  Run `pio test -e native` and a compile-check for
  `4d_systems_esp32s3_gen4_r8n16` on pushes/PRs (in addition to Pages deploy)
  so refactors cannot silently break the native test set or firmware build.

- [ ] **Hardware bring-up checklist** (M)

  Once hardware is populated: verify 12 touch keys and thresholds, three pots,
  glide/shift/temperament/encoder/record buttons if fitted, USB MIDI
  enumeration, hardware MIDI IN, MIDI clock sync, audio output level/noise,
  LED behavior, and power-on boot with the strap pins. Record results and pin
  revisions in `docs/`.

- [ ] **Measure CPU/RAM and audio timing** (S)

  Capture actual ISR execution time/CPU load at 31.25 kHz and the memory
  footprint of the final audio buffer/tables; document limits and any flash
  versus IRAM placement decisions.

## Parking lot (post-v1.0)

- [ ] WebSocket/Wi-Fi transport for the web editor and remote control.
- [ ] OLED UI pages (currently only I2C pins are defined; no display code).
- [ ] Multi-touch/polyphonic touch-key scanning and per-key calibration UI.
- [ ] Additional wave tables / engines and preset storage on LittleFS.
- [ ] Release firmware binaries and a tagged hardware revision through CI.

## Done / baseline (for reference)

- [x] Refactor legacy Nebulophone sketch into PlatformIO firmware with modules
  in `software/src`/`include` and legacy archive in `software/legacy`.
- [x] Native unit tests run and pass (`pio test -e native`, 11/11).
- [x] ESP32-S3 firmware build succeeds with the current PlatformIO environment.
