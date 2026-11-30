# Known issues

## Windows still played like a DOS session

[Issue #1](https://github.com/oiuy-retro/scorched-emiyoolator/issues/1). The game drew its own arrow, needed a console to start, clipped the PC speaker, and ran too fast. A later pace change left impacts silent and drew 360x480 as a tall strip.

The Windows build uses the system cursor, starts from a double-click when `game` sits beside the exe, and paces real-time play near 20 MIPS. Speaker waits yield so a tone is long enough to hear, which can run that moment slower than the cap. 360x480 fills a 4:3 window. Headless screenshots stay square-pixel.
