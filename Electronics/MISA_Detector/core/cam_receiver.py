import socket
import struct
import threading
import time
import cv2
import numpy as np
from core import cam_settings as cs


def parse_header(packet):
    frame_id, chunk_index, chunk_count = struct.unpack(">HHH", packet[:cs.CHUNK_HEADER_SIZE])
    return frame_id, chunk_index, chunk_count, packet[cs.CHUNK_HEADER_SIZE:]

def decode_frame(jpeg_bytes):
    image = cv2.imdecode(np.frombuffer(jpeg_bytes, np.uint8), cv2.IMREAD_COLOR)
    if image is None:
        return None
    return cv2.rotate(image, cv2.ROTATE_90_CLOCKWISE)

class CamReceiver:
    def __init__(self):
        self._sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._sock.bind((cs.LISTEN_IP, cs.SERVER_UDP_PORT))
        self._sock.settimeout(cs.SOCKET_TIMEOUT_S)
        print(f"[CAM] Listening on port {cs.SERVER_UDP_PORT}")

        self._current_frame_id = None
        self._chunks = {}

        self._lock = threading.Lock()
        self._latest_image = None
        self._last_frame_time = 0.0
        self._fps = 0.0

        self._fps_frame_count = 0
        self._fps_window_start = time.monotonic()

        self._thread = threading.Thread(target=self._receive_loop, daemon=True)

    def start(self):
        self._thread.start()

    def get_latest_image(self):
        with self._lock:
            image = self._latest_image
            self._latest_image = None
        return image

    def get_fps(self):
        with self._lock:
            return self._fps

    def is_connected(self):
        with self._lock:
            return time.monotonic() - self._last_frame_time < cs.CAM_DISCONNECT_TIMEOUT_S

    def _receive_loop(self):
        while True:
            try:
                packet, _ = self._sock.recvfrom(cs.PACKET_MAX_SIZE)
            except TimeoutError:
                continue
            self._handle_packet(packet)

    def _handle_packet(self, packet):
        frame_id, chunk_index, chunk_count, chunk_data = parse_header(packet)

        if frame_id != self._current_frame_id:
            self._current_frame_id = frame_id
            self._chunks = {}

        self._chunks[chunk_index] = chunk_data
        if len(self._chunks) < chunk_count:
            return

        jpeg_bytes = b"".join(self._chunks[i] for i in range(chunk_count))
        self._chunks = {}
        self._publish_frame(jpeg_bytes)

    def _publish_frame(self, jpeg_bytes):
        image = decode_frame(jpeg_bytes)
        if image is None:
            return

        now = time.monotonic()
        self._fps_frame_count += 1
        elapsed = now - self._fps_window_start

        with self._lock:
            self._latest_image = image
            self._last_frame_time = now
            if elapsed >= cs.FPS_WINDOW_S:
                self._fps = self._fps_frame_count / elapsed

        if elapsed >= cs.FPS_WINDOW_S:
            self._fps_frame_count = 0
            self._fps_window_start = now