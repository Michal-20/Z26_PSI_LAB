import socket
import sys

DGRAM_SIZE = 512

def main():
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <port>", file=sys.stderr)
        sys.exit(1)

    port = int(sys.argv[1])
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.bind(("0.0.0.0", port))
    print(f"Listening on UDP port {port}...", flush=True)

    expected_seq = 0

    try:
        while True:
            data, addr = sock.recvfrom(DGRAM_SIZE)
            message = data.split(b"\x00", 1)[0].decode("utf-8", errors="replace")
            parts = message.strip().split(" ")

            if len(parts) < 2 or not parts[0].isdigit():
                continue

            seq_num = int(parts[0])
            timestamp = parts[1]

            if seq_num == 0 and expected_seq > 1:
                expected_seq = 0

            if seq_num == expected_seq:
                print(f"[{addr[0]}:{addr[1]}] Received packet #{seq_num}, timestamp={timestamp}", flush=True)
                ack = str(seq_num % 2).encode("ascii")
                sock.sendto(ack, addr)
                expected_seq += 1
            elif seq_num < expected_seq:
                print(f"[{addr[0]}:{addr[1]}] Duplicate packet #{seq_num}, resending ACK", flush=True)
                ack = str(seq_num % 2).encode("ascii")
                sock.sendto(ack, addr)
    except KeyboardInterrupt:
        pass
    finally:
        sock.close()

if __name__ == "__main__":
    main()