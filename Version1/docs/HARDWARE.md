# Matériel — W-Tech Wireless Security Scanner V1

## 1. Carte principale

### ESP32-WROOM-32

Le projet utilise une carte de développement basée sur le module ESP32-WROOM-32.

Ce microcontrôleur intègre plusieurs fonctionnalités de communication sans fil et permet de développer des applications embarquées.

## 2. Caractéristiques principales

| Caractéristique | Description |
|---|---|
| Microcontrôleur | ESP32 |
| Module | ESP32-WROOM-32 |
| Architecture | Xtensa LX6 double cœur |
| Fréquence maximale | Jusqu'à 240 MHz |
| Wi-Fi | 2,4 GHz, IEEE 802.11 b/g/n |
| Bluetooth | Bluetooth BR/EDR et BLE |
| Tension logique GPIO | 3,3 V |
| Programmation | USB avec convertisseur série selon la carte |
| Langage utilisé | C |
| Framework | ESP-IDF |

Les caractéristiques exactes peuvent varier selon la révision du module et de la carte de développement.

## 3. Composants nécessaires

| Composant | Utilisation |
|---|---|
| ESP32-WROOM-32 | Unité principale de traitement |
| Câble USB | Alimentation et programmation |
| Ordinateur Ubuntu | Développement et compilation |
| Moniteur série | Communication avec l'ESP32 |

## 4. Connectivité sans fil

### Wi-Fi

L'ESP32 dispose d'une interface Wi-Fi 2,4 GHz.

Dans ce projet, elle permet notamment de rechercher et d'observer les réseaux sans fil à proximité.

### Bluetooth

Le module ESP32-WROOM-32 prend en charge le Bluetooth Low Energy ainsi que le Bluetooth classique.

Le projet utilise principalement le BLE pour rechercher les appareils compatibles à proximité.

## 5. Alimentation

La carte est alimentée par USB pendant le développement.

Les broches GPIO de l'ESP32 fonctionnent en logique 3,3 V.

**Attention :** ne jamais appliquer directement une tension de 5 V sur une entrée GPIO.

## 6. LED intégrée

Certaines cartes ESP32 possèdent une LED intégrée.

Son type et sa broche dépendent de la conception de la carte.

Une LED d'alimentation rouge est généralement directement reliée à l'alimentation et ne peut pas être contrôlée par le programme.

Pour afficher plusieurs états avec différentes couleurs, il est possible d'ajouter une LED RGB compatible ou plusieurs LED externes avec leurs résistances adaptées.

## 7. Évolutions matérielles possibles

Les améliorations futures peuvent inclure :

- Écran OLED.
- LED RGB pour afficher les états du scanner.
- Boutons physiques.
- Boîtier imprimé en 3D.
- Batterie adaptée à la carte.
- Extension de stockage selon les besoins.

Ces composants ne sont pas considérés comme présents dans la version actuelle tant qu'ils ne sont pas installés.