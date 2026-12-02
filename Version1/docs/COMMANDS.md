# Commandes — W-Tech Wireless Security Scanner V1

## 1. Présentation

W-Tech Wireless Security Scanner utilise une interface série permettant de communiquer directement avec l'ESP32.

L'utilisateur saisit une commande dans le moniteur série. Le programme analyse cette commande et exécute l'action correspondante.

### Invite de commande

```text
W-TECH@ESP32:~$
```

## 2. Commandes système (SYSTEM)

Les commandes système permettent de consulter l'état général du programme, de gérer les appareils détectés et de contrôler certaines tâches applicatives.

| Commande | Description |
|---|---|
| `help` | Afficher la liste des commandes disponibles |
| `clear` | Nettoyer le terminal |
| `status` | Afficher l'état général du système |
| `devices` | Afficher les appareils détectés |
| `connections` | Afficher les connexions gérées |
| `ps` | Afficher les tâches applicatives gérées |
| `kill <nom>` | Arrêter une tâche enregistrée à partir de son nom |

### Exemples

Afficher l'aide :

```text
W-TECH@ESP32:~$ help
```

Consulter l'état du système :

```text
W-TECH@ESP32:~$ status
```

Afficher les appareils détectés :

```text
W-TECH@ESP32:~$ devices
```

Afficher les connexions :

```text
W-TECH@ESP32:~$ connections
```

Afficher les tâches applicatives :

```text
W-TECH@ESP32:~$ ps
```

Arrêter une tâche :

```text
W-TECH@ESP32:~$ kill <nom>
```

Remplacer `<nom>` par le nom d'une tâche enregistrée dans le système.

## 3. Commandes Wi-Fi (WIFI)

Les commandes Wi-Fi permettent de rechercher les réseaux sans fil, d'analyser les signaux, de gérer la connexion Wi-Fi de l'ESP32 et de configurer un point d'accès.

### `wifi scan`

Recherche les réseaux Wi-Fi disponibles à proximité.

```text
W-TECH@ESP32:~$ wifi scan
```

Cette commande permet notamment de découvrir les réseaux accessibles et de récupérer leurs informations de diffusion.

### `wifi signal`

Analyse la puissance des signaux Wi-Fi détectés.

```text
W-TECH@ESP32:~$ wifi signal
```

Les informations peuvent notamment inclure les valeurs RSSI des réseaux détectés.

### `wifi interference`

Analyse les canaux Wi-Fi utilisés par les réseaux environnants.

```text
W-TECH@ESP32:~$ wifi interference
```

Cette commande permet d'observer la répartition des réseaux sur les différents canaux et d'identifier les zones où plusieurs réseaux utilisent les mêmes fréquences.

Il s'agit d'une analyse passive des canaux.

### `wifi connect <ssid> <password>`

Connecte l'ESP32 à un réseau Wi-Fi.

```text
W-TECH@ESP32:~$ wifi connect MonReseau MonMotDePasse
```

Paramètres :

- `<ssid>` : nom du réseau Wi-Fi.
- `<password>` : mot de passe du réseau.

### `wifi disconnect`

Déconnecte l'ESP32 du réseau Wi-Fi auquel il est actuellement connecté.

```text
W-TECH@ESP32:~$ wifi disconnect
```

### `wifi status`

Affiche l'état de la connexion Wi-Fi.

```text
W-TECH@ESP32:~$ wifi status
```

Cette commande permet de vérifier si l'ESP32 est connecté à un réseau.

### `wifi ap start <ssid> <password>`

Démarre un point d'accès Wi-Fi à partir de l'ESP32.

```text
W-TECH@ESP32:~$ wifi ap start W-Tech-Hotspot MotDePasse123
```

Paramètres :

- `<ssid>` : nom du point d'accès.
- `<password>` : mot de passe du point d'accès.

Les autres appareils peuvent rechercher ce réseau et s'y connecter avec les identifiants configurés.

### `wifi ap stop`

Arrête le point d'accès Wi-Fi de l'ESP32.

```text
W-TECH@ESP32:~$ wifi ap stop
```

### `wifi clients`

Affiche la liste des appareils connectés au point d'accès de l'ESP32.

```text
W-TECH@ESP32:~$ wifi clients
```

Cette commande permet de consulter les clients associés au point d'accès.

### `wifi share start|stop`

Active ou désactive le partage de connexion avec NAT.

Activer le partage :

```text
W-TECH@ESP32:~$ wifi share start
```

Désactiver le partage :

```text
W-TECH@ESP32:~$ wifi share stop
```

NAT signifie Network Address Translation.

Cette fonctionnalité permet de traduire les adresses IP entre différents réseaux afin de permettre le partage d'une connexion, lorsque le routage et les interfaces nécessaires sont correctement configurés.

## 4. Commandes réseau (NETWORK)

Les commandes réseau permettent de consulter les informations IP et de tester la connectivité.

### `ip addr`

Affiche les informations des interfaces IP de l'ESP32.

```text
W-TECH@ESP32:~$ ip addr
```

Les informations peuvent notamment comprendre :

- Les adresses IPv4.
- Les interfaces réseau.
- Les informations de configuration IP disponibles.

### `ping <host> [count]`

Teste la connectivité réseau vers une adresse IP ou un nom d'hôte.

```text
W-TECH@ESP32:~$ ping 8.8.8.8
```

Il est également possible de préciser le nombre de requêtes :

```text
W-TECH@ESP32:~$ ping 8.8.8.8 5
```

Paramètres :

- `<host>` : adresse IP ou nom d'hôte à tester.
- `[count]` : nombre de requêtes, de 1 à 20.

Exemples :

```text
W-TECH@ESP32:~$ ping 192.168.1.1 5

W-TECH@ESP32:~$ ping google.com 3
```

Le résultat permet d'observer si la destination répond aux requêtes ICMP.

## 5. Commandes Bluetooth Low Energy (BLUETOOTH)

Le projet utilise quatre commandes principales pour gérer le Bluetooth Low Energy.

### `ble start`

Active le Bluetooth Low Energy.

```text
W-TECH@ESP32:~$ ble start
```

Fonctionnalités :

- Initialise ou active le Bluetooth.
- Prépare le système pour les recherches BLE.

### `ble scan`

Lance une recherche des appareils Bluetooth Low Energy à proximité.

```text
W-TECH@ESP32:~$ ble scan
```

Les informations pouvant être affichées comprennent :

- Nom de l'appareil, lorsqu'il est disponible.
- Adresse Bluetooth.
- Puissance du signal RSSI.
- Détection d'un nouvel appareil.
- Variation importante du RSSI.

Exemples de messages :

```text
[NEW] Device detected: 3D:F6:0C:D5:4B:6A

[RSSI CHANGE] Device: 3D:F6:0C:D5:4B:6A

[LOST] Device no longer detected
```

Les messages exacts dépendent des informations reçues pendant le scan.

### `ble save`

Sauvegarde les résultats du scan Bluetooth dans la mémoire non volatile NVS.

```text
W-TECH@ESP32:~$ ble save
```

NVS signifie Non-Volatile Storage.

Les données sauvegardées peuvent être conservées après le redémarrage de la carte.

### `ble stop`

Arrête le fonctionnement du Bluetooth.

```text
W-TECH@ESP32:~$ ble stop
```

Cette commande permet de désactiver le Bluetooth lorsque son utilisation n'est plus nécessaire.

## 6. Ordre d'utilisation du Bluetooth

Exemple d'utilisation :

```text
W-TECH@ESP32:~$ ble start

W-TECH@ESP32:~$ ble scan

W-TECH@ESP32:~$ ble save

W-TECH@ESP32:~$ ble stop
```

## 7. Comprendre le RSSI

RSSI signifie Received Signal Strength Indicator.

Cette valeur représente la puissance du signal reçu. Elle est généralement exprimée en dBm.

Exemples indicatifs :

| RSSI | Interprétation |
|---|---|
| -30 dBm | Signal très puissant |
| -50 dBm | Signal puissant |
| -65 dBm | Signal moyen à bon |
| -75 dBm | Signal faible |
| -90 dBm | Signal très faible |

Plus la valeur est proche de zéro, plus le signal reçu est puissant.

Le RSSI ne permet pas de déterminer avec précision la distance entre deux appareils. Les obstacles, les antennes et l'environnement peuvent modifier cette mesure.

## 8. Tableau récapitulatif

### SYSTEM

| Commande | Fonction |
|---|---|
| `help` | Afficher les commandes |
| `clear` | Nettoyer le terminal |
| `status` | État du système |
| `devices` | Appareils détectés |
| `connections` | Connexions gérées |
| `ps` | Tâches applicatives |
| `kill <nom>` | Arrêter une tâche |

### WIFI

| Commande | Fonction |
|---|---|
| `wifi scan` | Scanner les réseaux |
| `wifi signal` | Analyser les signaux |
| `wifi interference` | Analyser les canaux |
| `wifi connect <ssid> <password>` | Se connecter à un réseau |
| `wifi disconnect` | Déconnecter l'ESP32 |
| `wifi status` | État de la connexion |
| `wifi ap start <ssid> <password>` | Démarrer un point d'accès |
| `wifi ap stop` | Arrêter le point d'accès |
| `wifi clients` | Lister les clients du point d'accès |
| `wifi share start` | Activer le NAT |
| `wifi share stop` | Désactiver le NAT |

### NETWORK

| Commande | Fonction |
|---|---|
| `ip addr` | Afficher les interfaces IP |
| `ping <host> [count]` | Tester la connectivité |

### BLUETOOTH

| Commande | Fonction |
|---|---|
| `ble start` | Activer le Bluetooth |
| `ble scan` | Scanner les appareils BLE |
| `ble save` | Sauvegarder les résultats dans NVS |
| `ble stop` | Désactiver le Bluetooth |

## 9. Utilisation responsable

W-Tech Wireless Security Scanner est destiné à l'apprentissage, à l'observation et aux expérimentations dans des environnements autorisés.

Les fonctions de recherche permettent d'observer les réseaux et appareils accessibles.

Le projet ne doit pas être utilisé pour perturber les communications, déconnecter des appareils tiers ou accéder à des réseaux sans autorisation.