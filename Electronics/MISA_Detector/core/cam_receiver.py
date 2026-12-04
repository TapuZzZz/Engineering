import socket
import struct
import cv2
import numpy as np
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