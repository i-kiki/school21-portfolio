import sys

from scapy.all import IP, TCP, Raw, Loopback, conf, send, sendp
from scapy.supersocket import L3RawSocket

DST_IP = "127.0.0.1"
DST_PORT = 12345
SRC_PORT = 40000
MESSAGE = "Dear Steel Cat! This is no attack, it's my humster Pinkie you should track"


def build_packet():
    return (
        IP(dst=DST_IP)
        / TCP(sport=SRC_PORT, dport=DST_PORT, flags="PA", seq=1000, ack=1)
        / Raw(load=MESSAGE.encode())
    )


def main():
    packet = build_packet()
    packet.show()

    if sys.platform == "darwin":
        sendp(Loopback(type=2) / packet, iface="lo0", verbose=True)
    else:
        conf.L3socket = L3RawSocket
        send(packet, verbose=True)


if __name__ == "__main__":
    main()
