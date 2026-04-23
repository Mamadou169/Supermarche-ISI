# Système de Gestion de Caisse - ISI Suptech

Projet final de Licence 2 Informatique consistant en un simulateur de gestion de caisses de supermarché.

## Structure du Projet
- `/src` : Code source C++ (Classes Client, Caisse, Supermarche, et Main).
- `/lib` : Bibliothèques externes (httplib.h).
- `/web` : Interface utilisateur (HTML, CSS, JavaScript).

## Installation et Lancement

### 1. Compilation du serveur
Utiliser la commande suivante dans le terminal (Windows 10+) :
```cmd
g++ src/main.cpp -o supermarche.exe -O3 -D_WIN32_WINNT=0x0A00 -lws2_32 -lwsock32