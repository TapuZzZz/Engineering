import socket
import struct
import threading
import cv2
import numpy as np
import time
from core import cam_settings as cs

def create_udp_socket():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind((cs.LISTEN_IP, cs.SERVER_UDP_PORT))
    sock.settimeout(cs.SOCKET_TIMEOUT_S)
    print(f"[CAM] Listening on port {cs.SERVER_UDP_PORT}")
    return sock

def receive_packet(sock):
    try:
        packet, _ = sock.recvfrom(cs.PACKET_MAX_SIZE)
    except TimeoutError:
        return None
    
    return packet

def parse_header(packet):
    frame_id, chunk_index, chunk_count = struct.unpack(">HHH", packet[:cs.CHUNK_HEADER_SIZE])
    chunk_data = packet[cs.CHUNK_HEADER_SIZE:]
    return frame_id, chunk_index, chunk_count, chunk_data

def is_frame_complete(chunks, chunk_count):
    return len(chunks) == chunk_count

def assemble_jpeg(chunks, chunk_count):
    return b"".join(chunks[i] for i in range(chunk_count))

def decode_jpeg(jpeg_bytes):
    return cv2.imdecode(np.frombuffer(jpeg_bytes, np.uint8), cv2.IMREAD_COLOR)

def rotate_image(image):
    return cv2.rotate(image, cv2.ROTATE_90_CLOCKWISE)


class CamReceiver:
    def __init__(self):
        self.sock = create_udp_socket()
        self.current_frame_id = None
        self.chunks = {}
        self.latest_image = None
        self.lock = threading.Lock()
        self.thread = threading.Thread(target=self.receive_loop, daemon=True)
        self.last_frame_time = 0.0
        self.fps = 0.0
        self.fps_frame_count = 0
        self.fps_window_start = time.monotonic()

    def start(self):
        self.thread.start()

    def receive_loop(self):
        while True:
            packet = receive_packet(self.sock)
            if packet is None:
                continue
            self.handle_packet(packet)

    def handle_packet(self, packet):
        frame_id, chunk_index, chunk_count, chunk_data = parse_header(packet)

        if frame_id != self.current_frame_id:
            self.current_frame_id = frame_id
            self.chunks = {}

        self.chunks[chunk_index] = chunk_data

        if not is_frame_complete(self.chunks, chunk_count):
            return

        jpeg_bytes = assemble_jpeg(self.chunks, chunk_count)
        self.chunks = {}
        self.publish_frame(jpeg_bytes)

    def publish_frame(self, jpeg_bytes):
        image = decode_jpeg(jpeg_bytes)
        if image is None:
            return

        image = rotate_image(image)
        with self.lock:
            self.latest_image = image
            self.last_frame_time = time.monotonic()
        self.update_fps()

    def get_latest_image(self):
        with self.lock:
            image = self.latest_image
            self.latest_image = None
        return image

    def update_fps(self):
        self.fps_frame_count += 1
        elapsed = time.monotonic() - self.fps_window_start
        if elapsed < cs.FPS_WINDOW_S:
            return

        with self.lock:
            self.fps = self.fps_frame_count / elapsed
        self.fps_frame_count = 0
        self.fps_window_start = time.monotonic()

    def get_fps(self):
        with self.lock:
            return self.fps

    def is_connected(self):
        with self.lock:
            time_since_last_frame = time.monotonic() - self.last_frame_time
        return time_since_last_frame < cs.CAM_DISCONNECT_TIMEOUT_S