from core import cam_receiver
from core import net_mdns

def main():
    zc, info = net_mdns.start_mdns()

    try:
        cam_sock = cam_receiver.create_udp_socket()

        while True:
            packet = cam_receiver.receive_packet(cam_sock)
            if packet is None:
                continue

            frame_id, chunk_index, chunk_count, chunk_data = cam_receiver.parse_header(packet)
            print(f"[CAM] Frame {frame_id}: chunk {chunk_index + 1}/{chunk_count}, {len(chunk_data)} bytes")
    finally:
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()