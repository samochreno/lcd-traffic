# Project history

The first commit was reconstructed in December 2026 from the original project folder, `traffic`. It is not an original development commit. Its date, 31 December 2022, is the last change to the project's own source files. Source files keep their original contents.

Left out: PlatformIO build output.

The README, `.gitignore`, screenshots, video and downloads were added in December 2026. `docs/make-it-compile.patch` is new too, and was needed for the video and the firmware.

## How the footage was made

The real game code was compiled for a PC, together with the original display library. Everything it sent to the LCD went to an emulated display controller, which drew the blue screen pixel by pixel, including the slow fade of a real LCD. A script moved the joystick.

The firmware download is a normal Arduino Uno build. It compiles, but it hasn't been tried on a real board again.
