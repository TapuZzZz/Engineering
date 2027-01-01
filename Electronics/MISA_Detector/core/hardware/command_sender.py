import socket
import json

class CommandSender:
    _PORT = 47000

    def __init__(self, hardware_ip):
        self._address = (hardware_ip, self._PORT)
        self._socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    def send_angles(self, pan, tilt):
        command = {"pan": int(pan), "tilt": int(tilt)}
        packet = json.dumps(command).encode()
        self._socket.sendto(packet, self._address)