import socket


class FrameReceiver:
    _PORT = 46000
    _BUFFER_SIZE = 1024 * 1024
    _MAX_PACKET_SIZE = 1406

    def __init__(self):
        self._socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._socket.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, self._BUFFER_SIZE)
        self._socket.bind(("0.0.0.0", self._PORT))

    def receive_packet(self):
        packet, _ = self._socket.recvfrom(self._MAX_PACKET_SIZE)
        return packet
    
    def close(self):
        self._socket.close()