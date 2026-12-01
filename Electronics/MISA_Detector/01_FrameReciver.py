import socket
import struct

import cv2
import numpy as np

SERVER_UDP_PORT = 30001
CHUNK_HEADER_SIZE = 6


class FrameReceiver:
    def __init__(self, port=SERVER_UDP_PORT):
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.sock.bind(("0.0.0.0", port))
        self.frame_id = None
        self.chunks = {}

    def receive_frame(self):
        """Wait until a whole frame arrives and return it as an image."""
        while True:
            packet, _ = self.sock.recvfrom(65535)
            if len(packet) <= CHUNK_HEADER_SIZE:
                continue

            frame_id, chunk_index, chunk_count = struct.unpack(">HHH", packet[:CHUNK_HEADER_SIZE])

            # A new frame started -> throw away what's left of the old one
            if frame_id != self.frame_id:
                self.frame_id = frame_id
                self.chunks = {}

            self.chunks[chunk_index] = packet[CHUNK_HEADER_SIZE:]

            if len(self.chunks) == chunk_count:
                jpeg = b"".join(self.chunks[i] for i in range(chunk_count))
                image = cv2.imdecode(np.frombuffer(jpeg, np.uint8), cv2.IMREAD_COLOR)
                if image is not None:
                    return image
