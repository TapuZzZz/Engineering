import socket
from zeroconf import ServiceInfo, Zeroconf


class MdnsPublisher:
    _SERVICE_TYPE = "_misa._udp.local."
    _SERVICE_NAME = "misa-server._misa._udp.local."
    _HOST_NAME = "misa-server.local."
    _NO_PORT = 0

    def __init__(self): 
        self._zeroconf = Zeroconf()

    def publish(self):
        ip = self._get_local_ip()

        service = ServiceInfo(
            self._SERVICE_TYPE,
            self._SERVICE_NAME,
            addresses=[socket.inet_aton(ip)],
            port=self._NO_PORT,
            server=self._HOST_NAME
        )

        self._zeroconf.register_service(service)
        print("misa-server published at", ip)

    def close(self):
        self._zeroconf.close()

    def _get_local_ip(self):
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as test_socket:
            test_socket.connect(("8.8.8.8", 80))
            return test_socket.getsockname()[0]