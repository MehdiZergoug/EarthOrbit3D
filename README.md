# EarthOrbit3D

Simulation 3D en temps réel de la trajectoire orbitale de la Terre autour du Soleil en C++20, basée sur la mécanique képlérienne (époque J2000.0) et propulsée par la bibliothèque graphique Raylib.

## Structure du projet

```text
EarthOrbit3D/
├── .gitignore
├── CMakeLists.txt
├── README.md
├── include/
│   ├── Earth.hpp       # Modele physique et equations de Kepler (3D)
│   └── Graphics.hpp    # Gestion de la fenetre et du rendu 3D Raylib
└── src/
    ├── Earth.cpp
    ├── Graphics.cpp
    └── main.cpp        # Point d'entree minimaliste
```

## Prérequis (Windows / MSYS2 UCRT64)

Assurez-vous d'avoir installé le compilateur GCC (C++20) et Raylib via MSYS2 :

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

## Compilation (Build) et Exécution

### Option 1 : Compilation directe avec `g++` (PowerShell)

Ouvrez un terminal dans le dossier racine `EarthOrbit3D` et exécutez :

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
g++ -std=c++20 -Iinclude src/main.cpp src/Earth.cpp src/Graphics.cpp -o EarthOrbit3D.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Pour lancer l'application :

```powershell
.\EarthOrbit3D.exe
```

### Option 2 : Compilation avec CMake et Ninja

Si `cmake` et `ninja` sont installés dans votre environnement MSYS2 :

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
cmake -B build -G Ninja
cmake --build build
.\build\EarthOrbit3D.exe
```

## Contrôles

- **Clic droit maintenu + Souris** : Orienter la caméra librement en 3D.
- **Clic droit maintenu + WASD (ou ZQSD)** : Déplacer la caméra dans l'espace.
- **Échap (ESC)** : Fermer la simulation.