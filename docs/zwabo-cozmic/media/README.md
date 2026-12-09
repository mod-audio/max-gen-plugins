# COZMIC manual: how it is built (local test)

Uses Paulo Moura Silva's tools from SrMouraSilva/plugins-lv2 at commit `212147e` (`tools/manual`, `tools/media`,
`tools/modgui-preview`), copied outside this repository, with `paulo-tools-212147e.patch` applied:

* `serve.py`: serves `/resources/<file>` from the plugin's modgui first (as MOD UI does), then from mod-ui.
* `frame.html`: fills MOD UI's `{{#controls}}` from `?controls=a,b,c`.
* `record.mjs`: runs a scenario's `prepare()` before the first frame.

`scenarios.mjs` replaces `tools/media/scenarios.mjs` (it turns MOD UI's film-strip knobs with the math of mod-ui's film
widget). The preview bundle is `plugins/resources/zwabo-cozmic.lv2/` in the tools' folder, with this plugin's TTL,
`modgui.ttl`, `modgui/`, a `manifest.ttl` and the two presets in one `presets.ttl`; mod-ui is cloned next to it.

    node tools/media/record.mjs zwabo-cozmic quickstart
    uv run --python 3.12 --with markdown --with pillow python build_manual.py <tools>/tools/manual <this repository>

The builder needs Python 3.12 or newer. The page goes to `docs/zwabo-cozmic/<version of manual.json>/manual.html`.
