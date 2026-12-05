#!/usr/bin/env python3
"""Embed the web pages and the version number into firmware/PowerZoneControl/page.h.

Run from the repository root after editing anything in web/:
    python3 tools/build_page.py
"""
import hashlib
from pathlib import Path

root = Path(__file__).resolve().parent.parent
dst = root / "firmware" / "PowerZoneControl" / "page.h"
pages = [("INDEX_HTML", "index.html"), ("WIFI_HTML", "wifi.html")]
version = (root / "VERSION").read_text(encoding="utf-8").strip()
delim = "pzpage"

htmls = []
for name, fname in pages:
    html = (root / "web" / fname).read_text(encoding="utf-8").replace("__APP_VERSION__", version)
    if f'){delim}"' in html:
        raise SystemExit(f"{fname} contains the raw-string delimiter ){delim}\" - change it")
    htmls.append((name, fname, html))

# Changes whenever either page does, so browsers re-download it then (and only then).
etag = hashlib.sha1("".join(h for _, _, h in htmls).encode("utf-8")).hexdigest()[:12]

out = ["// GENERATED FILE - do not edit. Edit VERSION and the files in web/, then run tools/build_page.py",
       "#pragma once", "", f'#define APP_VERSION "{version}"', f'#define PAGE_ETAG "{etag}"', ""]
for name, fname, html in htmls:
    out.append(f'static const char {name}[] PROGMEM = R"{delim}(' + html + f'){delim}";')
    out.append("")
    print(f"{fname}: {len(html.encode('utf-8'))} bytes")

dst.write_text("\n".join(out), encoding="utf-8")
print(f"Wrote {dst.relative_to(root)} (version {version}, etag {etag})")
