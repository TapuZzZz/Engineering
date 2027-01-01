import socket
import json
import threading

class UpdatesServer:
    _PORT = 46500
    _TIMEOUT_SECONDS = 3
    

    def __init__(self):
        self._socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self._socket.bind(("0.0.0.0", self._PORT))
        self._socket.listen(1)
        self._last_update = None

    def _wait_for_activator(self):
        activator_socket, address = self._socket.accept()
        activator_socket.settimeout(self._TIMEOUT_SECONDS)
        print("activator connected from: ", address[0])
        return activator_socket

    def _read_updates(self, activator_socket):
        with activator_socket, activator_socket.makefile("r") as stream:
            for line in stream:
                update = json.loads(line)
                self._last_update = update
                
    def _run(self):
        while True:
            activator_socket = self._wait_for_activator()
            try:
                self._read_updates(activator_socket)
            except (OSError, ValueError) as error:
                print("activator error: ", error)

            self._last_update = None
            print("activator disconnected")

    def start(self):
        thread = threading.Thread(target=self._run, daemon=True)
        thread.start()

    def get_last_update(self):
        return self._last_update