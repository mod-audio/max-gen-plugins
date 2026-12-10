# CLAUDE-LOG

Contributor log for this repo (see `mod-publishing-ops/CLAUDE.md`, "Contributor log"). Append, don't rewrite.

## 2026-10-14 — João (joao@mod.audio), MacBook — MIRRORZ → MIRRORZz (zwabo): work in progress, ON HOLD

- zwabo sent the MIRRORZz gen~ export (`gen_exported.cpp/.h`) plus his own bundle, and confirmed
  by email to João that the ISC licence carries over (same as the current Store version).
- Branch `joao/zwabo-mirrorz` (local only: no push access to mod-audio/max-gen-plugins):
  - `plugins/zwabo-mirrorz/gen_exported.*`: new export, as-is. 11 params; gen~ sorts them
    alphabetically, so `RandSpdOn`/`RandSpeed` land at indexes 7–8 and a new `urn` output lands at 14.
    João's call: keep zwabo's order. Symbols are unchanged, so pedalboards load by symbol.
  - `custom-ttl/zwabo-mirrorz/zwabo-mirrorz_dsp.ttl`: zwabo's ports, defaults (ENV 99, dry_wet 0.5)
    and name **MIRRORZz**. The URI stays `urn:maxgen:zwabo:mirrorz`. `lv2:integer` was dropped from
    `speed`, otherwise HALF SPEED (0.5) can't be selected. `minorVersion` 2 → 3.
  - `DistrhoPluginInfo.h`: name MIRRORZz, version 0.3.0.
  - `custom-ttl/zwabo-mirrorz/modgui/`: zwabo's GUI, plus his manual `MIRRORZz.pdf` linked via
    `modgui:documentation`. His template expected a dropdown + 3 knobs but only 3 ports are listed,
    so dry_wet vanished. Switched to the plain 3-knob template (`modgui:panel "3-knobs"`), which
    matches the picture in his PDF.
- Tested on João's Dwarf (v1.14.0.3364) via `/sdk/install`. The DSP is fine (~16% alone, no
  xruns). The old pedalboard "Modulation + Delays V2" restores all values, cables and its MIDI bypass. The manual is served.
  João's quick sound check: OK.
- **On hold:** knob placement still looks wrong to João (zwabo's CSS was written for his own
  layout). João is asking zwabo for new files (knob placement, other controls, updated
  screenshot/thumbnail). The builder recipe (`MAX_GEN_ZWABO_VERSION`) isn't bumped yet, since that
  needs this branch pushed and merged upstream. Not published.

## 2026-10-16 — João (joao@mod.audio), MacBook — MIRRORZz GUI: zwabo's fixed modgui, hold lifted

- zwabo sent an updated `modgui.ttl` and screenshot (his HTML and CSS are unchanged). The new
  `modgui.ttl` lists 4 ports (ENV, dry_wet, speed, RandSpeed), matching his 1-select + 3-knobs
  template, which fixes the missing DRY_WET.
- Reverted the 2026-10-14 3-knob workaround: zwabo's original `icon-mirrorzz.html` again, his
  `modgui.ttl` (`modgui:panel "1-select-3-knobs"`) with only the URI kept as
  `urn:maxgen:zwabo:mirrorz` and the `modgui:documentation` line for `MIRRORZz.pdf`, and his new
  screenshot (DRY_WET · SPEED · RANDSPEED). FILTER is no longer a GUI knob but is still a port.
- Rebuilt for Dwarf, Duo X and Duo (the Duo reuses the Dwarf's `manifest.ttl`, because ttl
  generation can't run for armhf). Installed on João's Dwarf via `/sdk/install`. João checked the
  GUI: correct.
- Still local only (no push access). Next: push + PR, bump `MAX_GEN_ZWABO_VERSION` in
  mod-plugin-builder, then João's beta-or-not call and Gianfranco's OK to replace the live
  plugin. Not published.
- 2026-10-16, Duo X + Duo test of 7bb44fe (all v1.14.0.3364): installs cleanly (the Duo upgraded from
  the Store's 0.2.0; the copied `manifest.ttl` works), GUI renders as zwabo's screenshot, full control
  sweep + worst case (random speed max, wet, trigger+loop held) with 0 new xruns. DSP cost: Duo
  ~11% (worst ~13%), Duo X within noise. Neither device has a saved board using MIRRORZ.
- 2026-10-16, Duo X re-test with USB audio mode off (it had been using most of the DSP): empty board
  ~7.1%, with MIRRORZz ~8.9% (worst case 9.0%), so MIRRORZz costs ~2% on the Duo X. Control sweep +
  worst case: 0 xruns. GUI correct.

## 2026-10-21 — João (joao@mod.audio), MacBook — MIRRORZz factory presets from zwabo

- zwabo shared 6 presets (Speed x1, Speed x0.5, Speed x2, Speed random, Subtle and close,
  Filtered shadow). He saved them from his own build (`urn:maxgen:MIRRORZz`), so they now point at
  `urn:maxgen:zwabo:mirrorz#preset001`–`006`. Values unchanged.
- New `custom-ttl/zwabo-mirrorz/presets.ttl`, plus a `manifest.ttl` that lists them: DPF only
  writes presets for plugins with programs, and the Makefile copies `custom-ttl/*.ttl` over the
  generated files. This also replaces the Duo's copied-manifest workaround.
- Factory presets, as João asked: they ship in the bundle, so mod-ui lists them under Factory
  (empty `path`), not User.
- Dwarf (v1.14.0.3364): all 6 under Factory in the web UI, each loads with the expected values,
  DSP ~19–20% on the board, no new xruns. João listened: sounds good. Duo X and Duo not re-tested
  (same TTL files; João's call). With the PDF manual, MIRRORZz now meets the main-store rule
  (docs + presets).
- Still local only (no push access). Not published.

## 2026-10-27 — João (joao@mod.audio), MacBook (Apple Silicon) — MIRRORZz port groups

- Branch `joao/zwabo-mirrorz-port-groups` (`cfc4bd8`): control port groups in
  `custom-ttl/zwabo-mirrorz/zwabo-mirrorz_dsp.ttl`, for the main-store port-groups rule (2026-10-26). Grouping chosen
  by João from the manual's parameter descriptions: **Reverse** (TRIGGER, LOOP, ENV), **Speed** (SPEED, RANDSPDON,
  RANDSPEED; symbol `speed_group` so it differs from the `speed` port), **Tone & Mix** (FILTER, DRY_WET). Read-only
  outputs BILL, BOUL, urn left ungrouped. Same form as builder PR #212 (`pg:InputGroup`, `lv2:index`). TTL only.
- Built for moddwarf-new (only the Dwarf was connected); the bundle's TTL is identical to the commit.
- Dwarf (v1.14.0.3366): mod-ui reads the 3 groups as valid and assigns all 8 controls; 6 factory presets load;
  DSP ~19–20% on the board, bypass ×4, 0 xruns. Settings panel not checked by eye yet. Duo X and Duo not re-tested
  (same TTL on every platform).
- Not merged, not published. After the merge, the builder pin moves again (from `f005a97`).

## 2026-12-02 — João (Claude Code, MacBook): COZMIC online-manual test, local only

- Test of the online-manual system (João and Gianfranco, 2026-12-02: manual in the mod-audio fork, one per plugin
  version, no copy in the bundle). Local branch `joao/cozmic-online-manual`, not pushed, nothing published.
- Draft manual: `docs/zwabo-cozmic/manual.md` + `manual.json`, built with Paulo Moura Silva's builder (SrMouraSilva/plugins-lv2
  `tools/manual/` at 212147e, run unchanged from outside the repo) to `docs/zwabo-cozmic/0.0/manual.html` (194 KB).
- Sources: zwabo's README (this repo and zwaba/COZMICS), `custom-ttl/zwabo-cozmic/*.ttl`, the two factory presets,
  forum t/10801. Gaps are marked "To fill" in the manual.
- Bundle unchanged: no `modgui:documentation`, COZMIC stays beta (`"stable": false`); main store waits for the test.

## 2026-12-02 (later) — João (Claude Code, MacBook): COZMIC manual for zwabo's V.2, Quick Start animation (local)

- zwabo's V.2 (zwaba/COZMICS 585ae92, 2024-10-14) forked: `mod-audio/COZMICS` (fork of zwaba/COZMICS; 585ae92 is on
  its `main`, compare: identical). The repository holds only a built `COZMIC_dsp.so` (ELF aarch64) and TTLs, **no gen~
  source**: MOD's build cannot move to V.2 until zwabo provides the gen~ export. Build unchanged (still the pre-V.2 code).
- V.2 against MOD's build: FadeOut port removed (Reset fades over Time), presets set Mix 1, URI in zwabo's TTL is
  `urn:maxgen:COZMIC` (ours `urn:maxgen:zwabo:cozmic`), zwabo's licence GPL-3.0 (our TTL says ISC).
- Manual text updated to V.2 (`docs/zwabo-cozmic/manual.md`); built to `docs/zwabo-cozmic/V.2/manual.html` (folder
  name until the plugin version is set). The 0.0 manual stays as it was.
- Quick Start animation `docs/zwabo-cozmic/images/zwabo-cozmic-quickstart.webp` + `.gif` (179 KB / 294 KB), made with
  Paulo Moura Silva's tools/media + tools/modgui-preview (212147e), run from outside the repo with three local patches:
  serve `/resources/` from the plugin's modgui, fill `{{#controls}}` from `?controls=`, and turn MOD UI's film-strip
  knobs with the math of mod-ui's film widget; plus a `prepare` step so the loop starts in the same state it ends.

## 2026-12-03 — João (joao@mod.audio), MacBook — COZMIC manual rewritten from zwabo's PDF (local)

- zwabo sent a newer version than V.2 (random speed, no Disto), with source, presets and COZMIC.pdf. They are on
  `mod-audio/COZMICS`, branch `joao/random-speed-source` (`007d1e2`).
- `docs/zwabo-cozmic/manual.md` now describes that version; page built to `docs/zwabo-cozmic/next/` (was `V.2/`; the
  folder takes the plugin's version number once set). Still a draft, still local.
- Later: version set to 1.0 (João); the page is now `docs/zwabo-cozmic/1.0/manual.html`.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC manual: video thumbnail, settings screenshot, tips

- The demo video is a thumbnail card now (`images/zwabo-cozmic-demo-video.jpg`, YouTube's thumbnail cropped to 16:9,
  title "COZMIC demo" from YouTube). João: from now on every video or Pedalboard Feed link in a manual is a thumbnail.
- "In the settings" has a screenshot of the settings page (`images/zwabo-cozmic-settings.png`), taken on the MOD Dwarf
  (v1.14.0.3373) from the 1.0 test build.
- Tips rewritten as plain manual tips (no quotes), from forum thread t/10801 posts #7 (CV on REC and Reverse, a button
  stepping through Speed) and #8 (Reset). CV and footswitch tips still "To check" on a unit.
- Page rebuilt: `docs/zwabo-cozmic/1.0/manual.html`.
- Later: settings screenshot retaken with the port groups (build `a277c3f` on `joao/cozmic-random-speed`), groups named
  in the text.
- Later: DSP answer corrected to the 1.0 build measured on 2026-12-09 (Duo X about 4%, Duo about 12%).

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC 1.0: João's sound check on the Dwarf; manual

- MOD Dwarf, default board, COZMIC in series (capture → COZMIC → Gain2x2), test build of 12-09. João's sound check:
  Quick Start, Reset, Feedback, Time, Speed and random speed, Reverse, Filter, bypass (no jump in volume), Mix: all good.
  Crossfeed with Feedback "can get quickly really loud".
- Manual: Crossfeed row says so in bold, and a warning callout ("Watch your volume") after the panel controls table
  (wording Claude's, João asked for stronger wording and a callout). Licence row: GPL-3.0-or-later.
- Still open: the 7 presets checked by ear; the footswitch and CV tips ("To check" box), board script
  `~/mod-workdir-logs/setup-cozmic-cv.sh` ready, not run yet.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC 1.0: presets by ear, footswitch and CV tips

- João: the 7 presets all good.
- Footswitch and CV tips tested on the Dwarf with `~/mod-workdir-logs/setup-cozmic-cv.sh` (CV Clock 60 BPM → two
  Random Generators as CV sources → REC and Reverse; Speed on footswitch 1). João: both work. mod-ui accepted the
  footswitch assignment (`hw_map` sent) but never answered the HTTP call; the script now times out after 15 s.
- Manual: both tips kept, "To check" box and its mention in the draft note removed.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC manual: pedalboard card for the CV tip

- João shared the CV test board on the MOD Pedalboard Feed for the manual ("COZMIC random REC and Reverse",
  https://pedalboards.moddevices.com/pedalboards/6b1964960f2598767b744ebe). It is the manual's pedalboard, not the
  marketing one, and does not replace it (João).
- Manual: thumbnail card under the CV tip (`images/zwabo-cozmic-cv-pedalboard.jpg`, from the Feed's preview image).
- `manual.md` brought in line with the earlier HTML-only edits (Crossfeed warning, licence row, To check box removed),
  then the page rebuilt from it with Paulo's builder (`212147e` + patch): the new page differs from the hand-edited one
  only by line wrapping and the card.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC manual: no Max gen~ / Soma Labs line in the intro

- João: "built with Max gen~, inspired by the Soma Labs Cosmos" is not necessary and could raise issues. The intro now
  reads "Four asynchronous delay lines. An ambient tool by zwabo." `manual.md` changed, page rebuilt. Soma Labs / Cosmos
  appear nowhere else in the manual or the TTL. The Specifications row "Built with: Max gen~" is unchanged.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC manual: review markers out

- João: keep the Specifications row "Built with: Max gen~"; remove all draft and "From the code" markers.
- Removed: DRAFT in the edition line (`manual.json`) and the line under the title, the "Draft for review" box. The
  "From the code" box is now a plain "Good to know" note (its three points were checked in João's sound check). Page
  rebuilt; a search of the page for draft / to check / from the code / not yet checked finds nothing.
- `docs/zwabo-cozmic/0.0/manual.html` (the first test draft, `924915c`) still has its markers: left for João to decide.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC manual: old test draft deleted

- João: delete `docs/zwabo-cozmic/0.0/manual.html` (first test draft, `924915c`, still with draft markers). The 1.0
  manual replaces it.
## 2026-12-03 — João (joao@mod.audio), MacBook — COZMIC: zwabo's new version, built and tested on the Dwarf (local)

- New gen~ source from zwabo (`mod-audio/COZMICS` `007d1e2`): adds RandSpdOn and RandSpeed, removes Disto and FadeOut.
- TTL updated to match. Five factory presets (`presets.ttl` + `manifest.ttl`, as MIRRORZz): zwabo's, pointed at
  `urn:maxgen:zwabo:cozmic`; SIMPLE and DOUBLE without Disto and with random speed off.
- Dwarf (v1.14.0.3373, 128 frames), local build: 0 xruns (6 adds/removes, 5 presets, control sweep, worst case, bypass);
  DSP ~12% on the empty board, ~19% with COZMIC. GUI OK. Duo X and Duo not tested. Not listened to yet.
- Local branch `joao/cozmic-random-speed`: not pushed, not published. Version number still 0.0. Publishing waits for
  Gianfranco's answer on the licence of the generated code (mod-plugin-ops notes, 2026-12-03).
- Later the same day, Duo X (v1.14.0.3370) and Duo (v1.14.0.3364), same test: 0 xruns, 5 presets load, GUI OK. DSP: Duo X
  ~7% → ~9%, Duo ~12% → ~23%. The Duo build skips the TTL generator (32-bit, can't run on this Mac): all TTL is in `custom-ttl`.
- Version set to 1.0 (João): `lv2:minorVersion 1`, `microVersion 0`. The store beta is 0.0. The builds on the units still say 0.0.

## 2026-12-08 — João (joao@mod.audio), MacBook — COZMIC: zwabo's new presets (7 in all)

- zwabo sent João (forum DM, zip of 2026-12-05) a new PDF manual and two preset files. His PDF lists five presets: 2600 dbl
  max rev, Random 1, FeedBack 0.31, FeedBack 0.31 reverse, FdBk filt 0.31. He dropped a Disto preset (not satisfying).
- João's calls: keep SIMPLE 2500 ms and DOUBLE 4000 ms (the manual's Quick Start uses them) and add zwabo's; "FdBk 0.31
  reverse" takes zwabo's new values (Mix 0.5 → 1, Filter_On on → off).
- Two presets fixed on our side (João's go-ahead; my inference from zwabo's PDF, to confirm with him):
  - `preset006` "FeedBack 0.31": no file sent. Copy of his "FdBk 0.31 reverse" with Reverse off.
  - `preset007` "FdBk filt 0.31 reverse": his file, but Filter_On set on (his file had it off with Filter −95.7; the PDF
    says "with Filter On").
- All 7 parse and stay in their port ranges. Not built or tested on a unit yet.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC 1.0 with 7 presets: build and MOD Dwarf test

- Built `d1206f1` for Dwarf, Duo X and Duo (`~/mod-workdir-logs/build-cozmic.sh`): all three OK, 7 presets in the
  bundle.
- MOD Dwarf (v1.14.0.3373), default board, wired in series (`test-cozmic.sh`): COZMIC 1.0 installs, all 7 presets load
  and set the values in the manual's table, control sweep, switches, worst case, bypass, add/remove: 0 xruns. DSP
  19.3% with COZMIC against 11.9% baseline (about 7%, as before). GUI: 7 controls, no broken images.
- Test build left installed on the Dwarf. Duo X and Duo not tested with this build.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC: port groups, documentation and forum links

- João asked for port groups and all the links before the Duo X / Duo tests.
- Port groups (`pg:InputGroup`, as for MIRRORZz; the grouping is Claude's proposal): Record (REC, Reset), Delay lines
  (Time, Feedback, Crossfeed, Double, Reverse), Speed (Speed, RandSpdOn, RandSpeed), Tone & Mix (Filter_On, Filter,
  Mix). Output meters delay1–4 and urn left without a group.
- `modgui:discussionURL <https://forum.mod.audio/t/cozmic-asynchronous-delay-lines/10801>` (in `<>`, not quoted).
- `modgui:documentation <modgui/manual.html>`: a redirect to
  `https://mod-audio.github.io/max-gen-plugins/zwabo-cozmic/1.0/manual.html`, as for Taj Mahal. That URL does not
  answer yet: GitHub Pages is not on for max-gen-plugins and the manual is on branch `joao/cozmic-online-manual`.
- Rebuilt for Dwarf, Duo X and Duo (all OK). MOD Dwarf (v1.14.0.3373), default board, series: installs, 7 presets,
  sweep, switches, worst case, bypass, add/remove: 0 xruns, DSP 19.3% against 12.0% baseline. mod-ui reports the four
  groups, the documentation file and the discussion URL; the settings panel shows the groups.
- MOD Duo X (v1.14.0.3373) and MOD Duo (v1.14.0.3364), same build and test, default board, series: both pass, 0 xruns,
  7 presets, groups and links reported by mod-ui. DSP with COZMIC against baseline: Duo X 11.3% vs 7.0% (about 4%),
  Duo 23.5% vs 11.7% (about 12%). The Duo X run was repeated after the USB cable was swapped mid-test.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC: licence GPLv3

- Gianfranco's answer (mod-plugin-ops notes, 2026-12-09): the code Max generates is offered under Cycling '74's
  licence or GPLv3; we take GPLv3, so the plugin as a whole is GPLv3. The repository's ISC `LICENSE` stays for the
  wrapper code. João asked for the change.
- `doap:license <http://spdx.org/licenses/GPL-3.0-only.html>` (was ISC). "Only", not "or later": the gen~ header says
  "GPL Version 3" with no "or later" (Claude's reading).
- Not rebuilt or retested: metadata only.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC: GPL-3.0-or-later

- João: "it can be or later". `doap:license <http://spdx.org/licenses/GPL-3.0-or-later.html>` (was GPL-3.0-only from
  `7f429a0`). Metadata only, not rebuilt.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC: description typo

- João: "Ambiant" should be "Ambient". TTL description now "Ambient tool with 4 asynchronous delay lines, a crossfeed
  between the lines and more features" (also the space before the comma). Metadata only, not rebuilt.
- Same spelling in stuttter (`custom-ttl/zwabo-stuttter/`, README): left as it is, not part of this work.
## 2026-12-09 — João (joao@mod.audio), MacBook — MIRRORZz: licence GPLv3

- Gianfranco's answer (mod-plugin-ops notes, 2026-12-09): MIRRORZz's gen~ code has the same dual-licence header as
  the new COZMIC (Cycling '74's licence or GPLv3); we take GPLv3. João asked for the change now; it reaches the store at
  MIRRORZz's next publish (the builder recipe pins a commit).
- `doap:license <http://spdx.org/licenses/GPL-3.0-only.html>` (was ISC). The repository's ISC `LICENSE` stays for the
  wrapper code.
- Not rebuilt or retested: metadata only.

## 2026-12-09 — João (joao@mod.audio), MacBook — MIRRORZz: GPL-3.0-or-later

- João: "it can be or later". `doap:license <http://spdx.org/licenses/GPL-3.0-or-later.html>` (was GPL-3.0-only from
  PR #9). Metadata only, not rebuilt; reaches the store at MIRRORZz's next publish.

## 2026-12-09 — João (joao@mod.audio), MacBook — COZMIC: manual online on the COZMICS fork

- GitHub Pages could not be turned on for max-gen-plugins (João has push, not admin). João chose the plugin's fork
  instead, as for Taj Mahal: `mod-audio/COZMICS`, branch `joao/manuals`, `/docs`. The manual page is a copy of
  `docs/zwabo-cozmic/1.0/manual.html` here (its source stays in this repository).
- `custom-ttl/zwabo-cozmic/modgui/manual.html` (the "See documentation" redirect) now points at
  https://mod-audio.github.io/COZMICS/zwabo-cozmic/1.0/manual.html.

## 2026-12-10 — João (joao@mod.audio), MacBook — COZMIC, MIRRORZz: GPL-3.0-only; COZMIC 1.0 in the main store

- Gianfranco (notes 2026-12-09): the Cycling '74 gen~ header grants "GPL Version 3" with no "or later". PR #14
  (`e279c19`): both TTLs `GPL-3.0-only`, licence row of the COZMIC manual (source and 1.0 HTML). Live manual on
  mod-audio/COZMICS: PR #1 (branch `joao/manuals`). PR to zwabo: zwaba/COZMICS #2 (open).
- COZMIC 1.0 published to the **main store** from pin `e279c19`: release `6b1ac80361208ae23d606695` (builder #233,
  publisher #37/#38/#39). MIRRORZz's licence change reaches the store at its next publish.
