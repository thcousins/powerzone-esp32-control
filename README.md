# PowerZone Zone Control

A simple, touch-friendly control page for **Blaze / Sonance PowerZone Connect** amplifiers, hosted on an ESP32.

Staff get one fader per zone, a mute button, a source selector under each zone, and a "change all zones" source selector. Everything else (zone count, zone names, input and mix names, which sources each zone may use, stereo pairing) is read from the amplifier automatically.

## How it works

```
Tablet / phone browser  ──http──▶  ESP32 (hosts the page, stores settings, finds amps)
        │
        └──────── ws://<amp>/ws ────────▶  PowerZone Connect amplifier
```

The page talks directly to the amplifier's WebSocket API, documented in Sonance's *Open API for Installers* (API 1.5, firmware 1.8+). The ESP32 only serves the page, keeps shared settings in flash, and searches for amplifiers with mDNS (`_pasconnect._tcp`).

Changes made anywhere else (the amp's own web UI, a wall controller, another tablet) appear on every open screen, because the page subscribes to register updates.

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
- **Zone names**: edited names are written to the amplifier itself
- **Show noise generator** as a source (off by default)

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

Not yet chosen. Add a `LICENSE` file before publishing.
