# oxwm-flash

A tiny native X11 utility written in C that provides a subtle fullscreen screenshot flash.

Designed for X11 desktops and window managers, `oxwm-flash` creates a subtle fullscreen white flash to provide instant visual feedback after taking a screenshot.

## Demo

A subtle fullscreen flash providing instant visual feedback after taking a screenshot.

![oxwm-flash Demo](assets/oxwm-flash-demo.gif)

## Features

- **Ultra Lightweight:** Uses only Xlib & XRender.
- **No Focus Theft:** Uses `override_redirect` and input hints so active windows keep keyboard focus uninterrupted.
- **Picom Compatible:** Utilizes 32-bit ARGB TrueColor surfaces for soft alpha blending.
- **Zero Idle Resource Usage:** Runs, flashes, cleans up memory, and exits immediately.

## Compatibility

**Tested on:**

- OXWM
- X11
- picom

**Should work on most X11 desktops and window managers using a compositor, including:**

- i3
- bspwm
- awesomewm
- dwm
- Openbox
- XFCE (X11)
- KDE Plasma (X11)
- MATE
- Cinnamon

**Wayland is not supported.**

## Dependencies

- libx11
- libxrender
- gcc or clang
- make

### Arch Linux

```bash
sudo pacman -S libx11 libxrender base-devel
```

## Installation (Recommended)

```bash
git clone https://github.com/jenishboricha/oxwm-flash.git
cd oxwm-flash
./install.sh
```

## Manual Build

```bash
make
sudo make install
```

## Uninstall

```bash
./uninstall.sh
```

or manually:

```bash
sudo rm -f /usr/local/bin/oxwm-flash
```

## Usage

Add `oxwm-flash` to the end of your screenshot script.

Example:

```bash
#!/bin/bash

TMP=$(mktemp --suffix=.png)

xfce4-screenshooter -r -s "$TMP"
xclip -selection clipboard -t image/png -i "$TMP"
rm -f "$TMP"

oxwm-flash
```

## Configuration

Edit the following values in `flash.c`:

```c
#define FLASH_DURATION_US 100000
#define FLASH_OPACITY     0.15f
```

Default configuration:

- Flash duration: **100 ms**
- White opacity: **15%**

## License

MIT
