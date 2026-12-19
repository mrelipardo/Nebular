Nebular docs
===============

This `docs/` folder contains the static site and an editor UI at `docs/editor/index.html`.

Notes
- The editor uses NexusUI (loaded from a CDN) and is intentionally minimal — expand with WebMIDI, WebSocket, or MIDI over USB integrations as needed.
- GitHub Pages serves content from `docs/` on the repository's default branch. To publish the editor, enable Pages (or add a CI workflow to build/publish).

Development
- Edit `docs/editor/index.html` to expand the UI. If you prefer a build step (npm/rollup), place sources in `web-editor/` and add a GitHub Action to build into `docs/`.
