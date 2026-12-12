SkyUI 1.4 — GXT-only localization patch (GTA SA)
===================================================
Contents:
 source/Main.cpp        - user's supplied Main.cpp, with only UpdateText() changed
 source/PrivateText.h   - GXT MAIN/TKEY/TDAT reader, keeping the textLoader.Get API
 SkyUI/text/*.gxt      - merged language archives (five languages)
 MERGE_MANIFEST.json   - validation counts
 INSTALL.ps1           - guarded installation, source and GXT only

Each language GXT preserves the original game's table/mission payload and
adds SkyUI's compiled English fallback catalog, the existing SKCTRL TXT
translation, 28 language-specific UI_* entries, and selected menu aliases.
The FE_HLP* controller prompts still use native GTA/GInput text and glyph
handling; this patch intentionally does not alter that rendering logic.

Installation:
1. Close GTA San Andreas and back up your project and mod directory.
2. Run INSTALL.ps1 in PowerShell (it verifies the supplied Main.cpp version).
3. Rebuild ReleaseSA|Win32 using your normal VS/MSBuild setup.
4. Deploy the newly built SkyUI.asi only after a successful build.
5. Test all five languages, PC helpers, controller helpers, and MOD CONFIG.
6. Only after testing, move the five old SkyUI/text/*.txt files out of the
   installed mod directory. They are ignored by the patched GTA SA loader.

This environment cannot compile your Visual Studio project or launch GTA SA.
The binary archives have been structurally validated and all inserted key
values verified, but runtime compatibility still needs testing on your PC.

Limitations:
- The new reader is intended for GTA SA; GTA III / VC retain the TXT path.
- GXT strings use a single-byte character encoding. Translations were written
  as Latin-1 bytes; verify accented glyph appearance in game.
- The UI_* entries are stored as translation resources. Existing FE_HLP*
  prompts remain GTA-native to protect GInput and sprite behavior.

Installer v2: accepts verified original or already-patched Main.cpp (SHA-256).
