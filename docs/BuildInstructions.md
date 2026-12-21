# Instructions de compilation – PC Cleanup Pro

## Environnement de développement local (Windows)

1. Installer **Visual Studio 2022** avec la charge de travail « Développement Desktop en C++ ».
2. Installer **CMake** ≥ 3.21.
3. (Optionnel) Installer **WiX Toolset** v3.14 pour générer le MSI localement.

```powershell
git clone <url-du-depot>
cd PC-Cleanup-Pro
.\scripts\build.ps1 -Configuration Release
```

L’exécutable se trouve ensuite dans `build/release/bin/Release/PCCleanupPro.exe` (chemin exact selon le générateur).

## Compilation officielle (GitHub Actions)

Le workflow `.github/workflows/build-msi.yml` est le seul moyen supporté pour produire :

- `PCCleanupPro.exe` (Release x64)
- `PCCleanupPro-Setup-x64.msi`

Les artefacts sont disponibles dans l’onglet **Actions** du dépôt après chaque push sur `main` / `master` / `develop`.

## Points d’attention

- Ne jamais compiler l’application sous Linux / Google Colab.
- SQLite est récupéré automatiquement (amalgamation) dans le workflow CI.
- Les chemins d’include sont relatifs à `src/`.
- Le sous-système de l’exécutable est `WINDOWS` (pas de console).
