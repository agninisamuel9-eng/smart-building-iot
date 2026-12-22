"""Crée les comptes MQTT et firmware/include/secrets.h à partir de .env."""
import pathlib, subprocess, sys

root = pathlib.Path(__file__).resolve().parent.parent
env_file = root / ".env"
if not env_file.exists():
    sys.exit("Fichier .env absent : copiez .env.example en .env")
env = dict(l.strip().split("=", 1) for l in env_file.read_text(encoding="utf-8").splitlines()
           if "=" in l and not l.startswith("#"))
device_pw, collector_pw = env["DEVICE_PASSWORD"], env["COLLECTOR_PASSWORD"]
if not (device_pw.isalnum() and collector_pw.isalnum()):
    sys.exit("Mots de passe : lettres et chiffres uniquement")

(root / "firmware/include/secrets.h").write_text(f'#define MQTT_PASSWORD "{device_pw}"\n', encoding="utf-8")

users = {f"esp32-{d}": device_pw for d in ("f1-reception", "f1-ch101", "f2-ch201", "f2-couloir")}
users["collector"] = collector_pw
cmds = ["rm -f /c/passwordfile", "touch /c/passwordfile"]
cmds += [f"mosquitto_passwd -b /c/passwordfile {u} {p}" for u, p in users.items()]
cmds += ["chown 1883:1883 /c/passwordfile", "chmod 600 /c/passwordfile"]
subprocess.run(["docker", "run", "--rm", "-v", f"{root / 'broker/config'}:/c",
                "eclipse-mosquitto:2.0", "sh", "-c", " && ".join(cmds)], check=True)
print("Comptes MQTT et secrets.h créés.")
