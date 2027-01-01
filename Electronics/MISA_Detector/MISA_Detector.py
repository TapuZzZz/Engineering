from core.dashboard.dashboard_server import DashboardServer
from core.mdns_helper import MdnsHelper
from core.cam.frame_builder import FrameBuilder
from core.cam.frame_receiver import FrameReceiver
from core.cam.keep_alive_client import KeepAlive
from core.hardware.updates_server import UpdatesServer
from core.cam.live_frame import LiveFrame
from core.model.model_api import AirplaneDetector

def main():
    live_frame = LiveFrame()

    updates_server = UpdatesServer()
    updates_server.start()

    dashboard_server = DashboardServer(updates_server, live_frame)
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

    try:
        while True:
            packet = receiver.receive_packet()
            if packet is None:
                continue

            img = builder.add_packet(packet)

            if img is not None:
                live_frame.update(img)

    except KeyboardInterrupt:
        print("MISA stopped")

    receiver.close()
    mdns.close()


if __name__ == "__main__":
    main()