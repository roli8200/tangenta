#!/usr/bin/env python3
"""Einen Befehl erst starten, wenn einer von N gemeinsamen Plätzen frei ist.

package-all.sh baut mehrere Ziele gleichzeitig in eigenen Containern. Damit sie zusammen nicht mehr
Compiler laufen lassen, als der Rechner Kerne (und Arbeitsspeicher) hat, teilen sie sich einen Ordner
mit Sperrdateien (/cache/slots). Jeder Aufruf hält eine Sperre (flock) bis zum Ende des Befehls; der
Kernel gibt sie auch bei einem Absturz frei. Dasselbe begrenzt mit einem eigenen Ordner, wie viele
Ziele gleichzeitig ihre Tests laufen lassen (/cache/slots-test).

    compile-slot.py <befehl ...>      z. B. als CMAKE_<LANG>_COMPILER_LAUNCHER, vor ccache
    TANGENTA_SLOTS_DIR, TANGENTA_SLOTS    Ordner und Anzahl der Plätze (0 oder leer: sofort starten)
"""
import fcntl
import os
import random
import sys
import time

directory = os.environ.get('TANGENTA_SLOTS_DIR', '/cache/slots')
count = int(os.environ.get('TANGENTA_SLOTS', '0') or 0)
if count > 0:
    os.makedirs(directory, exist_ok=True)
    while True:
        for i in random.sample(range(count), count):
            fd = os.open(os.path.join(directory, str(i)), os.O_CREAT | os.O_RDWR, 0o666)
            try:
                fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
            except OSError:
                os.close(fd)
                continue
            # Die Sperre bleibt offen und geht an den Befehl über (exec)
            os.set_inheritable(fd, True)
            os.execvp(sys.argv[1], sys.argv[1:])
        time.sleep(0.2)
os.execvp(sys.argv[1], sys.argv[1:])
