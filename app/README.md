# fm-1 app

A bare fm1-base firmware: the keys play a sine (the highest held key), MASTER sets the volume, the screen shows the name.

| File | What |
| --- | --- |
| `app.h` | Name, block size, the store (panel calibration only) and the contract with the platform |
| `app.c` | The app: sound, keys, screen |
| `fm1.toml` | Build settings (options listed at the top of `base/tools/build.py`) |
| `words.tsv` | The screen reader's words |
| `tests/basic.txt` | A host simulator run: boot screenshot and a recorded note |

## Build and run

From `base/` (with Pillow: `python3 -m venv .venv && .venv/bin/pip install pillow==13.0.0`):

    .venv/bin/python tools/build.py ../app --host     # host simulator, then:
    ../app/build/host/fm1_host ../app/tests/basic.txt ../app/build/host
    .venv/bin/python tools/build.py ../app --web      # browser emulator (needs emcc): ../app/build/emu/
    .venv/bin/python tools/build.py ../app            # the firmware (JieLi toolchain: see base/README.md)

Serve the emulator with `python3 -m http.server 8000` from `app/build/emu/`.

The full template, with Bluetooth, saved settings, MIDI and a manual, is in `base/template`.
