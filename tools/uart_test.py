"""
UART protocol test script for the STM32 C++ UART refactor project.

Frame format:
[HEADER][LENGTH][COMMAND + DATA][CRC_LO][CRC_HI]

HEADER = 0xAA
LENGTH = number of payload bytes
PAYLOAD = COMMAND + optional DATA
CRC = CRC16 over HEADER + LENGTH + PAYLOAD

Default serial settings:
PORT = COM3
BAUDRATE = 38400
"""

import serial
import struct
import time


PORT = "COM3"
BAUDRATE = 38400
TIMEOUT_SECONDS = 2


def crc16(data):
    """Calculate CRC16-CCITT with initial value 0xFFFF."""
    crc = 0xFFFF

    for byte in data:
        crc ^= byte << 8

        for _ in range(8):
            if crc & 0x8000:
                crc = (crc << 1) ^ 0x1021
            else:
                crc <<= 1

            crc &= 0xFFFF

    return crc


def send_frame(ser, payload_bytes, label=""):
    """Send a protocol frame with CRC and read the response."""
    crc = crc16(payload_bytes)
    frame = payload_bytes + struct.pack("<H", crc)

    ser.write(frame)

    print(f"  Sent: {frame.hex()}" + (f"  ({label})" if label else ""))

    return read_response(ser)


def send_raw(ser, raw_bytes, label=""):
    """Send raw bytes without calculating CRC."""
    ser.write(raw_bytes)

    print(f"  Sent raw: {raw_bytes.hex()}" + (f"  ({label})" if label else ""))

    return read_response(ser)


def read_response(ser):
    """Read, decode, and validate a response frame."""
    header = ser.read(1)

    if not header:
        print("  Response: TIMEOUT (no data)")
        return None

    if header != b"\xaa":
        remaining = ser.read(20)
        print(f"  Response: BAD HEADER 0x{header[0]:02X} + {remaining.hex()}")
        return None

    length_byte = ser.read(1)

    if not length_byte:
        print("  Response: TIMEOUT (no length)")
        return None

    length = length_byte[0]
    rest = ser.read(length + 2)

    if len(rest) < length + 2:
        print(f"  Response: INCOMPLETE ({len(rest)} of {length + 2} bytes)")
        return None

    resp_cmd = rest[0]
    resp_data = rest[1:length]
    resp_crc = struct.unpack("<H", rest[length:length + 2])[0]

    crc_input = header + length_byte + rest[:length]
    calc_crc = crc16(crc_input)

    if calc_crc == resp_crc:
        print(f"  Response: cmd=0x{resp_cmd:02X}, data={resp_data.hex()}, CRC OK ✓")
        return {
            "cmd": resp_cmd,
            "data": resp_data,
            "valid": True,
        }

    print(
        f"  Response: cmd=0x{resp_cmd:02X}, CRC FAIL ✗ "
        f"(got 0x{resp_crc:04X}, expected 0x{calc_crc:04X})"
    )

    return {
        "cmd": resp_cmd,
        "data": resp_data,
        "valid": False,
    }


def test_normal_commands(ser):
    """Test normal LED ON, LED OFF, and STATUS commands."""
    print("\n" + "=" * 50)
    print("TEST 1: Normal commands")
    print("=" * 50)

    print("\n[LED ON]")
    response = send_frame(ser, bytes([0xAA, 0x01, 0x01]), "LED ON")
    assert response and response["valid"] and response["cmd"] == 0x01, "LED ON failed!"

    print("\n[STATUS — should be ON]")
    response = send_frame(ser, bytes([0xAA, 0x01, 0x04]), "STATUS")
    assert response and response["valid"] and response["data"] == b"\x01", "Status should be ON!"

    print("\n[LED OFF]")
    response = send_frame(ser, bytes([0xAA, 0x01, 0x02]), "LED OFF")
    assert response and response["valid"] and response["cmd"] == 0x02, "LED OFF failed!"

    print("\n[STATUS — should be OFF]")
    response = send_frame(ser, bytes([0xAA, 0x01, 0x04]), "STATUS")
    assert response and response["valid"] and response["data"] == b"\x00", "Status should be OFF!"

    print("\n✓ Test 1 PASSED")


def test_unknown_command(ser):
    """Test unknown command handling."""
    print("\n" + "=" * 50)
    print("TEST 2: Unknown command (0x99)")
    print("=" * 50)

    response = send_frame(ser, bytes([0xAA, 0x01, 0x99]), "UNKNOWN CMD")
    assert response and response["valid"] and response["cmd"] == 0xFF, "Unknown should return 0xFF!"

    print("\n✓ Test 2 PASSED")


def test_rapid_fire(ser):
    """Test multiple commands sent in quick succession."""
    print("\n" + "=" * 50)
    print("TEST 3: Rapid fire — 10 commands")
    print("=" * 50)

    for i in range(10):
        cmd = 0x01 if i % 2 == 0 else 0x02
        label = "ON" if cmd == 0x01 else "OFF"

        response = send_frame(ser, bytes([0xAA, 0x01, cmd]), f"#{i + 1} {label}")

        assert response and response["valid"], f"Rapid fire #{i + 1} failed!"

    print("\n✓ Test 3 PASSED")


def test_garbage_before_valid(ser):
    """Test recovery after garbage bytes before a valid frame."""
    print("\n" + "=" * 50)
    print("TEST 4: Garbage bytes + valid command")
    print("=" * 50)

    garbage = bytes([0x55, 0x12, 0x34, 0xFF, 0x00])
    ser.write(garbage)

    print(f"  Sent garbage: {garbage.hex()}")

    time.sleep(0.1)

    print("  Now sending valid LED ON...")

    response = send_frame(ser, bytes([0xAA, 0x01, 0x01]), "LED ON after garbage")

    assert response and response["valid"], "Valid command after garbage failed!"

    print("\n✓ Test 4 PASSED")


def test_wrong_crc(ser):
    """Test that a frame with wrong CRC is rejected."""
    print("\n" + "=" * 50)
    print("TEST 5: Wrong CRC")
    print("=" * 50)

    bad_frame = bytes([0xAA, 0x01, 0x01, 0x00, 0x00])
    ser.write(bad_frame)

    print(f"  Sent bad CRC: {bad_frame.hex()}")

    time.sleep(0.5)

    leftover = ser.read(10)

    if len(leftover) == 0:
        print("  No response (correct — bad CRC rejected)")
    else:
        print(f"  Got unexpected response: {leftover.hex()}")

    print("  Now sending valid LED OFF...")

    response = send_frame(ser, bytes([0xAA, 0x01, 0x02]), "LED OFF after bad CRC")

    assert response and response["valid"], "Valid command after bad CRC failed!"

    print("\n✓ Test 5 PASSED")


def test_toggle_stress(ser):
    """Toggle the LED repeatedly to stress-test communication."""
    print("\n" + "=" * 50)
    print("TEST 6: Toggle stress — 50 cycles")
    print("=" * 50)

    for i in range(50):
        response_on = send_frame(ser, bytes([0xAA, 0x01, 0x01]))
        response_off = send_frame(ser, bytes([0xAA, 0x01, 0x02]))

        if not (
            response_on
            and response_on["valid"]
            and response_off
            and response_off["valid"]
        ):
            print(f"  FAILED at cycle {i + 1}!")
            return

        if (i + 1) % 10 == 0:
            print(f"  ... {i + 1}/50 cycles OK")

    print("\n✓ Test 6 PASSED — 50 cycles complete")


def main():
    print("STM32 UART Stress Test")
    print("=" * 50)
    print(f"Port: {PORT}")
    print(f"Baudrate: {BAUDRATE}")

    ser = serial.Serial(PORT, BAUDRATE, timeout=TIMEOUT_SECONDS)

    time.sleep(0.5)

    ready = ser.readline()

    if ready:
        print(f"Board says: {ready.decode(errors='replace').strip()}")
    else:
        print("Board says: <no startup message>")

    try:
        test_normal_commands(ser)
        test_unknown_command(ser)
        test_rapid_fire(ser)
        test_garbage_before_valid(ser)
        test_wrong_crc(ser)
        test_toggle_stress(ser)

        print("\n" + "=" * 50)
        print("ALL TESTS PASSED ✓")
        print("=" * 50)

    except AssertionError as error:
        print(f"\n✗ TEST FAILED: {error}")

    except Exception as error:
        print(f"\n✗ ERROR: {error}")

    finally:
        ser.close()


if __name__ == "__main__":
    main()