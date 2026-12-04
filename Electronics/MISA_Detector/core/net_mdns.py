import socket
from zeroconf import Zeroconf, ServiceInfo
from core import net_settings as ns


def get_local_ip():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.connect((ns.ROUTE_CHECK_IP, ns.ROUTE_CHECK_PORT))
        return sock.getsockname()[0]

def create_service_info(local_ip):
    return ServiceInfo(
        ns.MDNS_SERVICE_TYPE,
        f"{ns.SERVER_MDNS_HOSTNAME}.{ns.MDNS_SERVICE_TYPE}",
        addresses=[socket.inet_aton(local_ip)],
        port=ns.MDNS_SERVICE_PORT,
        server=f"{ns.SERVER_MDNS_HOSTNAME}.local.",
    )

def start_mdns():
    local_ip = get_local_ip()
    zc = Zeroconf()
    info = create_service_info(local_ip)
    zc.register_service(info)
    print(f"[MDNS] {ns.SERVER_MDNS_HOSTNAME}.local -> {local_ip}")
    return zc, info

def stop_mdns(zc, info):
    zc.unregister_service(info)
    zc.close()
    print("[MDNS] Stopped")