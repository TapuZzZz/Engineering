from core.cam.frame_builder import FrameBuilder
from core.cam.frame_receiver import FrameReceiver
from core.server.mdns_publisher import MdnsPublisher
from core.cam.keep_alive_client import KeepAlive
from core.server.mdns_publisher import MdnsPublisher

def main():
    publisher = MdnsPublisher()
    publisher.publish()
    keep_alive = KeepAlive("misa-cam.local")
    receiver = FrameReceiver()
    keep_alive.start()
    while True:
        print(len(receiver.receive_packet()))

if __name__ == "__main__":
    main()