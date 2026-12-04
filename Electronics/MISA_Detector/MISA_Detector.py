import cv2
from core import cam_receiver
from core import net_mdns

def main():
    zc, info = net_mdns.start_mdns()
    try:
        cam_sock = cam_receiver.create_udp_socket()
        current_frame_id = None
        chunks = {}
        latest_image = None

        while True:
            packet = cam_receiver.receive_packet(cam_sock)
            if packet is None:
                continue

            frame_id, chunk_index, chunk_count, chunk_data = cam_receiver.parse_header(packet)

            if frame_id != current_frame_id:
                current_frame_id = frame_id
                chunks = {}

            chunks[chunk_index] = chunk_data

            if not cam_receiver.is_frame_complete(chunks, chunk_count):
                continue

            jpeg_bytes = cam_receiver.assemble_jpeg(chunks, chunk_count)
            chunks = {}
            image = cam_receiver.decode_jpeg(jpeg_bytes)
            if image is None:
                continue

            latest_image = cam_receiver.rotate_image(image)
            cv2.imshow("MISA CAM", latest_image)
            if cv2.waitKey(1) & 0xFF == ord("q"):
                break
    finally:
        cv2.destroyAllWindows()
        net_mdns.stop_mdns(zc, info)

if __name__ == "__main__":
    main()