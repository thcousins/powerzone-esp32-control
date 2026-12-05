# Changelog

## 1.1.1 (2026-12-05)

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
