import socket
import struct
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