# Changelog

## 2.1 (2026-12-29)

**Fixed**
- Double-tapping the screen on an iPad or iPhone no longer zooms the page. Pinching behaves as before.

## 2.0 (2026-12-28)

Fixes and tidying; nothing new to learn. If you already run 1.9, this can be installed over the network.

**Fixed: control page**
- With the amplifier address left on automatic, a page could stop at "No amplifier set" for good if a search ran while the amplifier was switched off. It now keeps trying, and keeps searching.
- An amplifier that doesn't answer at all is given 10 seconds before the next try, instead of however long the browser waits (often minutes).
- If the amplifier answered with an error while the page was loading, the page stopped there. It now tries again.
- One missed reply from the controller at start-up made the page act as if there were no controller. It now tries five times.
- Saving settings on a screen that had been open for a while undid settings saved since on other screens, including zone names. Save now starts from what's stored at that moment and writes only what you changed on this screen.
- With no amplifier found, each open screen asked the controller to search every 16 seconds. Screens now wait 10 s, then 30 s, then a minute between searches, and don't search while the screen is off. The controller also answers repeat requests with a search under 20 seconds old, so five screens don't mean five searches. The Search button in Settings always starts a fresh one.
- After changing to a different amplifier, inputs from the old one could stay in the list.
- A short tap on Mute could mute the zone if the screen refreshed during the tap.
- The page rewrote its saved copy of the screen in the browser every 5 seconds, all day. It now does so only when something changes.
- Demo mode no longer offers "Change Wi‑Fi network", which acted on the real controller.

**Fixed: controller**
- "Change Wi‑Fi network" and "Apply and restart" could, rarely, restart before the reply was sent.
- If settings can't be written to flash, nothing changes: the controller keeps its stored settings (putting back an amplifier address written just before), and the page says so, keeps your edits and lets you try Save again. Only changed values are written now, which also means less flash wear.
- Wi‑Fi networks whose name starts or ends with a space can be joined from the setup page.

**Removed**
- Unused variables, status fields and options, and code for older firmware that this page can never meet. The firmware needs version 3 or later of the esp32 board package, and now stops with a clear message if built with an older one.

**Tests**
- `tools/test_browser.mjs`: 17 browser scenarios (macOS, Windows or Linux).

## 1.9 (2026-12-28)

Update the firmware and the page together. **Install this one by USB**; later versions can then be installed over the network.

- **Updates over the network.** Settings → Advanced options → **Firmware update** installs a new `.bin` from the browser, with a progress bar. The file is checked first (right app, right board, complete). A failed or interrupted upload changes nothing, and if new firmware crashes or can't get online, the controller goes back to the previous version. Set `OTA_PASSWORD` in the sketch to require a password.
- **"Too loud" banner.** When an input that's playing in a zone keeps going over the limit, a red banner drops down from the top: turn DOWN the DJ mixer (or that source), then turn UP the zone's fader. Once the level is right it turns green for a few seconds, with a reminder to bring the faders up. ✕ hides it for 5 minutes on that screen.
- Settings → Inputs has a new **Warn when a playing input is too loud** option: above 0 dB (the default), −3 dB, −6 dB, or never.
- In demo mode, the DJ booth is too loud for 25 seconds of every minute, so you can see the banner.

## 1.8 (2026-12-11)

Update the firmware and the page together.

- **M5Stack Unit PoE‑P4 support (wired Ethernet).** The same sketch now builds for ESP32‑P4 boards, which have no Wi‑Fi. Selecting the board in Arduino IDE picks the network code: Ethernet for the P4, Wi‑Fi for other ESP32s. The Wi‑Fi build works exactly as before.
- On the PoE‑P4, Settings → Advanced options → **Controller network** shows the cable status, speed and address, and switches between Automatic (DHCP) and a **fixed IP**. Applying restarts the controller and the page follows it to the new address.
- Holding the PoE‑P4's button for 5 seconds goes back to DHCP. Its RGB LED shows the network status.

## 1.7 (2026-12-05)

Update the firmware and the page together.

- **Web address in Settings.** Settings → Advanced options → Web address changes the controller's name (`http://<name>.local`). The controller refuses a name another device already uses. After saving, the page moves to the new address once it answers.
- **README:** a new section explains why an amplifier on DHCP can drop off the network in standby (it ends up on a 169.254.x.x address), how to fix it with a static IP set on the amp, and how to test the fix.

## 1.6 (2026-12-05)

- The standby banner has a **Wake up** button that switches the amplifier on over the network. It works in the Audio and Network only power modes. In the Eco modes the amplifier's network is off while it sleeps, so nothing can reach it.

## 1.5 (2026-12-05)

- Haptic feedback is removed. iOS Safari no longer gives web pages a dependable way to make the phone tick, so the feature, its Settings switch and the iOS workarounds it needed are gone. The scroll wheel still moves one fader per notch, silently.

## 1.4 (2026-12-05)

**Haptics (iPhone and iPad)**
- Ticks didn't work at all in 1.3. Each control now gets an invisible label over it with a tiny hidden switch inside: the finger taps the label and iOS forwards the tap to the switch, which ticks. This is the pattern that works on iOS 26.5 and later; tapping a full-size invisible switch directly, as before, didn't.
- On iOS the hold buttons no longer cancel the start of the touch, and fader knobs no longer capture the touch, as either could swallow the tap that makes the tick.

**Settings**
- Cancel is gone. Save lights up when something has changed; pressing it saves and stays on Settings, and Save greys out again.
- Back with unsaved changes asks "Changes made. Are you sure you want to go back?" with Yes and No.

## 1.3 (2026-12-05)

Update the firmware and the page together: the new page needs the new firmware to save settings.

**Security**
- The controller only accepts settings changes, amp searches and "Change Wi‑Fi network" from its own page. Other websites opened on a staff device can no longer send them.
- A source name sent by the amplifier (or anything pretending to be it) can no longer inject code into the page.
- Once a Wi‑Fi network is saved, the setup hotspot no longer reopens by itself after a minute without Wi‑Fi. The controller just keeps retrying. To change network, use Settings or hold BOOT for 5 seconds.

**Reliability**
- A damaged settings value on the controller no longer locks every screen out of the shared settings.
- If the connection reloaded while a fader was held, that fader (or the master) could stay "held" and stop the screen updating. Fixed.
- In automatic mode, if the amplifier can't be reached the page searches for it again, so it's found again after its IP address changes.
- Fixed a rare crash risk while the setup page polls during a Wi‑Fi connection.
- When a tablet wakes, a connection that died during sleep is spotted in 1.5 s instead of 4 s.

**Speed**
- The page is only downloaded again when it has changed (ETag); otherwise the browser reuses its copy.
- Level meters no longer search the page for their elements 60 times a second.

**Haptics**
- iPhone and iPad: ticks are no longer random. iOS (26.5 and later) only allows a tick when a finger taps, so Mute and each input's ⚙ now tick as you lift your finger after they latch (a quick tap that doesn't latch stays silent), and a fader knob ticks when tapped without moving. Dragging a fader is always silent on iOS. Before, small nudges counted as taps and ticked while bigger drags didn't, and Mute lost its tick after the first press.
- Android: one click when Mute or ⚙ latches (no extra tick on press).
- The knurled scroll wheel now turns in notches: each notch moves exactly one fader across, with a tick on Android. iOS doesn't allow ticks while dragging, so on iPhone the wheel snaps silently.

**Settings**
- Save and Cancel are at the top beside Back, and stay there while you scroll. Save only lights up once something has changed.
- Demo mode is at the bottom, followed by **Advanced options** (tap to open), which holds the power settings and Change Wi‑Fi network.
- Typing in Settings while the amplifier was unreachable was wiped every few seconds by the reconnect attempts. Fixed.

**Development**
- `node tools/test_master.mjs` checks the master fader and zone level maths.

## 1.2 (2026-12-05)

**Layout**
- Each fader's rail now sits on the centre line of its card. The output/speaker label is on the left and the scale on the right, with equal space either side.
- Nothing hangs over the edge of a card any more. On narrow cards (phones, iPad, landscape) the knob is a little slimmer and the scale tighter. Stereo zones' two-line labels are set slightly smaller so both lines fit.
- When you scroll to the last fader, the gap on its right now matches the gap to the left of the master.

## 1.1 (2026-12-04)

**Master fader**
- Range is now 0–120 %, with 100 % at five-sixths of the travel and a small detent there. Double-tap the knob to return to 100 %.
- Zone faders no longer move with the master. Each shows the zone's own level; the amp plays it scaled by the master, and a purple marker on the rail shows the actual level.
- Stands out more: lighter panel with a bright border and glow, a highlighted 100 % mark.

**Faders**
- New brushed-aluminium knobs with an engraved centre line; the knob lifts slightly while held.
- iOS: the labels beside the faders can no longer be selected, and long-press callouts are off across the control surface.

**Haptics**
- iPhone and iPad: buttons and fader knobs now give a haptic on tap, using a native switch laid invisibly over each control. iOS doesn't allow haptics during a drag.

## 1.0 (2026-12-03)

First release.

**Control page**
- Master fader (0–100 %) that scales every zone and restores their balance; Mute all; change the input for all zones with hold-to-confirm. Master state is shared between screens via the amp.
- Up to 8 zone faders with live signal meters in the rail, volume markers and 0.1 dB steps. Only the knob moves a fader.
- Hold-to-mute (0.5 s); a slide cancels the hold.
- Source selector per zone; output, channel, output mode and speaker preset written beside each fader.
- Input strip with level meters and clip indicators; hold the ⚙ to set sensitivity and gain/trim.
- Settings: amplifier address and automatic discovery, screen title, zone names, show/hide zones and inputs, per-zone volume caps, amp power mode and standby/mute timers.
- Standby and "can't reach the amp" banners; reconnects automatically.
- Fast start: commands are pipelined, and the last-known screen is shown immediately.
- Layouts for desktop, tablet and phone (landscape compact layout; portrait scroll wheel and drag-to-scroll; iPad rotate prompt). Add to Home Screen for full screen.
- Demo mode: a simulated 8-zone amplifier, per device.
- Haptic feedback on Android.

**ESP32 controller**
- Hosts the page and shares settings between screens.
- Wi‑Fi setup hotspot with a captive setup page; the password is stored only on the ESP32. Falls back to the hotspot if the network is lost and keeps retrying.
- Change network from Settings or by holding BOOT for 5 seconds.
- Finds PowerZone amplifiers on the network (mDNS).
- Status LED.
