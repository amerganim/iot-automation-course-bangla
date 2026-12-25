"""Read holding registers from a Modbus TCP device. No extra package needed.

Example:
  python modbus_tcp_read.py 192.168.0.120 --first 0 --count 3
"""
import argparse
import socket
import struct


def make_request(transaction, unit, first, count):
    # transaction, protocol (0), length (6), unit, function 3, first register, count
    return struct.pack(">HHHBBHH", transaction, 0, 6, unit, 3, first, count)


def read_answer(data):
    """Return the list of registers from the answer bytes."""
    if len(data) < 9:
        raise ValueError("The answer is too short.")
    function = data[7]
    if function & 0x80:
        raise ValueError(f"The device said error {data[8]}. (2 = wrong register address)")
    size = data[8]
    return list(struct.unpack(f">{size // 2}H", data[9:9 + size]))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("host")
    parser.add_argument("--port", type=int, default=502)
    parser.add_argument("--unit", type=int, default=1)
    parser.add_argument("--first", type=int, default=0)
    parser.add_argument("--count", type=int, default=3)
    args = parser.parse_args()

    with socket.create_connection((args.host, args.port), timeout=5) as connection:
        connection.sendall(make_request(1, args.unit, args.first, args.count))
        values = read_answer(connection.recv(260))
    for number, value in enumerate(values, start=args.first):
        print(f"register {number} = {value}")


if __name__ == "__main__":
    main()
