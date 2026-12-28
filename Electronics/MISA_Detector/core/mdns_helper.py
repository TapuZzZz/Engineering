from zeroconf import AddressResolverIPv4, ServiceInfo, Zeroconf
import socket


class MdnsHelper:
    _SERVICE_TYPE = "_misa._udp.local."
    _SERVICE_NAME = "misa-server._misa._udp.local."
    _HOST_NAME = "misa-server.local."
    _NO_PORT = 0
    _SEARCH_TIMEOUT_MS = 3000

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
        print("misa-server published at: ", ip)

    def find_ip(self, host_name):
        resolver = AddressResolverIPv4(host_name)

        if not resolver.request(self._zeroconf, self._SEARCH_TIMEOUT_MS):
            return None

        return resolver.parsed_addresses()[0]

    def close(self):
        self._zeroconf.close()

    def _get_local_ip(self):
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as test_socket:
            test_socket.connect(("8.8.8.8", 443))
            return test_socket.getsockname()[0]