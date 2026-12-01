import importlib
import socket

import cv2
from zeroconf import ServiceInfo, Zeroconf

# File names start with a digit, so a plain `import` doesn't work
frame_receiver = importlib.import_module("01_FrameReciver")

SERVER_MDNS_HOSTNAME = "misa-macbook-server"


def get_local_ip():
    # Doesn't send anything, just asks the OS which network card it would use
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.connect(("8.8.8.8", 80))
    ip = sock.getsockname()[0]
    sock.close()
    return ip


def start_mdns():
    """Makes misa-macbook-server.local point to this computer, so the camera can find it."""
    ip = get_local_ip()
    info = ServiceInfo(
        "_misa._udp.local.",
        f"{SERVER_MDNS_HOSTNAME}._misa._udp.local.",
        addresses=[socket.inet_aton(ip)],
        port=frame_receiver.SERVER_UDP_PORT,
        server=f"{SERVER_MDNS_HOSTNAME}.local.",
    )
    zeroconf = Zeroconf()
    zeroconf.register_service(info)
    print(f"mDNS: {SERVER_MDNS_HOSTNAME}.local -> {ip}")
    return zeroconf


def main():
    zeroconf = start_mdns()
    receiver = frame_receiver.FrameReceiver()
    print("Waiting for frames on port", frame_receiver.SERVER_UDP_PORT)

    while True:
        image = receiver.receive_frame()

        # Later: classify -> dashboard -> activator

        cv2.imshow("MISA Camera", image)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break

    cv2.destroyAllWindows()
    zeroconf.close()


if __name__ == "__main__":
    main()
