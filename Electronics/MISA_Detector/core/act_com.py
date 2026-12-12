import socket
import struct
import time
from core import act_settings as acs


def resolve_activator_ip():
    try:
        return socket.gethostbyname(acs.ACTIVATOR_HOSTNAME)
    except socket.gaierror:
        return None

def pack_command(pan, tilt, mode):
    return struct.pack(acs.COMMAND_FORMAT, int(round(pan)), int(round(tilt)), int(mode))


class ActivatorSender:
    def __init__(self):
        self._sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._activator_ip = None
        self._last_resolve_time = 0.0
        self._last_send_time = 0.0

    def is_connected(self):
        return self._activator_ip is not None

    def send_command(self, pan, tilt, mode):
        if not self._send_allowed() or not self._ensure_resolved():
            return False
        self._sock.sendto(pack_command(pan, tilt, mode), (self._activator_ip, acs.ACTIVATOR_UDP_PORT))
        self._last_send_time = time.monotonic()
        return True

    def _send_allowed(self):
        return time.monotonic() - self._last_send_time >= acs.MIN_SEND_INTERVAL_S

    def _ensure_resolved(self):
        if self._activator_ip is not None:
            return True
        now = time.monotonic()
        if now - self._last_resolve_time < acs.RESOLVE_RETRY_S:
            return False
        self._last_resolve_time = now
        self._activator_ip = resolve_activator_ip()
        if self._activator_ip is not None:
            print(f"[ACT] {acs.ACTIVATOR_HOSTNAME} -> {self._activator_ip}")
        return self._activator_ip is not None