import socket

def open_udp_socket():
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, RECEIVE_BUFFER_SIZE)
    sock.bind((LISTEN_ADDRESS, SERVER_UDP_PORT))
    return sock