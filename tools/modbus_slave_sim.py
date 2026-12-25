"""A fake Modbus RTU sensor. Your PC becomes the sensor.

Why? You can learn Modbus without buying a sensor.

Start:   python modbus_slave_sim.py --port COM5
Then type in this window:
   0 520      write 520 to register 0  (pH 5.20)
   1 301      write 301 to register 1  (30.1 C)
   list       show all registers
   q          stop

The first registers are:  0 = pH x 100 (650 = 6.50),  1 = temperature x 10
"""
import argparse
import threading
import time


def crc16(data):
    """Modbus CRC. Both sides calculate it to find broken messages."""
    crc = 0xFFFF
    for byte in data:
        crc ^= byte
        for _ in range(8):
            if crc & 1:
                crc = (crc >> 1) ^ 0xA001
            else:
                crc >>= 1
    return crc


def add_crc(data):
    value = crc16(data)
    return bytes(data) + bytes([value & 0xFF, value >> 8])     # low byte first


def handle_request(frame, slave_id, registers):
    """Read one request. Return the answer, or None when we must stay silent."""
    if len(frame) < 8 or add_crc(frame[:-2]) != bytes(frame):
        return None                                  # broken message
    if frame[0] != slave_id:
        return None                                  # the message is for another sensor

    function = frame[1]
    first = frame[2] << 8 | frame[3]
    value = frame[4] << 8 | frame[5]

    def error(code):
        return add_crc([slave_id, function | 0x80, code])

    if function in (3, 4):                           # read registers
        count = value
        if count < 1 or count > 125:
            return error(3)
        if first + count > len(registers):
            return error(2)
        body = [slave_id, function, count * 2]
        for number in registers[first:first + count]:
            body += [number >> 8 & 0xFF, number & 0xFF]
        return add_crc(body)

    if function == 6:                                # write one register
        if first >= len(registers):
            return error(2)
        registers[first] = value
        return bytes(frame)                          # the answer is a copy

    return error(1)                                  # we do not know this function


def serve(port, slave_id, registers, stop):
    buffer = b""
    while not stop.is_set():
        data = port.read(256)                        # returns after 20 ms of silence
        if data:
            buffer += data
            continue
        if buffer:
            answer = handle_request(buffer, slave_id, registers)
            print("IN :", buffer.hex(" "))
            if answer:
                port.write(answer)
                print("OUT:", answer.hex(" "))
            buffer = b""


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--port", required=True, help="example: COM5 or /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=9600)
    parser.add_argument("--id", type=int, default=1, help="slave ID")
    args = parser.parse_args()

    import serial

    registers = [0] * 20
    registers[0] = 650
    registers[1] = 254

    port = serial.Serial(args.port, args.baud, timeout=0.02)
    # Keep the ESP32 running. These two lines can reset the board.
    port.dtr = False
    port.rts = False

    stop = threading.Event()
    worker = threading.Thread(target=serve, args=(port, args.id, registers, stop), daemon=True)
    worker.start()
    print(__doc__)
    print(f"Sensor {args.id} is ready on {args.port}, {args.baud} baud.")

    try:
        while True:
            words = input().split()
            if words == ["q"]:
                break
            if words == ["list"]:
                print(registers)
            elif len(words) == 2 and all(word.isdigit() for word in words):
                address, value = int(words[0]), int(words[1])
                if address < len(registers) and value <= 65535:
                    registers[address] = value
                    print(f"Register {address} is now {value}")
                else:
                    print("Address must be 0-19. Value must be 0-65535.")
            elif words:
                print("Type for example:  0 520")
    except (KeyboardInterrupt, EOFError):
        pass
    stop.set()
    time.sleep(0.1)
    port.close()


if __name__ == "__main__":
    main()
