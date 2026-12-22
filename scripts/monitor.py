"""S'abonne aux topics, valide chaque message et signale les trous de séquence."""
import json, pathlib
import paho.mqtt.client as mqtt
from jsonschema import Draft202012Validator

root = pathlib.Path(__file__).resolve().parent.parent
env = dict(l.strip().split("=", 1) for l in (root / ".env").read_text(encoding="utf-8").splitlines()
           if "=" in l and not l.startswith("#"))
validator = Draft202012Validator(json.loads((root / "docs/schema.json").read_text(encoding="utf-8")))
last, seen = {}, set()

def on_connect(client, userdata, flags, reason_code, properties):
    print("Connexion au broker :", reason_code)
    client.subscribe("hotel/#")

def on_message(client, userdata, msg):
    text = msg.payload.decode(errors="replace")
    if msg.topic.endswith("/status"):
        print("[ETAT]", msg.topic.split("/")[-2], text)
        return
    try:
        data = json.loads(text)
        validator.validate(data)
        expected = "hotel/{building_id}/{floor_id}/{zone_id}/{device_id}/telemetry".format(**data)
        if msg.topic != expected:
            raise ValueError("le topic ne correspond pas au contenu")
    except Exception as error:
        print("[INVALIDE]", msg.topic, str(error).splitlines()[0])
        return
    dev, seq = data["device_id"], data["sequence"]
    if dev in last and seq > last[dev] + 1:
        print(f"[PERTE] {dev} : {seq - last[dev] - 1} message(s) manquant(s)")
    last[dev] = seq
    seen.add(dev)
    print(f"[OK] {dev} seq={seq} T={data['temperature']} H={data['humidity']} "
          f"presence={data['presence']} | zones vues : {len(seen)}/4")

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="collector")
client.username_pw_set("collector", env["COLLECTOR_PASSWORD"])
client.on_connect, client.on_message = on_connect, on_message
client.connect("127.0.0.1", 1883)
client.loop_forever()
