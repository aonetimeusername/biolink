# Changes

Dates are from the project's build notes (2026).

## 1.1 — 1 December
- Calculator: the add-in writes nothing to USB until the Mac app says it is
  ready. Before this, a plugged-in cable with no Mac app running made the
  calculator slow and could hang it.
- The Mac app did not change and still shows 1.0 in its window.

## 1.0 — 27 November
- First version: reproduction in plants, transport in plants and Alternative
  to Practical. Shares the calculator editor, USB link, phrase search and Mac
  bridge with MathLink.
- Ready answers on the calculator (F4 twice): they open without the Mac.
- Phrases, question forms and offline revision notes under OPTN; F5 symbols
  for multiple-choice options; own icon.

## Packaging of this public release (9 December)
- Calculator sources and `BIOLINK.g3a` are the 1.1 build as installed on the
  calculator; nothing was rebuilt. It holds 326 phrases and 172 ready answers.
- `bridge.py`: the USB error hint now points to `installer.py`.
- `installer.py` builds the Mac app from source on the user's Mac (no prebuilt
  Mac app is shipped); `--backend codex` switches the AI.
