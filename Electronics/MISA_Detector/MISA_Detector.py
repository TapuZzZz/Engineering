from core.dashboard.dashboard_server import DashboardServer
from core.mdns_helper import MdnsHelper
from core.cam.frame_builder import FrameBuilder
from core.cam.frame_receiver import FrameReceiver
from core.cam.keep_alive_client import KeepAlive
from core.hardware.updates_server import UpdatesServer
from core.model.model_api import AirplaneDetector
from pathlib import Path
import time
import cv2

def main():
    updates_server = UpdatesServer()
    updates_server.start()

    dashboard_server = DashboardServer(updates_server)
    dashboard_server.start()

    mdns = MdnsHelper()
    mdns.publish()

    receiver = FrameReceiver()
    builder = FrameBuilder()
    
    camera_ip = None
    while camera_ip is None:
        camera_ip = mdns.find_ip("misa-cam.local.")
    
    hardware_ip = None
    while hardware_ip is None:
        hardware_ip = mdns.find_ip("misa-hardware.local.")
    
    # detector = AirplaneDetector()
    
    keep_alive = KeepAlive(camera_ip)
    keep_alive.start()

    IMAGES_FOLDER = Path(__file__).parent / "data"
    IMAGES_FOLDER.mkdir(exist_ok=True)

    while True:
        packet = receiver.receive_packet()
        if packet is None:
            if cv2.waitKey(1) == ord("q"):
                break
            continue

        img = builder.add_packet(packet)

        if img is not None:
            cv2.imshow("MISA CAM", img)
            key = cv2.waitKey(1)

            if key == ord("q"):
                break

            elif key == ord("s"):
                file_path = IMAGES_FOLDER / f"misa_{int(time.time())}.jpg"
                cv2.imwrite(str(file_path), img)

    receiver.close()
    mdns.close()
    cv2.destroyAllWindows()


if __name__ == "__main__":
    main()