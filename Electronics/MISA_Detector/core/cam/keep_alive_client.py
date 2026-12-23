import socket
import time
import threading

class KeepAlive:
    _CAM_PORT = 45000
    _TIMEOUT_SECONDS = 1
    _INTERVAL_SECONDS = 1

    def __init__(self, cam_host):
        self._cam_host = cam_host

    def _send_keep_alive(self):
        address = (self._cam_host, self._CAM_PORT)

        with socket.create_connection(address, self._TIMEOUT_SECONDS) as cam_socket:
            cam_socket.sendall(b"Keep-Alive\n")
    
    def _run(self):
        while True:
            self._send_keep_alive()
            time.sleep(self._INTERVAL_SECONDS)
            try:
                self._send_keep_alive()
            except OSError:
                print("camera is not responding")
                
    def start(self):
        thread = threading.Thread(target=self._run, daemon=True)
        thread.start()