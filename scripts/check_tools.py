"""Vérifie que les outils de la semaine 1 sont installés."""
import shutil, subprocess
for name, cmd in [("Git", "git"), ("Python", "python"), ("Docker", "docker"), ("PlatformIO", "pio")]:
    path = shutil.which(cmd) or (cmd == "python" and shutil.which("python3"))
    if not path:
        print(f"MANQUANT  {name}  (PlatformIO : lancer depuis le terminal PlatformIO de VS Code)")
        continue
    out = subprocess.run([path, "--version"], capture_output=True, text=True)
    print(f"OK        {name} : {(out.stdout or out.stderr).strip()}")
