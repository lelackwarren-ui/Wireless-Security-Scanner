# Wireless Security Scanner — Version 1

## Présentation

**Wireless Security Scanner V1** est un projet de sécurité et d'analyse des communications sans fil développé autour de la carte ESP32-WROOM-32.

Le projet est programmé en langage C avec le framework ESP-IDF. Il permet d'observer les réseaux Wi-Fi et les appareils Bluetooth Low Energy (BLE) à proximité, ainsi que d'effectuer différentes opérations liées à l'analyse réseau.

L'objectif est de développer un outil embarqué permettant de découvrir, observer et analyser les appareils et les signaux sans fil dans un environnement de laboratoire ou un environnement autorisé.

Voici un site sur la realisation du projet : [`WScan`](https://lelackwarren-ui.github.io/WScan/`).

## Matériel utilisé

- ESP32-WROOM-32.
- Câble USB pour l'alimentation et la programmation.
- Ordinateur sous Ubuntu Linux.
- Connexion série pour communiquer avec la carte.

## Technologies utilisées

- Langage C.
- ESP-IDF.
- FreeRTOS.
- Wi-Fi ESP32.
- Bluetooth Low Energy (BLE).
- NVS pour le stockage non volatil.
- Git et GitHub.

## Fonctionnalités

### Wi-Fi
- Recherche des réseaux Wi-Fi à proximité.
- Récupération des informations des réseaux détectés.
- Observation de la puissance du signal.
- Utilisation des modules de surveillance et d'analyse réseau.

### Bluetooth Low Energy
- Activation et désactivation du Bluetooth.
- Recherche des appareils BLE à proximité.
- Détection des nouveaux appareils.
- Observation des variations de puissance du signal RSSI.
- Détection des appareils qui ne sont plus visibles.
- Sauvegarde des résultats de scan dans la mémoire NVS.

### Interface série
- Interface de commande accessible depuis le moniteur série.
- Affichage des informations et des résultats.
- Exécution des commandes disponibles.

## Installation

Consultez le fichier [INSTALLATION.md](INSTALLATION.md) pour installer les outils nécessaires, configurer ESP-IDF, compiler et téléverser le programme.

## Documentation

| Fichier | Description |
|---|---|
| [ARCHITECTURE.md](ARCHITECTURE.md) | Organisation et architecture du programme |
| [COMMANDS.md](COMMANDS.md) | Liste des commandes disponibles |
| [HARDWARE.md](HARDWARE.md) | Informations sur le matériel |
| [INSTALLATION.md](INSTALLATION.md) | Installation et configuration |

## Objectif pédagogique

Ce projet permet de mettre en pratique plusieurs domaines :

- Programmation embarquée en C.
- Communication Wi-Fi et Bluetooth.
- Analyse des signaux sans fil.
- Utilisation des interfaces matérielles.
- Organisation d'un projet avec ESP-IDF.
- Administration et diagnostic réseau.

## Sécurité et utilisation

Ce programme est destiné à l'apprentissage, à l'observation et aux tests dans des environnements autorisés.

Il ne doit pas être utilisé pour perturber les communications, déconnecter des appareils tiers ou accéder à des réseaux sans autorisation.

## Auteur

**Warren LELACK**

Projet : Wireless Security Scanner  
Version : 1.0  
Année : 2026