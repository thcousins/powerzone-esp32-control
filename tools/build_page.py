#!/usr/bin/env python3
"""Embed the web pages and the version number into firmware/PowerZoneControl/page.h.

Run from the repository root after editing anything in web/:
    python3 tools/build_page.py
"""
from pathlib import Path

root = Path(__file__).resolve().parent.parent
dst = root / "firmware" / "PowerZoneControl" / "page.h"
pages = [("INDEX_HTML", "index.html"), ("WIFI_HTML", "wifi.html")]
version = (root / "VERSION").read_text(encoding="utf-8").strip()
delim = "pzpage"

out = ["// GENERATED FILE - do not edit. Edit VERSION and the files in web/, then run tools/build_page.py",
       "#pragma once", "", f'#define APP_VERSION "{version}"', ""]
for name, fname in pages:
    html = (root / "web" / fname).read_text(encoding="utf-8").replace("__APP_VERSION__", version)
    if f'){delim}"' in html:
        raise SystemExit(f"{fname} contains the raw-string delimiter ){delim}\" - change it")
    out.append(f'static const char {name}[] PROGMEM = R"{delim}(' + html + f'){delim}";')
    out.append("")
    print(f"{fname}: {len(html.encode('utf-8'))} bytes")

dst.write_text("\n".join(out), encoding="utf-8")
print(f"Wrote {dst.relative_to(root)} (version {version})")
