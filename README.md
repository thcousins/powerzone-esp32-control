# PowerZone Zone Control

A simple, touch-friendly control page for **Blaze / Sonance PowerZone Connect** amplifiers, hosted on an ESP32.

### Master

The first fader is always the **Master** (0–100 %). It scales every zone in proportion to its own level and remembers the balance, so returning to 100 % restores each zone exactly. **Mute all** remembers which zones were already muted. **Change input for all zones** opens a picker; hold **Confirm** to apply.

The master's state is stored on the amplifier (in the integrator field `SETUP.SYSTEM.CUSTOM1`), so every screen shows the same master level.

### Zones (up to 8)

- the zone name and a fader whose rail doubles as a live **signal meter** (−48 to +3 dB), with volume markers (0, −5, −10, −20…)
- a translucent fader knob that turns solid while you move it
- **Mute**: hold for half a second to mute or unmute (a quick tap does nothing)
- the **source** selector
- the **output(s)**, channel, output mode (8 Ω, 70 V…) and **speaker preset**, written up the side of the fader

### Inputs

Along the bottom, a mini **level meter for every input** shows which sources have signal (red dot = clipping). Tap an input to set its **sensitivity** (+14 dBu, +4 dBu, −10 dBV, Mic) and **gain/trim** (±15 dB). Unused inputs can be hidden in Settings.

### Power: set the amp's Auto-on mode correctly

Set the amplifier's **Auto on** mode to **Audio** (wakes when music starts) or **Network only**, in Settings → Power on this page or in the amp's own web page. Avoid the **Eco** modes: they switch the amp's network off in standby, so this page can't reach it until it wakes by itself. A banner shows when the amp is in standby or can't be reached.

### Fast start

The page asks the amp for several things at once, so it connects in well under a second, and it shows the last-known screen (greyed out) straight away while it refreshes.

Everything (zone count, names, inputs, mixes, allowed sources, stereo pairing, outputs, presets, power settings) is read from the amplifier automatically.

### Phones and tablets

All zones fit across the screen on tablets and on phones in landscape, which get a compact layout. On phones in portrait, swipe sideways through the faders. iPads in portrait are asked to turn sideways (with a "continue in portrait" option). Use **Add to Home Screen** for a full-screen app: Android opens it in landscape automatically.

## How it works

```
Tablet / phone browser  ──http──▶  ESP32 (hosts the page, stores settings, finds amps)
        │
        └──────── ws://<amp>/ws ────────▶  PowerZone Connect amplifier
```

The page talks directly to the amplifier's WebSocket API, documented in Sonance's *Open API for Installers* (API 1.5, firmware 1.8+). The ESP32 only serves the page, keeps shared settings in flash, and searches for amplifiers with mDNS (`_pasconnect._tcp`).

Changes made anywhere else (the amp's own web UI, a wall controller, another tablet) appear on every open screen, because the page subscribes to register updates (`SUBSCRIBE REG`). Level meters use `SUBSCRIBE DYN 10` (at most 10 updates a second) and stop while the screen is off.

## Requirements

- An ESP32 board (developed for the DFRobot FireBeetle ESP32; "ESP32 Dev Module" works for most boards)
- Arduino IDE 2 with the **esp32 by Espressif** board package
- Libraries from the Library Manager: **ESP Async WebServer** and **Async TCP**, both by *ESP32Async*
- A PowerZone Connect amplifier on firmware 1.8 or later, on the same network as the ESP32 and the tablets

## Setup

1. Copy `firmware/PowerZoneControl/secrets.example.h` to `secrets.h` in the same folder and enter your Wi‑Fi name and password. `secrets.h` is ignored by git.
2. Open `firmware/PowerZoneControl/PowerZoneControl.ino` in Arduino IDE.
3. Select your board (FireBeetle ESP32 or ESP32 Dev Module) and port, then upload.
4. Open the Serial Monitor at 115200 baud to see the ESP32's address.
5. Browse to `http://zonecontrol.local/` or the address shown. The page searches for the amplifier; if it's not found, enter its IP in Settings (⚙).

Give both the ESP32 and the amplifier fixed addresses (DHCP reservations on the router) for a permanent install.

## Settings

Stored on the ESP32, so every tablet shares them:

- **Amplifier IP**: leave blank to use the first amplifier found automatically
- **Screen title**
- **Per zone**: show/hide, and a **maximum volume** cap
- **Per input**: show/hide (the noise generator is hidden by default)

Written to the amplifier itself:

- **Zone names**
- **Power**: Auto-on mode, standby after no signal, mute after no signal

## Editing the page

The page source is `web/index.html`. After editing it, regenerate the embedded copy:

```
python3 tools/build_page.py
```

That rewrites `firmware/PowerZoneControl/page.h`; don't edit `page.h` by hand. You can also test `web/index.html` directly from a laptop on the same network as the amp: open the file in a browser and enter the amp's IP in Settings (settings are then saved in that browser only).

## Important: security

The PowerZone Connect control API has **no authentication**. Anyone who can reach the amplifier on the network can change any setting, including a factory reset. Keep the amplifier and this controller on a staff-only network, never on guest Wi‑Fi, and never forward their ports to the internet.

The volume caps in this page are a convenience for staff, not a security control: the amplifier does not enforce them for API clients.

## Licence

MIT. See [LICENSE](LICENSE).

This is an independent project and is not affiliated with or endorsed by Blaze Audio or Sonance. PowerZone is a trademark of its owner.
