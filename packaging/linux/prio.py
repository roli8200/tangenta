#!/usr/bin/env python3
"""Einen Befehl in einer eigenen Sitzung mit eigener Priorität starten.

Linux verteilt die Rechenzeit zuerst gleichmässig auf Sitzungen («autogroup»), erst darin zählt
«nice». Jeder Container ist eine eigene Sitzung; ein «nice 19» für Compiler im einen Container nützt
den Tests im anderen darum nichts. package-all.sh startet deshalb das Übersetzen in einer eigenen
Sitzung mit niedriger Priorität und die Tests in einer eigenen Sitzung mit normaler Priorität;
alles andere im Bau-Container (Packen) und die Probeinstallation laufen mit Priorität 10.

    prio.py <nice> <befehl ...>     nice 0 bis 19; ohne «autogroup» (abgeschaltet) einfach starten
"""
import errno
import os
import sys
import time


def set_session_nice(nice):
    """Priorität der eigenen Sitzung setzen; der Kernel lässt das nur alle 100 ms zu (EAGAIN)."""
    for _ in range(50):
        try:
            with open('/proc/self/autogroup', 'w') as f:
                f.write(str(nice))
            return
        except OSError as e:
            if e.errno != errno.EAGAIN:
                return
            time.sleep(0.05)


nice = int(sys.argv[1])
try:
    os.setsid()
except OSError:
    # Schon Gruppen- oder Sitzungsführer (z. B. der erste Prozess im Container): als Kind weiter
    pid = os.fork()
    if pid:
        status = os.waitpid(pid, 0)[1]
        sys.exit(os.WEXITSTATUS(status) if os.WIFEXITED(status) else 128 + os.WTERMSIG(status))
    os.setsid()
if nice > 0:  # eine neue Sitzung beginnt mit 0
    set_session_nice(nice)
os.execvp(sys.argv[2], sys.argv[2:])
