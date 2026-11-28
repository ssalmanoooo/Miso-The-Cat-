"""Embed the local HTML page in an Arduino PROGMEM header."""
from pathlib import Path

project = Path(__file__).resolve().parent.parent
folder = project / "Virtual_Cat"
html = (folder / "index.html").read_text(encoding="utf-8-sig")
if ')CATPAGE"' in html:
    raise ValueError("HTML contains the raw-string delimiter.")
header = '#pragma once\nconst char CAT_PAGE[] PROGMEM = R"CATPAGE(' + html + ')CATPAGE";\n'
(folder / "cat_page.h").write_text(header, encoding="utf-8")
print("Updated Virtual_Cat/cat_page.h")
