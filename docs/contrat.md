# Contrat JSON et topics MQTT (v1)

Aucune modification sans l'accord des deux membres.

## Topics
    hotel/{building_id}/{floor_id}/{zone_id}/{device_id}/telemetry   mesures, toutes les 5 s
    hotel/{building_id}/{floor_id}/{zone_id}/{device_id}/status      "online" / "offline" (retenu)

Abonnement à toutes les mesures : `hotel/+/+/+/+/telemetry`

## Message telemetry
```json
{"building_id":"hotel-abj","floor_id":"F1","zone_id":"chambre-101",
 "device_id":"esp32-f1-ch101","sequence":1,"temperature":26.4,
 "humidity":68.0,"presence":false,"timestamp":"2026-12-22T10:15:30Z"}
```

| Champ | Type | Règle |
|---|---|---|
| building_id | texte | "hotel-abj" |
| floor_id | texte | F1 ou F2 |
| zone_id | texte | voir README |
| device_id | texte | unique ; sert aussi d'identifiant MQTT |
| sequence | entier >= 1 | +1 à chaque mesure ; repart à 1 après redémarrage |
| temperature | nombre | degrés Celsius, -40 à 80 |
| humidity | nombre | %, 0 à 100 |
| presence | booléen | true si mouvement détecté |
| timestamp | texte | ISO 8601, UTC, heure de la mesure (NTP) |

Si le DHT22 ne répond pas ou si l'heure n'est pas synchronisée, rien n'est envoyé.
La publication MQTT utilise QoS 0 (limite de la bibliothèque PubSubClient).
