
# Bad Apple on RISC-V

The classic [Bad Apple!!](https://www.youtube.com/watch?v=9lNZ_RLU9Tk) shadow-art music video, played back on a **Longan Nano** (GD32VF103, RV32IMAC) dev board with its 160×80 color LCD.

## Demo

[![Bad Apple on RISC-V — demo](https://img.youtube.com/vi/CgZOCMoXvgo/0.jpg)](https://www.youtube.com/shorts/CgZOCMoXvgo)

▶ [Watch the demo on YouTube Shorts](https://www.youtube.com/shorts/CgZOCMoXvgo)

Embedded player:

<iframe width="560" height="315" src="https://www.youtube.com/embed/CgZOCMoXvgo" title="Bad Apple on RISC-V demo" frameborder="0" allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture" allowfullscreen></iframe>

## How it works

- The video is downscaled to an **80×60** monochrome frame buffer, centered on the 160×80 LCD (`main.c`).
- Frames are stored as **run-length encoded** data (a byte per run length, alternating black/white), decoded at runtime in `decode_frame()`.
- Playback runs at roughly **30 fps** using a 1 ms timer (TIMER5): every 33rd expired tick decodes and draws the next frame.
- Only pixels that changed since the previous frame are redrawn (`prev[]` diffing), and the LCD command queue is flushed with `LCD_Wait_On_Queue()` so the whole frame appears at once.
- When the video data is exhausted it loops back to the start.

## Hardware

- **Board:** Longan Nano (GigaDevice GD32VF103, RISC-V RV32IMAC @ 108 MHz)
- **Display:** on-board 160×80 SPI LCD (driver in `lcd.c` / `lcd.h`)

## Building & flashing

The Makefile expects the GD32VF103 firmware tree and the RISC-V toolchain next to this project:

```
project-root/
├── Bad-Apple-on-RISC-V/   <- this repo
├── firmware/             <- GD32VF103_Firmware (standard peripheral library, RISCV stubs, linker scripts)
├── compiler/bin/         <- riscv64-unknown-elf- toolchain
└── programmer/           <- dfu-util for flashing
```

```sh
make          # builds build/gd32vf103.bin
make dfu      # flashes over DFU (VID 0x28e9, PID 0x0189) at 0x08000000
```

Put the board in DFU bootloader mode (hold BOOT0, press RESET) before running `make dfu`.

## Credits

- Video: "Bad Apple!!" shadow art (Touhou Project fan animation)
- Firmware: bare-metal GD32VF103, no RTOS
