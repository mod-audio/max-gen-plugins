"""Builds docs/zwabo-cozmic/<version>/manual.html in max-gen-plugins with Paulo's builder (212147e), unchanged."""
import json
import sys
from pathlib import Path

sys.path.insert(0, sys.argv[1])  # Paulo's tools/manual
import build_manual_html as b

repo = Path(sys.argv[2])
docs = repo / "docs" / "zwabo-cozmic"
config = json.loads((docs / "manual.json").read_text())
version = config["version"].lstrip("v")
page = b.render((docs / "manual.md").read_text(encoding="utf-8"), docs, config, "zwabo-cozmic")
out = docs / version / "manual.html"
out.parent.mkdir(parents=True, exist_ok=True)
out.write_text(page, encoding="utf-8")
print(f"{out}: {len(page) // 1024} KB")
