# Project
- Stack: C++17 native audio plugin (x64 DLL, XAudio2) + Win32/GDI+ app + Dear ImGui overlay (DX11); MSVC (VS 2022), CMake >= 3.20; no SCS SDK needed (`src/scs_sdk_min.h`)
- Package manager: none (CMake `FetchContent` for Dear ImGui, pinned tag)

## Commands
- build + tests + release zip: `powershell -ExecutionPolicy Bypass -File scripts\build.ps1`
- configure / build: run through `scripts\build.ps1` (CMake project in the repo root, `build\` output)
- test: `ctest --test-dir build -C Release --output-on-failure` (`aa_tests` pure logic, `plugin_selftest` fake game loading the real DLL)
- manual overlay test (needs a screen and GPU/WARP): `build\Release\fake_game.exe --overlay <photo.bmp> [--mouse]`
- demo without the game: `build\Release\TrailerSounds.exe --demo`
- lint / typecheck: not detected (`.clang-format` in the repo; `/W4 /permissive- /WX`: zero warnings)

## Structure
- `src/` plugin (brake sounds, blinker alarm, audio engine, config, app bridge, hotkeys); `src/overlay/` in-game panel (hook + ImGui); `src/shared/` code shared with the app
- `app/` external window app (`TrailerSounds.exe`); `tests/` `tests.cpp`, `fake_game.cpp`
- `config/` default `.ini`; `assets/sounds/` shipped WAVs; `scripts/` build, promote, publish; `docs/` in-game test scripts

## Detected conventions
- `.clang-format`, `.editorconfig`; namespace `aa`; types `PascalCase`, functions/variables `camelCase`, private members trailing `_`, constants `kPascalCase`
- Identifiers in English; player-facing text and logs in Portuguese (screen texts PT/EN in `app/texts.cpp`)
- Pure logic lives in `aa_core` with tests; game thread callbacks never wait on other threads (see `CLAUDE.md` section 2.2); every numeric setting lives in `floatFields()` (section 2.3)

## Git
- Working branch: dev (feature/*, fix/* start from it and come back through a PR)
- Release branch: main (never committed to by hand; only `scripts/promote-to-main.ps1` updates it)
- Flow: feature/fix PR into dev; dev into main only with `scripts/promote-to-main.ps1 -Version X.Y.Z -Game A.B.x` (no PR, no GitHub merge)
- Deploy on push to the release branch: no (the plugin zip is released manually; no CI)
- Preview on push to the working branch: no
- Checks before PR: `scripts\build.ps1` (build + tests)
- Auto chain after /feature and /fix: commit (never open a dev into main PR)
- Release mechanism: none automatic; manual with the `release-standard` skill (`scripts/build.ps1`, `scripts/publish-release.ps1`)
- Last tag: v1.0.0+ets2.1.62.x
- Commit format: override: Conventional Commits in English (`type(scope): imperative summary`), scopes in `CLAUDE.md` section 1.3
- Deploy line in commits: no

## Playbooks
local

## User notes
