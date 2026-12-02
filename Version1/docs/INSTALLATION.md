# Installation — W-Tech Wireless Security Scanner V1

## 1. Présentation

Ce guide explique comment préparer l'environnement de développement, compiler le projet et installer le programme sur une carte ESP32-WROOM-32.

Le développement est réalisé sous Ubuntu Linux avec ESP-IDF.

## 2. Matériel et logiciels nécessaires

### Matériel

- Carte ESP32-WROOM-32.
- Câble USB compatible avec la carte.
- Ordinateur sous Ubuntu Linux.

### Logiciels

- Ubuntu Linux.
- Git.
- ESP-IDF.
- Python 3.
- Outils de compilation ESP32.
- Visual Studio Code (facultatif).

## 3. Installation des dépendances

Mettre à jour Ubuntu :

```bash
sudo apt update
sudo apt upgrade
```

Installer les outils nécessaires :

```bash
sudo apt install git wget flex bison gperf python3 python3-pip python3-venv cmake ninja-build ccache libffi-dev libssl-dev dfu-util libusb-1.0-0
```

## 4. Installation d'ESP-IDF

ESP-IDF est le framework officiel de développement des applications ESP32.

Cloner le dépôt officiel :

```bash
mkdir -p ~/esp
cd ~/esp
git clone --recursive https://github.com/espressif/esp-idf.git
```

Se placer dans le dossier ESP-IDF :

```bash
cd ~/esp/esp-idf
```

Installer les outils pour ESP32 :

```bash
./install.sh esp32
```

Activer l'environnement ESP-IDF :

```bash
. ./export.sh
```

Pour réactiver l'environnement dans un nouveau terminal :

```bash
. ~/esp/esp-idf/export.sh
```

## 5. Récupération du projet

Cloner le dépôt Git :

```bash
git clone https://github.com/lelackwarren-ui/Wireless-Security-Scanner.git
```

Se placer dans le dossier du projet :

```bash
cd Wireless-Security-Scanner/Version1
```

Si le dépôt utilise un autre nom ou une autre organisation de dossiers, adapter le chemin en conséquence.

## 6. Configuration du projet

Activer ESP-IDF :

```bash
. ~/esp/esp-idf/export.sh
```

Sélectionner la cible ESP32 :

```bash
idf.py set-target esp32
```

Ouvrir la configuration :

```bash
idf.py menuconfig
```

Vérifier les paramètres nécessaires, puis enregistrer et quitter.

## 7. Compilation

Lancer la compilation :

```bash
idf.py build
```

Si la compilation réussit, ESP-IDF génère le firmware dans le dossier `build/`.

## 8. Connexion de l'ESP32

Connecter la carte à l'ordinateur avec le câble USB.

Identifier le port série :

```bash
ls /dev/ttyUSB*
```

Si la carte utilise un autre type de convertisseur USB-série :

```bash
ls /dev/ttyACM*
```

Il est également possible d'observer les messages du noyau Linux après la connexion :

```bash
sudo dmesg | tail -30
```

Le port peut être différent selon la carte et le convertisseur USB utilisé.

## 9. Téléversement du programme

Remplacer `/dev/ttyUSB0` par le port réellement détecté :

```bash
idf.py -p /dev/ttyUSB0 flash
```

Pour compiler, téléverser et ouvrir le moniteur série :

```bash
idf.py -p /dev/ttyUSB0 flash monitor
```

## 10. Moniteur série

Le moniteur série permet d'observer les messages de l'ESP32 et de saisir les commandes.

Pour quitter le moniteur série ESP-IDF :

```text
Ctrl + ]
```

## 11. Problèmes fréquents

### Port série introuvable

Exécuter :

```bash
ls /dev/ttyUSB* /dev/ttyACM*
```

Vérifier le câble USB et la connexion de la carte.

### Permission refusée

Vérifier les groupes de l'utilisateur :

```bash
groups
```

Pour ajouter l'utilisateur au groupe `dialout` :

```bash
sudo usermod -aG dialout $USER
```

Il faut ensuite fermer la session et la rouvrir pour appliquer le changement.

### Erreur de compilation

Nettoyer les fichiers de compilation :

```bash
idf.py fullclean
```

Puis recommencer :

```bash
idf.py build
```

### Erreur pendant le téléversement

Vérifier :

- Le port série sélectionné.
- Le câble USB.
- L'alimentation de la carte.
- La connexion de la carte.
- Le mode de programmation de l'ESP32.

## 12. Démarrage

Après le téléversement :

1. Redémarrer la carte si nécessaire.
2. Ouvrir le moniteur série.
3. Attendre le démarrage du programme.
4. Afficher l'aide avec la commande `help`.
5. Utiliser les commandes disponibles.

## 13. Références

Documentation officielle ESP-IDF :

https://docs.espressif.com/projects/esp-idf/en/stable/esp32/

Dépôt officiel ESP-IDF :

https://github.com/espressif/esp-idf