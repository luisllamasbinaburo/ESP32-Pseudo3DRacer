# ESP32-Pseudo3DRacer

An original retro road racer for ESP32 with hills, sweeping curves, traffic and a three-lap time trial.

<p align="center"><img src="docs/images/demo.gif" width="432" alt="An original retro road racer for ESP32 with hills, sweeping curves, traffic and a three-lap time trial."></p>

![ESP32](https://img.shields.io/badge/platform-ESP32-blue)
![M5StickC Plus](https://img.shields.io/badge/device-M5StickC%20Plus-orange)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

## Controls

Hold A to steer left or B to steer right. The car accelerates automatically. Stay on the road and avoid the other cars to keep your speed up. After finishing, release the buttons and press either one to race again.

| Overtaking | Open road |
|---|---|
| ![Overtaking](docs/images/action.png) | ![Open road](docs/images/late.png) |

## How it works

The cars use mirrored pixel art with twin tail lamps, rear window louvres and chrome exhausts. The renderer projects road strips by distance and clips them against the nearest hill crest. Two periodic curves define bends and elevation. The moving mountain skyline, palms, striped shoulders and lane markings give a sense of depth. Twelve traffic cars move at different speeds. A collision slows the player and briefly flashes the car.

The ESP32 draws each frame in C++ on a 240 × 135 RGB565 canvas. The canvas uses 64,800 bytes. Two eight-row DMA strips let the sketch prepare one strip while the previous strip travels to the display. The Core2 scales the canvas during transfer.

Edit [Config.h](Pseudo3DRacer/Config.h) to change TrackLength (default 1800), backlight brightness and the frame cap. The default 25 ms minimum frame time caps refresh at 40 FPS.

## Hardware and setup

| Board | Landscape output |
|---|---|
| M5StickC Plus | Native 240 × 135 |
| M5Stack Core2 | 320 × 180 centred on 320 × 240 |

1. Install the M5Stack board package in Arduino IDE and select your board.
2. Install [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX) at version 0.3.1.
3. Open [Pseudo3DRacer.ino](Pseudo3DRacer/Pseudo3DRacer.ino), select the serial port and upload.
4. Open the serial monitor at 115200 baud for memory usage and frame timing.

To compile with local library copies, start in a fresh checkout with Git, Arduino CLI and m5stack:esp32 2.0.8 installed.

~~~sh
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5GFX.git build/M5GFX
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5Unified.git build/M5Unified
arduino-cli compile --fqbn m5stack:esp32:stickc_plus --library build/M5GFX --library build/M5Unified Pseudo3DRacer
arduino-cli compile --fqbn m5stack:esp32:core2 --library build/M5GFX --library build/M5Unified Pseudo3DRacer
~~~

Physical display timing and button response still need testing on a device.

## Desktop simulator

The [simulator](tools/simulator/README.md) runs the same scene code as the ESP32. The desktop simulator steers automatically through traffic. The sketch uses the physical buttons. The eight-second GIF shows an excerpt of a race.

With CMake, a C++17 compiler and ImageMagick 7 on PATH, run the following in PowerShell.

~~~powershell
./tools/simulator/make_images.ps1
ctest --test-dir build -C Release --output-on-failure
~~~

## Project structure

~~~text
Pseudo3DRacer/
├── Pseudo3DRacer.ino    Display, DMA, controls and serial diagnostics
├── Config.h       Shared settings
├── Canvas.h       Pixel drawing and display scaling
└── Scene.h / .cpp Simulation and rendering
tools/simulator/   Desktop demo and image export
tests/             CTest checks
docs/images/       Generated GIF and PNGs
~~~

## License

[Apache License 2.0](LICENSE). Based on the display and simulator code from [ESP32-SolarFlare](https://github.com/luisllamasbinaburo/ESP32-SolarFlare) and bitmap alphabet from [ESP32-EnterpriseD](https://github.com/luisllamasbinaburo/ESP32-EnterpriseD) by [Luis Llamas](https://www.luisllamas.es).
