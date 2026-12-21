# PC Cleanup Pro

**Logiciel professionnel de nettoyage, maintenance et gestion du stockage Windows**

Application native Win32 (C++20 + Direct2D / DirectWrite) destinée à l’analyse, au nettoyage contrôlé et à l’optimisation raisonnée du stockage sous Windows 10 et Windows 11.

## Caractéristiques principales

- Interface moderne inspirée des outils professionnels (Microsoft PC Manager, Windows Settings, etc.)
- Analyse des fichiers temporaires, caches, fichiers volumineux, doublons, données anciennes
- Moteur de nettoyage sécurisé avec confirmation et historique
- Modules dédiés : Dashboard, Analyse, Nettoyage, Nettoyage Windows, Maintenance système, Analyse du stockage, Applications, Rapports, Paramètres
- Base de données SQLite locale (`%LOCALAPPDATA%\PCCleanupPro\`)
- Thèmes clair / sombre / système
- Installateur MSI classique

## Architecture technique

| Élément              | Technologie              |
|----------------------|--------------------------|
| Langage              | C++20                    |
| Interface            | Win32 API native         |
| Rendu                | Direct2D + DirectWrite   |
| Build system         | CMake ≥ 3.21             |
| Compilateur          | MSVC (Visual Studio 2022)|
| Base de données      | SQLite                   |
| Installateur         | WiX Toolset              |
| CI / CD              | GitHub Actions (windows-latest) |

## Structure du dépôt

```
PC-Cleanup-Pro/
├── .github/workflows/     # Workflow de compilation + génération MSI
├── cmake/                 # Modules CMake
├── src/                   # Code source principal
│   ├── Application/
│   ├── Core/              # Logger, Config, Database, System, Security, Utilities
│   ├── UI/                # Fenêtre, navigation, contrôles, pages
│   ├── Services/          # Moteurs d’analyse, nettoyage, monitoring…
│   ├── Models/
│   └── Resources/
├── installer/             # Fichiers WiX
├── tests/
├── scripts/               # Scripts PowerShell de build local
└── docs/
```

## Compilation

### Prérequis

- Windows 10/11
- Visual Studio 2022 (Desktop development with C++)
- CMake ≥ 3.21
- WiX Toolset v3.14 (pour le MSI)

### Build local

```powershell
.\scripts\build.ps1 -Configuration Release
```

Ou manuellement :

```powershell
cmake -B build/release -S . -G "Visual Studio 17 2022" -A x64
cmake --build build/release --config Release
```

### Compilation et packaging (recommandé)

Le workflow GitHub Actions (`.github/workflows/build-msi.yml`) est le **seul** environnement prévu pour produire l’exécutable Release x64 et l’installateur `PCCleanupPro-Setup-x64.msi`.

1. Poussez le code sur la branche `main` (ou `master` / `develop`).
2. Le workflow s’exécute automatiquement sur `windows-latest`.
3. Les artefacts (`PCCleanupPro.exe` + MSI) sont publiés et téléchargeables depuis l’onglet Actions.

## Données utilisateur

Toutes les données persistantes sont stockées dans :

```
%LOCALAPPDATA%\PCCleanupPro\
├── Database\PCCleanupPro.db
├── Configuration\settings.json
├── Logs\
├── Reports\
└── Cache\
```

## Sécurité du nettoyage

- Aucune suppression automatique de fichiers système critiques
- Confirmation obligatoire pour les opérations sensibles
- Vérification des chemins
- Distinction claire entre fichiers détectés / sélectionnés / réellement supprimés
- Privilèges administrateur demandés uniquement lorsque nécessaire

## Licence

Voir le fichier [LICENSE](LICENSE).

## Contribution / Développement

Le projet est volontairement modulaire. Les prochains chantiers prioritaires sont :

1. Finaliser le rendu Direct2D des pages (Dashboard en premier)
2. Implémenter les scanners d’analyse (TempFileScanner, LargeFileScanner…)
3. Brancher le moteur de nettoyage sécurisé
4. Compléter les contrôles UI réutilisables
5. Ajouter les tests unitaires réels

---

**PC Cleanup Pro** – Un véritable outil de maintenance Windows, pas une démo.
