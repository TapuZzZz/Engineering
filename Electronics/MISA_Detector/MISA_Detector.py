import socket
import struct
import time
import numpy as np
import cv2
from zeroconf import Zeroconf, ServiceInfo

SERVER_UDP_PORT = 30001
CHUNK_HEADER_SIZE = 6
RECEIVE_BUFFER_SIZE = 4 * 1024 * 1024
WINDOW_NAME = "MISA CAM"

MDNS_HOSTNAME = "misa-macbook-server.local."
MDNS_SERVICE_TYPE = "_misa._udp.local."
MDNS_SERVICE_NAME = "MISA Server._misa._udp.local."


def get_local_ip():
    probe = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    probe.connect(("8.8.8.8", 80))
    local_ip = probe.getsockname()[0]
    probe.close()
    return local_ip


def start_mdns(local_ip):
    zeroconf = Zeroconf()
    service_info = ServiceInfo(
        MDNS_SERVICE_TYPE,
        MDNS_SERVICE_NAME,
        addresses=[socket.inet_aton(local_ip)],
        port=SERVER_UDP_PORT,
        server=MDNS_HOSTNAME,
    )
    zeroconf.register_service(service_info)
    print(f"mDNS: {MDNS_HOSTNAME} -> {local_ip}")
    return zeroconf, service_info


def stop_mdns(zeroconf, service_info):
    zeroconf.unregister_service(service_info)
    zeroconf.close()
    print("mDNS: stopped")


def open_udp_socket():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, RECEIVE_BUFFER_SIZE)
    sock.bind(("0.0.0.0", SERVER_UDP_PORT))
    print(f"Listening on UDP port {SERVER_UDP_PORT}")
    return sock


def receive_frames(sock):
    current_frame_id = None
    chunks = {}

    frame_count = 0
    dropped_count = 0
    fps = 0.0
    fps_start_time = time.time()

    while True:
        packet, address = sock.recvfrom(2048)

        if len(packet) < CHUNK_HEADER_SIZE:
            continue

        frame_id, chunk_index, chunk_count = struct.unpack(">HHH", packet[:CHUNK_HEADER_SIZE])

        if frame_id != current_frame_id:
            if chunks:
                dropped_count += 1
            current_frame_id = frame_id
            chunks = {}

        chunks[chunk_index] = packet[CHUNK_HEADER_SIZE:]

        if len(chunks) == chunk_count:
            jpeg_bytes = b"".join(chunks[i] for i in range(chunk_count))
            chunks = {}
            image = cv2.imdecode(np.frombuffer(jpeg_bytes, np.uint8), cv2.IMREAD_COLOR)

            if image is not None:
                image = cv2.rotate(image, cv2.ROTATE_90_CLOCKWISE)

                frame_count += 1
                elapsed = time.time() - fps_start_time
                if elapsed >= 1.0:
                    fps = frame_count / elapsed
                    print(f"FPS: {fps:.1f} | dropped: {dropped_count}")
                    frame_count = 0
                    dropped_count = 0
                    fps_start_time = time.time()

                cv2.putText(image, f"FPS: {fps:.1f}", (10, 30), cv2.FONT_HERSHEY_SIMPLEX, 1, (0, 255, 0), 2)
                cv2.imshow(WINDOW_NAME, image)

            if cv2.waitKey(1) == ord("q"):
                break


def main():
    local_ip = get_local_ip()
    zeroconf, service_info = start_mdns(local_ip)
    sock = open_udp_socket()

    try:
        receive_frames(sock)
    except KeyboardInterrupt:
        pass
    finally:
        sock.close()
        cv2.destroyAllWindows()
        stop_mdns(zeroconf, service_info)


main()