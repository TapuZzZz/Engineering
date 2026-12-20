import cv2
import numpy as np

from core.cam.frame_builder import FrameBuilder
from core.cam.frame_receiver import FrameReceiver
from core.model.modelApi import PersonDetector
from core.server.mdns_publisher import MdnsPublisher


def decode_frame(frame):
    return cv2.imdecode(np.frombuffer(frame, dtype=np.uint8), cv2.IMREAD_COLOR)


def rotate_frame(image):
    return cv2.rotate(image, cv2.ROTATE_90_CLOCKWISE)


def show_frame(image):
    cv2.imshow("MISA CAM", image)
    cv2.waitKey(1)


def handle_frame(frame, detector):
    image = decode_frame(frame)

    if image is None:
        return

    image = rotate_frame(image)
    result = detector.detect(image)

    show_frame(detector.draw(result))

def receive_frames(receiver, builder, detector):
    while True:
        packet = receiver.receive_packet()

        if packet is None:
            continue

        frame = builder.add_packet(packet)

        if frame is not None:
            handle_frame(frame, detector)


def main():
    receiver = FrameReceiver()
    builder = FrameBuilder()
    publisher = MdnsPublisher()
    detector = PersonDetector()

    try:
        publisher.publish()
        receive_frames(receiver, builder, detector)
    except KeyboardInterrupt:
        print("Stopped")
    finally:
        publisher.close()
        receiver.close()


if __name__ == "__main__":
    main()