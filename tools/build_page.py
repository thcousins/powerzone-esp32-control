#!/usr/bin/env python3
"""Embed web/index.html into firmware/PowerZoneControl/page.h.

Run from the repository root after editing the page:
    python3 tools/build_page.py
"""
from pathlib import Path

root = Path(__file__).resolve().parent.parent
src = root / "web" / "index.html"
dst = root / "firmware" / "PowerZoneControl" / "page.h"

html = src.read_text(encoding="utf-8")
delim = "pzpage"
if f'){delim}"' in html:
    raise SystemExit(f"index.html contains the raw-string delimiter ){delim}\" - change it")

dst.write_text(
    "// GENERATED FILE - do not edit. Edit web/index.html and run tools/build_page.py\n"
    "#pragma once\n\n"
    f'static const char INDEX_HTML[] PROGMEM = R"{delim}(' + html + f'){delim}";\n',
    encoding="utf-8",
)
print(f"Wrote {dst.relative_to(root)} ({len(html.encode('utf-8'))} bytes of HTML)")
