# Sound

The breath sample played by the Adafruit Audio FX Mini sound board on each breath.
Sound design by Andy Olley.

Put the sample here as **`T00HOLDL.WAV`**, the name the sound board needs. Install it by
connecting the sound board's USB port to a computer and copying the file onto the drive
that appears.

- `T00` is trigger 0, the one the main board drives (GPIO17).
- `HOLDL` (hold to play) lets the firmware cut the sound short on fast breaths. A plain
  `T00.WAV` would always play to the end. See [`software/README.md`](../software/README.md).
- The firmware expects the sample to be three seconds long (`SOUND_MS` in
  `software/src/main/main.cpp`). Change that if the sample changes.
- The board plays WAV (16-bit PCM, up to 44.1 kHz, mono or stereo) or OGG. A mono
  22 kHz WAV keeps the file small.

Original or higher-quality versions of the sound can go here too, under any other name.

The sample is not covered by the repository's MIT licence: all rights reserved, used
with permission.
