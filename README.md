# PowerZone Zone Control

A simple, touch-friendly control page for **Blaze / Sonance PowerZone Connect** amplifiers, hosted on an ESP32.

**Version 1.7.** See [CHANGELOG.md](CHANGELOG.md). The version is shown beside the settings icon (and in Settings).

### Master

The first fader is always the **Master** (0–120 %, with 100 % at five-sixths of the travel; double-tap its knob to return to 100 %). It turns the whole venue up or down: each zone fader stays where it is and shows that zone's own level, while the amp plays it scaled by the master. A small purple marker on each zone's rail shows where it is actually playing. Above 100 % a zone can only rise as far as its maximum or volume cap. Back at 100 %, every zone plays exactly at its own level. **Mute all** remembers which zones were already muted. **Change input for all zones** opens a picker; hold **Confirm** to apply.

The master's state is stored on the amplifier (in the integrator field `SETUP.SYSTEM.CUSTOM1`), so every screen shows the same master level.

### Zones (up to 8)

- the zone name and a fader whose rail doubles as a live **signal meter** (−48 to +3 dB), with volume markers (0, −5, −10, −20…)
- a translucent fader knob that turns solid while you move it. Only the knob moves the fader (taps on the rail do nothing), and volume is set to the nearest 0.1 dB
- **Mute**: hold for half a second to mute or unmute (a quick tap, or a slide, does nothing)
- the **source** selector
- the **output(s)**, channel, output mode (8 Ω, 70 V…) and **speaker preset**, written up the side of the fader

### Inputs

Along the bottom, a mini **level meter for every input** shows which sources have signal (red dot = clipping). Press and hold an input's ⚙ to set its **sensitivity** (+14 dBu, +4 dBu, −10 dBV, Mic) and **gain/trim** (±15 dB). Unused inputs can be hidden in Settings.

### Power and standby

When no audio has played for its standby time, the amp goes into standby and its power LED pulses. Normally it wakes by itself as soon as audio reaches one of its inputs. A banner on this page shows when the amp is in standby or can't be reached. In standby the banner has a **Wake up** button that switches the amp on over the network, for times when you want it on before any audio plays.

For that to work, the amp has to stay on the network while it's in standby. Two things need to be right:

1. **Auto-on mode: Audio or Network only.** Set this in Settings → Advanced options → Power on this page, or in the amp's own web page. Avoid the **Eco** modes: they switch the amp's network off in standby, so nothing can reach it until audio wakes it.
2. **The amp keeps its IP address in standby.** See [The amp's IP address](#the-amps-ip-address) below.

### Fast start

The page asks the amp for several things at once, so it connects in well under a second, and it shows the last-known screen (greyed out) straight away while it refreshes.

Everything (zone count, names, inputs, mixes, allowed sources, stereo pairing, outputs, presets, power settings) is read from the amplifier automatically.

### Demo mode

Settings → **Demo mode** runs a simulated 8-zone amplifier inside the page, with moving meters, so you can try everything without hardware. It only affects the device you turn it on for, keeps its own settings, and shows a **DEMO** tag. You can also open the page with `?demo=1` on the end of the address.

### Phones and tablets

All zones fit across the screen on tablets and on phones in landscape, which get a compact layout. On phones in portrait, scroll sideways with the knurled wheel under the faders, or by dragging a card or an empty part of a fader rail (never from a knob or button, so scrolling can't change anything).

The knurled wheel turns in notches: each notch moves exactly one fader across.

iPads in portrait are asked to turn sideways (with a "continue in portrait" option). Use **Add to Home Screen** for a full-screen app: Android opens it in landscape automatically.

## How it works

```
Tablet / phone browser  ──http──▶  ESP32 (hosts the page, stores settings, finds amps)
        │
        └──────── ws://<amp>/ws ────────▶  PowerZone Connect amplifier
```

The page talks directly to the amplifier's WebSocket API, documented in Sonance's *Open API for Installers* (API 1.5, firmware 1.8+). The ESP32 serves the page, keeps shared settings in flash, searches for amplifiers with mDNS (`_pasconnect._tcp`), and runs its own Wi‑Fi setup hotspot.

Changes made anywhere else (the amp's own web UI, a wall controller, another tablet) appear on every open screen, because the page subscribes to register updates (`SUBSCRIBE REG`). Level meters use `SUBSCRIBE DYN 10` (at most 10 updates a second) and stop while the screen is off.

## Requirements

- An ESP32 board (developed for the DFRobot FireBeetle 2 ESP32-E; "ESP32 Dev Module" works for most boards)
- Arduino IDE 2 with the **esp32 by Espressif** board package
- Libraries from the Library Manager: **ESP Async WebServer** and **Async TCP**, both by *ESP32Async*
- A PowerZone Connect amplifier on firmware 1.8 or later, on the same network as the ESP32 and the tablets

## Setup

1. Open `firmware/PowerZoneControl/PowerZoneControl.ino` in Arduino IDE.
2. Select your board (FireBeetle 2 ESP32-E or ESP32 Dev Module) and port, then upload. There is nothing to edit first: no passwords live in the code.
3. On a phone, join the Wi‑Fi hotspot **ZoneControl-XXXX**. A setup page pops up (if it doesn't, browse to `http://192.168.4.1`).
4. Pick your staff network, enter its password and tap **Connect**. The page shows the controller's new address.
5. Rejoin your usual network and open `http://zonecontrol.local/` or that address. The page searches for the amplifier; if it's not found, enter its IP in Settings (⚙).

### Web address

The page is at `http://zonecontrol.local/` by default. To change the name (for example, one per venue when you have several controllers), go to Settings → Advanced options → **Web address**, enter a new name and press Save. The name can use letters, digits and hyphens. The controller first checks that no other device on the network already uses that name; if one does, it keeps the old name and the page says so. Otherwise it switches, and the page moves to the new address by itself. The old address stops working, so update any home-screen icons and bookmarks. The controller's IP address keeps working whatever the name is.

`.local` names need a device that supports them (Apple devices, Windows 10 and later, and most recent Android phones and tablets). If the device you're using can't reach the new name, the page stays where it is and shows the controller's IP address instead. Your router may keep showing the old name until the controller next reconnects to Wi‑Fi.

Give the ESP32 a fixed address (a DHCP reservation on the router is fine). Give the amplifier a **static IP set on the amplifier itself**: see below.

### The amp's IP address

**Symptom:** the amp is in standby (LED pulsing), and this page, a Wall‑M controller and the amp's own web page all say it can't be reached. Your router or UniFi still lists it as online, but with an address like **169.254.x.x**.

**What's happening:** on DHCP, the amp has to renew its address lease from the router from time to time. In standby the renewal can fail. When the lease runs out, the amp falls back to a self-assigned 169.254.x.x address. It's still plugged in, so the switch sees it, but nothing on your normal subnet can talk to it. It stays like that until it's power-cycled, when it asks for an address again and gets one.

**Fix:** set a static IP in the amp's own web page (network settings → Static), using an address **outside** the router's DHCP pool. With a static address the amp never needs a lease, so there's nothing to lose. Then put that address in Settings → **Amplifier IP** here (or leave it blank to find the amp automatically).

**Why not just a DHCP reservation (UniFi "Fixed IP Address")?** A reservation only decides *which* address the router gives out. The amp still gets it by DHCP and still has to renew it, and the renewal is the step that fails in standby. A reservation may be enough if your amp's firmware renews properly in standby. Test it as below before relying on it.

**Testing that it's fixed:** the problem only shows up when a lease runs out while the amp is in standby. UniFi can't revoke a lease from the router side, and the default lease lasts a day, so shorten it to make the test quick:

1. In UniFi: Settings → Networks → the amp's network → DHCP → **Lease Time**: set it to 300 seconds (5 minutes). This affects every device on that network while the test runs.
2. Let the amp go to standby: stop audio and wait for its standby time (Settings → Advanced options → Power). Setting it briefly to 5 minutes speeds this up.
3. Wait at least 15 minutes (three lease periods) with the LED pulsing.
4. Check that UniFi still shows the amp at its normal address (not 169.254.x.x), and that this page shows the standby banner, not "Can't reach the amplifier". Press **Wake up**: the amp should switch on.
5. Put the lease time back to what it was (UniFi's default is 86400 seconds, one day).

If the amp ends up on 169.254.x.x during the test, its DHCP renewal fails in standby: use a static IP set on the amp. With a static IP the same test should pass every time.


### Wi‑Fi details

- The Wi‑Fi password is stored only on the ESP32 (in its flash), and only once a connection has worked.
- Once a network is saved, the hotspot **never reopens by itself**. If the network goes away (router rebooting, power cut, out of range), the ESP32 keeps retrying it every few seconds and reconnects by itself once it's back. This stops anyone nearby from using an outage to join the hotspot and point the controller at their own network.
- **To change network** (including after a Wi‑Fi password change): Settings → Advanced options → hold **Change Wi‑Fi network**, or hold the board's **BOOT** button for 5 seconds. Either one forgets the network and restarts into the hotspot. If the controller can't reach the network, the BOOT button is the only way, so mount the board where staff can get to it.
- The ESP32 only sees **2.4 GHz** networks.
- Status LED: slow blink = hotspot open, fast blink = connecting or waiting for the saved network, off = connected.
- The setup hotspot is open (no password) so that it's easy to join; anyone nearby could join it while it's up. To require a password, set `AP_PASSWORD` at the top of the sketch.

## Settings

Stored on the ESP32, so every tablet shares them:

- **Amplifier IP**: leave blank to use the first amplifier found automatically
- **Screen title**
- **Web address** (the controller's `.local` name)
- **Per zone**: show/hide, and a **maximum volume** cap
- **Per input**: show/hide (the noise generator is hidden by default)

Written to the amplifier itself:

- **Zone names**
- **Power**: Auto-on mode, standby after no signal, mute after no signal

## Editing the pages

The page sources are `web/index.html` (control page) and `web/wifi.html` (Wi‑Fi setup page), and the version number lives in `VERSION`. After editing any of them, regenerate the embedded copy:

```
python3 tools/build_page.py
```

That rewrites `firmware/PowerZoneControl/page.h`, stamping the version into both the page and the firmware; don't edit `page.h` by hand. After changing the master fader or zone level maths, run the check (needs Node.js):

```
node tools/test_master.mjs
```
 (A page opened straight from `web/` shows its version as "dev".) You can also test `web/index.html` directly from a laptop: open the file in a browser and either enter the amp's IP in Settings (settings are then saved in that browser only) or turn on demo mode.

## Important: security

The PowerZone Connect control API has **no authentication**. Anyone who can reach the amplifier on the network can change any setting, including a factory reset. Keep the amplifier and this controller on a staff-only network, never on guest Wi‑Fi, and never forward their ports to the internet.

The controller only accepts settings changes from its own page (each request carries a header that other websites can't add without the controller's permission), so a web page opened on a staff tablet can't quietly change its settings. That protects the controller, not the amplifier: the amplifier's own API is still open to anything on the network.

The volume caps in this page are a convenience for staff, not a security control: the amplifier does not enforce them for API clients.

## Licence

MIT. See [LICENSE](LICENSE).

This is an independent project and is not affiliated with or endorsed by Blaze Audio or Sonance. PowerZone is a trademark of its owner.
