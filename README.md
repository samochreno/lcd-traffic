# LCD Traffic

A small racing car on a four-lane road, built from custom characters on a 20×4 display. **Unfinished:** you can drive, but there is no traffic yet.

![Driving across the lanes](docs/media/preview.webp)

**Arduino Uno · C++ · December 2022** · [Download firmware](../../releases/tag/uno-firmware)

## About

This followed [lcd-platformer](https://github.com/samochreno/lcd-platformer) a year later, with a cleaner engine and a joystick instead of a button. The road scrolls past and you steer between the lanes. The normal car and the truck are already drawn, but the code that would put them on the road was never written, so nothing can be hit.

The two odd characters in the bottom left corner are leftovers from testing.

## Video

[Driving](docs/videos/driving.mp4) (0:18). GitHub can't play larger videos in the browser. Open the file and choose **View raw** to download it.

This is the real game code running on an emulated display, not a filmed board. See [how it was recorded](docs/HISTORY.md).

## Hardware

| Part | Connection |
|---|---|
| Arduino Uno | |
| 20×4 LCD with an I²C backpack, address `0x27` | SDA to A4, SCL to A5, 5 V, GND |
| Analog joystick | X to A0, Y to A1, 5 V, GND |

## Code worth a look

- [`Constant.hpp`](include/Constant.hpp#L21-L115): the cars, truck and road, drawn pixel by pixel in binary. You can read the shapes in the code.
- [`Camera.cpp`](src/Camera.cpp#L27-L90): turns world positions into display cells and skips what is off screen.
- [`RoadSpaceManager.cpp`](src/Game/RoadSpaceManager.cpp#L60-L70): an endless road from a few gaps that jump back to the front once they scroll off.
- [`Buffer.hpp`](include/Buffer.hpp#L9-L83): a fixed-size list, because an Uno has only 2 KB of memory.
- [`Scene.cpp`](src/Scene.cpp#L72-L90): things to draw are kept sorted, so the car always covers the road.

<details>
<summary><b>How it fits together</b></summary>

```mermaid
flowchart LR
    Joystick --> Player["Player: lane and position"]
    Scene["Scene: update loop"] --> Player
    Scene --> Road["Road and recycled gaps"]
    Player --> Camera
    Road --> Camera
    Camera --> Buffer["20×4 character buffer"]
    Buffer --> LCD
    Scene -.->|not written yet| Enemy["Enemies and collisions"]
```

</details>

## Build it

The last saved version stops in the middle of a change and doesn't compile. It is kept that way here. A small patch fixes it without adding anything:

```sh
git apply docs/make-it-compile.patch
pio run -t upload
```

You need [PlatformIO](https://platformio.org/). Change `upload_port` in `platformio.ini` to your own port first. The firmware download already includes the patch.

---

[How this repository was put together](docs/HISTORY.md)
