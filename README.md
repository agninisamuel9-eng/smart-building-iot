<<<<<<< HEAD
# Smart Building IoT - Hôtel intelligent

Plateforme de surveillance et d'analyse d'un réseau IoT dans un hôtel (simulation).

## Périmètre (semaine 1, à valider par les deux membres)

| Étage | zone_id | Zone | device_id |
|---|---|---|---|
| F1 (1er étage) | reception | Réception / hall | esp32-f1-reception |
| F1 (1er étage) | chambre-101 | Chambre 101 | esp32-f1-ch101 |
| F2 (2e étage) | chambre-201 | Chambre 201 | esp32-f2-ch201 |
| F2 (2e étage) | couloir-2 | Couloir | esp32-f2-couloir |

- Matériel simulé : ESP32, DHT22 (température, humidité), PIR (présence).
- Chaîne cible : Wokwi -> Mosquitto -> collecteur Python -> PostgreSQL -> détection d'anomalies -> Grafana, en local puis sur une VM Cloud.
- Hors périmètre : Kafka, Kubernetes, LoRaWAN.
- Limite : Wokwi simule les capteurs, ce n'est ni une installation réelle ni un système de sécurité certifié.

## Arborescence
- `docs/` contrat JSON, topics, schéma JSON
- `firmware/` code ESP32 (PlatformIO) et simulations Wokwi
- `broker/` configuration Mosquitto
- `scripts/` préparation et vérification
- `collector/`, `database/`, `analytics/`, `grafana/` : semaines 3 et 4

## Démarrage rapide
    cp .env.example .env              # puis modifier les mots de passe
    pip install -r requirements.txt
    python scripts/setup.py
    docker compose up -d
    cd firmware && pio run
    python scripts/monitor.py         # depuis la racine
=======
# smart-building-iot
plateforme Cloud intelligente de surveillance et d'analyse prédictive d'un réseau IoT de bâtiment intelligent ( cas d'un hôtel de deux étage )
>>>>>>> 5117b9c2d6be8dbdeda578303db9b357e38226be
