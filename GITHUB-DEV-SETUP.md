# SkyUI dev-branch build workflow

This package installs *only* GitHub configuration, a build script, `.gitignore`, and this guide. It does not modify `Main.cpp`, change game files, push to GitHub, or deploy the ASI.

## Intended branches
- `main`: stable/tested source. Don't push experimental changes directly.
- `dev`: fixed integration branch. Every push builds `ReleaseSA|Win32` and stores `SkyUI.asi` as a GitHub Actions artifact.
- `feature/<topic>`: optional feature branches; merge into `dev` after review and testing.

## Requirements
1. A **private GitHub repository** containing the **complete SkyUI source tree**, including project files, headers, ImGui sources, and permitted assets. The small diagnostic ZIPs shared in chat are not a complete repository.
2. The repo should have a `main` branch and a `dev` branch.
3. A **trusted, dedicated Windows self-hosted GitHub Actions runner** labelled `skyui-build` in addition to standard `self-hosted`, `Windows`, and `X64` labels. On the runner, install the Visual Studio version/toolset referenced in `sky-ui.vcxproj` (`v145` in the examined project), Windows SDK, and plugin-sdk at `C:\GTA-Modding\plugin-sdk` including `output\lib\plugin.lib` and `safetyhook\safetyhook.hpp`. SDK headers and libs must match the game target. The runner must have access to the project's complete dependencies.
4. The project uses an absolute `#include "C:/GTA-Modding/plugin-sdk/safetyhook/safetyhook.hpp"`. That's why a generic hosted runner is *not* configured by default.

## Setup
1. On GitHub create a **private** SkyUI repository. Push the complete project to `main` using your normal Git flow. If you have no repository yet, from the project root run `git init`, `git add .`, `git commit -m "Import working SkyUI source"`, `git branch -M main`, `git remote add origin <YOUR_PRIVATE_REPO_URL>`, and `git push -u origin main`. Review `git status` and `git diff --cached` before committing to avoid committing proprietary assets or credentials.
2. Create fixed dev branch: `git switch -c dev` then `git push -u origin dev`. If it already exists: `git fetch origin` and `git switch dev` (or `git switch -c dev --track origin/dev`). No force pushes.
3. In GitHub repository **Settings > Actions > Runners > New self-hosted runner**, install/register the Windows runner on a trusted machine. Assign label `skyui-build`; configure it to stay online for CI. **Do not run untrusted fork pull requests on this machine.** This workflow triggers only on `push` to `dev` and manual `workflow_dispatch`.
4. Recommended branch rules: protect `main` against direct pushes; require a PR from `dev` and manual in-game testing before merge. Limit who can push to `dev`. Consider requiring the SkyUI Dev Build status check for `dev` in GitHub rulesets after the first successful job.
5. Push a change to `dev` and check **Actions > SkyUI Dev Build**. The downloadable `SkyUI-ReleaseSA-Win32-<sha>` artifact contains only `SkyUI.asi`; it is **not** automatically deployed.

## Local verification
From the project's root:
```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File '.\scripts\Build-SkyUI.ps1'
```

## Collaboration rules
- Feature branch -> PR/merge into `dev` -> CI compiles -> manual GTA SA smoke-test -> PR from `dev` into `main` for a stable version.
- Treat compiled ASIs as development artifacts until tested in-game. Keep backup/install scripts separate from the repo's history unless explicitly maintained.
- Avoid pushing large game assets, user configuration values, modded game binaries, or licensed plugin-sdk binary files you don't have redistribution permission for.
- Self-hosted runners on private repos may require GitHub Actions plan/runner permissions. Runners must be secured and kept online. Do not expose the runner to untrusted contributors' code.

## Notes
The examined `sky-ui.vcxproj` uses toolset `v145` and `ReleaseSA|Win32`. If this toolset is not available on your runner, the build will fail until it is installed or the project is intentionally migrated and retested. The workflow does not assume the GitHub-hosted `windows-latest` runner can compile this legacy SDK project.
