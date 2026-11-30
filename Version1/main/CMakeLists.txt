idf_component_register(
    SRCS
        "main.c"

        # Interface série
        "interface/serial_interface.c"

        # Scanner et gestion Wi-Fi
        "wifi/wifi_scanner.c"
        "wifi/wifi_manager.c"
        "wifi/wifi_ap.c"

        # Partage Wi-Fi
        "sharing/wifi_sharing.c"

        # Outils reseau
        "network/network_info.c"
        "network/ping_manager.c"

        # Gestion des taches applicatives
        "system/task_manager.c"

        # Scanner Bluetooth
        "bluetooth/bluetooth_scanner.c"
	"bluetooth/bluetooth_monitor.c"
	"bluetooth/bluetooth_lab.c"
	"bluetooth/bluetooth_event_log.c"
        "bluetooth/bluetooth_disconnect.c"

        # Gestion des connexions
        "connection/connection_manager.c"

        # Estimation de distance
        "estimator/distance_estimator.c"

        # Moniteurs
        "monitor/device_monitor.c"
        "monitor/connection_monitor.c"
        "monitor/signal_monitor.c"

        # Logger
        "logger/logger.c"


    INCLUDE_DIRS
        "."
        "interface"
        "wifi"
        "sharing"
        "network"
        "system"
        "bluetooth"
        "connection"
        "estimator"
        "monitor"
        "logger"

    PRIV_REQUIRES
        esp_driver_uart
        esp_wifi
        esp_event
        esp_netif
        bt
        nvs_flash
        lwip
        vfs
)
