import socket


class KeepAlive:
    _CAM_PORT = 45000
    _TIMEOUT_SECONDS = 1
    _MAX_REPLY_SIZE = 1024

    def __init__(self, cam_ip):
        self._cam_ip = cam_ip
        self._socket = None

    def keep_alive_cam(self):
        try:
            self._connect_if_needed()
            self._send_message()
            self._receive_reply()
            return True
        except OSError:
            self.close()
            return False

    def close(self):
        if self._socket is not None:
            self._socket.close()
            self._socket = None

    def _connect_if_needed(self):
        if self._socket is None:
            address = (self._cam_ip, self._CAM_PORT)
            self._socket = socket.create_connection(address, self._TIMEOUT_SECONDS)

    def _send_message(self):
        self._socket.sendall(b"Keep-Alive\n")

    def _receive_reply(self):
        reply = self._socket.recv(self._MAX_REPLY_SIZE)
        if reply == b"":
            raise ConnectionError("camera disconnected")