# Architecture de PC Cleanup Pro

## Vue d’ensemble

PC Cleanup Pro est une application Windows native (Win32) écrite en C++20.
Elle suit une architecture en couches claire :

```
┌─────────────────────────────────────────────────────────┐
│                    UI Layer (Direct2D)                  │
│  MainWindow · Sidebar · Pages · Controls · Dialogs      │
├─────────────────────────────────────────────────────────┤
│                 Application Layer                       │
│  Application · ApplicationContext · NavigationManager   │
├─────────────────────────────────────────────────────────┤
│                   Services Layer                        │
│  AnalysisEngine · CleanupEngine · SystemMonitor · …     │
├─────────────────────────────────────────────────────────┤
│                    Core Layer                           │
│  Logger · Configuration · Database · SystemInfo · …     │
├─────────────────────────────────────────────────────────┤
│                  Windows Platform                       │
│  Win32 · Direct2D · DirectWrite · SQLite · Shell APIs   │
└─────────────────────────────────────────────────────────┘
```

## Principes

- **Séparation stricte** entre interface, logique métier et accès système.
- **Singletons contrôlés** pour les services transverses (Logger, Database, Config).
- **Pas de magie** : toutes les opérations de nettoyage passent par des chemins validés et des confirmations.
- **Données utilisateur** uniquement dans `%LOCALAPPDATA%\PCCleanupPro\`.

## Modules principaux

| Module              | Responsabilité                                      |
|---------------------|-----------------------------------------------------|
| Dashboard           | Vue d’ensemble, métriques live, raccourcis          |
| Analysis            | Moteur d’analyse multi-catégories                   |
| Cleanup             | Exécution contrôlée des suppressions                |
| WindowsCleanup      | Caches Windows, corbeille, journaux, WinSxS (info)  |
| SystemMaintenance   | Infos système, stockage réservé, DISM               |
| StorageAnalysis     | Fichiers volumineux, doublons, anciens fichiers     |
| Applications        | Liste des apps, caches applicatifs, résidus         |
| Reports             | Historique, statistiques, export CSV/JSON/TXT       |
| Settings            | Configuration complète de l’application             |

## Flux typique d’une analyse + nettoyage

1. L’utilisateur lance une analyse depuis l’UI.
2. `AnalysisEngine` orchestre les scanners (TempFileScanner, etc.).
3. Les résultats sont stockés en base et présentés dans l’UI.
4. L’utilisateur sélectionne les éléments à nettoyer.
5. `CleanupEngine` + `SafeFileDeleter` effectuent les suppressions avec journalisation.
6. Un rapport est généré et l’historique mis à jour.
