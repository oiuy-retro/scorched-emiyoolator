# Known issues

## Windows still played like a DOS session

[Issue #1](https://github.com/oiuy-retro/scorched-emiyoolator/issues/1). The game drew its own arrow, needed a console to start, clipped the PC speaker, and ran too fast. A later pace change left impacts silent and drew 360x480 as a tall strip.

The Windows build uses the system cursor, starts from a double-click when `game` sits beside the exe, and paces real-time play near 20 MIPS. The game runs on its own clock at that speed, and the PC speaker, the timer, retraces and frames all follow it, so a wait for the screen or for Windows no longer squeezes tones or slows the game: it catches up afterwards. The picture is taken as each retrace begins, when the game has finished drawing the frame. 360x480 fills a 4:3 window. Headless screenshots stay square-pixel.
