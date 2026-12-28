# PowerZone Zone Control

A simple, touch-friendly control page for **Blaze / Sonance PowerZone Connect** amplifiers, hosted on an ESP32. It runs on Wi‑Fi ESP32 boards and on the wired **M5Stack Unit PoE‑P4** (Ethernet with Power over Ethernet).

**Version 2.0.** See [CHANGELOG.md](CHANGELOG.md). The version is shown beside the settings icon (and in Settings).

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

### "Too loud" warning

If an input that's playing in a zone keeps peaking above 0 dB, a red banner drops down from the top of the page. This often happens when switching to a DJ whose mixer is turned right up: the sound distorts, and turning the zone faders down doesn't cure it. The banner gives the two steps: **turn DOWN the DJ mixer** (or whichever source it is), then **turn UP the zone's fader**. When the level comes right it turns green for a few seconds as a reminder to bring the faders up.

One stray peak doesn't trigger it, and inputs that aren't playing anywhere are ignored. If a zone is playing a mix, any shown input counts, since the page can't tell which inputs are in the mix. ✕ hides the banner for 5 minutes on that screen. Change the level, or turn it off, in Settings → Inputs → **Warn when a playing input is too loud**.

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

The page talks directly to the amplifier's WebSocket API, documented in Sonance's *Open API for Installers* (API 1.5, firmware 1.8+). The ESP32 serves the page, keeps shared settings in flash, searches for amplifiers with mDNS (`_pasconnect._tcp`), and connects to the network by Wi‑Fi (with its own setup hotspot) or by cable, depending on the board.

Changes made anywhere else (the amp's own web UI, a wall controller, another tablet) appear on every open screen, because the page subscribes to register updates (`SUBSCRIBE REG`). Level meters use `SUBSCRIBE DYN 10` (at most 10 updates a second) and stop while the screen is off.

## Requirements

- One of:
  - **M5Stack Unit PoE‑P4** (ESP32‑P4, wired Ethernet, powered by PoE or USB‑C). Recommended for permanent installs.
  - An ESP32 Wi‑Fi board (developed for the DFRobot FireBeetle 2 ESP32‑E; "ESP32 Dev Module" works for most boards)
- Arduino IDE 2 with a board package for your board (see below)
- Libraries from the Library Manager: **ESP Async WebServer** and **Async TCP**, both by *ESP32Async*
- A PowerZone Connect amplifier on firmware 1.8 or later, on the same network as the controller and the tablets

The same sketch builds for both kinds of board. The board you select in Arduino IDE decides which network code goes in: ESP32‑P4 boards get Ethernet, every other ESP32 gets Wi‑Fi. There is nothing to edit first, and no passwords live in the code.

## Setup: M5Stack Unit PoE‑P4 (Ethernet)

1. In Arduino IDE, install the **M5Stack** board package (M5Stack's guide: *Unit PoE‑P4 → Arduino → quick start*) and select the board **M5UnitPoEP4**. Espressif's own **esp32** package with **ESP32P4 Dev Module** also works, since the sketch sets the Ethernet pins itself.
2. Open `firmware/PowerZoneControl/PowerZoneControl.ino`, connect the board by USB‑C (the firmware download port) and upload. If the upload doesn't start, put the board into download mode as M5Stack's guide describes.
3. Plug it into a PoE switch port (or a normal port plus USB‑C power). It gets an address from the router by DHCP.
4. Open `http://zonecontrol.local/`, or the address your router lists for **zonecontrol**. The page searches for the amplifier; if it's not found, enter its IP in Settings (⚙).

### Ethernet details

- **Fixed IP:** Settings → Advanced options → **Controller network** → **Fixed IP**, fill in the address, subnet mask and gateway, then hold **Apply and restart**. The controller restarts and the page follows it to the new address. Pick an address outside the router's DHCP range. A DHCP reservation on the router works too, and keeps the board on Automatic.
- **Locked out** (for example after a typing mistake in the fixed IP): hold the button on the board for 5 seconds. It goes back to Automatic (DHCP) and restarts.
- **RGB LED:** off = online; slow red blink = no network cable; fast blue blink = cable in, waiting for an address; solid red = the Ethernet hardware didn't start (check the board selected when uploading).
- The Serial Monitor (115200 baud) shows the controller's address once it's online.
- If your board package already defines the Ethernet pins (`ETH_PHY_*`) for the board, the sketch uses those; otherwise it uses the Unit PoE‑P4's wiring (IP101 chip at address 1, MDC 31, MDIO 52, reset 51, clock in on GPIO 50).

## Setup: Wi‑Fi ESP32 boards

1. Install Espressif's **esp32** board package, version 3 or later. Open `firmware/PowerZoneControl/PowerZoneControl.ino` in Arduino IDE.
2. Select your board (FireBeetle 2 ESP32-E or ESP32 Dev Module) and port, then upload.
3. On a phone, join the Wi‑Fi hotspot **ZoneControl-XXXX**. A setup page pops up (if it doesn't, browse to `http://192.168.4.1`).
4. Pick your staff network, enter its password and tap **Connect**. The page shows the controller's new address.
5. Rejoin your usual network and open `http://zonecontrol.local/` or that address. The page searches for the amplifier; if it's not found, enter its IP in Settings (⚙).

### Web address

The page is at `http://zonecontrol.local/` by default. To change the name (for example, one per venue when you have several controllers), go to Settings → Advanced options → **Web address**, enter a new name and press Save. The name can use letters, digits and hyphens. The controller first checks that no other device on the network already uses that name; if one does, it keeps the old name and the page says so. Otherwise it switches, and the page moves to the new address by itself. The old address stops working, so update any home-screen icons and bookmarks. The controller's IP address keeps working whatever the name is.

`.local` names need a device that supports them (Apple devices, Windows 10 and later, and most recent Android phones and tablets). If the device you're using can't reach the new name, the page stays where it is and shows the controller's IP address instead. Your router may keep showing the old name until the controller next renews its address.

Give the controller a fixed address (a DHCP reservation on the router is fine, or on the PoE‑P4 a fixed IP in Settings). Give the amplifier a **static IP set on the amplifier itself**: see below.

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

## Updating over the network (OTA)

Version 1.9 has to be installed by USB. After that:

1. In Arduino IDE, select the same board and partition scheme as before, then **Sketch → Export Compiled Binary**.
2. On the control page: Settings → Advanced options → **Firmware update** → **Choose firmware file…** and pick the file ending **`.ino.bin`** in the sketch's `build` folder. (Not `merged.bin`, `bootloader.bin` or `partitions.bin`; the page refuses those.)
3. Hold **Install**. The page shows progress, waits for the restart and reloads itself. Reload any other open screens. Settings are kept, and the amplifier carries on playing throughout.

**Partition scheme:** updates need room for two copies of the firmware, so when you upload 1.9 by USB, pick a scheme in the **Tools** menu that includes OTA. On 4 MB Wi‑Fi boards, **Minimal SPIFFS (1.9MB APP with OTA)** gives the most room; "Huge APP" and "No OTA" schemes can't update over the network. The scheme can only be changed by USB. The Firmware update section says so if the board has no room.

**If an update goes wrong:** the new firmware goes into a spare partition, so an interrupted upload leaves the old one running. After the restart, the new firmware is kept once it has been online for 15 seconds. If it crashes, loses power before then, or hasn't got online after 5 minutes, the controller goes back to the previous version.

**Password:** by default anyone who can open the page can install firmware. To require a password, set `OTA_PASSWORD` at the top of the sketch before compiling (and don't commit it to a public repository). It's sent over plain HTTP, so it keeps out curious people, not someone capturing traffic on your network.

## Settings

Stored on the ESP32, so every tablet shares them:

- **Amplifier IP**: leave blank to use the first amplifier found automatically
- **Screen title**
- **Web address** (the controller's `.local` name)
- **Controller network** (PoE‑P4 only): Automatic (DHCP) or a fixed IP
- **Per zone**: show/hide, and a **maximum volume** cap
- **Per input**: show/hide (the noise generator is hidden by default)
- **Too loud warning** level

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

The browser scenarios run the page against a fake controller and fake amplifiers in headless Chrome (needs Node.js and Google Chrome; set `CHROME` if it isn't in its usual place). They take about a minute and a half:

```
node tools/test_browser.mjs
```
 (A page opened straight from `web/` shows its version as "dev".) You can also test `web/index.html` directly from a laptop: open the file in a browser and either enter the amp's IP in Settings (settings are then saved in that browser only) or turn on demo mode.

## Important: security

The PowerZone Connect control API has **no authentication**. Anyone who can reach the amplifier on the network can change any setting, including a factory reset. Keep the amplifier and this controller on a staff-only network, never on guest Wi‑Fi, and never forward their ports to the internet.

The controller only accepts settings changes from its own page (each request carries a header that other websites can't add without the controller's permission), so a web page opened on a staff tablet can't quietly change its settings. That protects the controller, not the amplifier: the amplifier's own API is still open to anything on the network.

The volume caps in this page are a convenience for staff, not a security control: the amplifier does not enforce them for API clients.

## Licence

MIT. See [LICENSE](LICENSE).

This is an independent project and is not affiliated with or endorsed by Blaze Audio or Sonance. PowerZone is a trademark of its owner.
