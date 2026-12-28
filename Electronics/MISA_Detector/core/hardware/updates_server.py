import socket
import json
import threading

class UpdatesServer:
    _PORT = 46500

    def __init__(self):
        self._socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self._socket.bind(("0.0.0.0", self._PORT))
        self._socket.listen(1)

    def _wait_for_activator(self):
        activator_socket, address = self._socket.accept()
        print("activator connected from: ", address[0])
        return activator_socket

    def _read_updates(self, activator_socket):
        with activator_socket, activator_socket.makefile("r") as stream:
            for line in stream:
                update = json.loads(line)
                print("activator update: ", update)

    def _run(self):
        while True:
            activator_socket = self._wait_for_activator()
            self._read_updates(activator_socket)
            print("activator disconnected")

    def start(self):
        thread = threading.Thread(target=self._run, daemon=True)
        thread.start()