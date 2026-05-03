"""
OpenMV 与 STM32 通信示例脚本

STM32 端使用 USART1 (115200, 8N1)，OpenMV 端使用对应 UART TX/RX。
连接方式：
- STM32 TX -> OpenMV RX
- STM32 RX -> OpenMV TX
- 共地

该脚本演示：
1. 发送读取寄存器命令
2. 解析 STM32 返回的数据包
3. 设置 STM32 输出模式为 summary
"""

import time
from pyb import UART, LED

uart = UART(3, 115200, timeout_char=100)
led = LED(1)


def crc16_sum(data):
    s = 0
    for b in data:
        s = (s + b) & 0xFFFF
    return s


def build_read_packet(reg):
    packet = bytearray([0x5A, 0x5A, 0x03, reg])
    crc = crc16_sum(packet)
    packet.extend([crc >> 8, crc & 0xFF, 0x00, 0x00])
    return packet


def build_write_packet(reg, value):
    packet = bytearray([0x5A, 0x5A, 0x06, reg, (value >> 8) & 0xFF, value & 0xFF])
    crc = crc16_sum(packet)
    packet.extend([crc >> 8, crc & 0xFF])
    return packet


def read_response(length=8, timeout_ms=500):
    t0 = time.ticks_ms()
    while time.ticks_diff(time.ticks_ms(), t0) < timeout_ms:
        if uart.any() >= length:
            data = uart.read(length)
            return data
        time.sleep_ms(10)
    return None


def parse_read_response(resp):
    if not resp or len(resp) < 8:
        return None
    if resp[0] != 0x5A or resp[1] != 0x5A:
        return None
    payload_len = resp[2] << 8 | resp[3]
    if payload_len != 2:
        return None
    value = (resp[4] << 8) | resp[5]
    crc = (resp[6] << 8) | resp[7]
    if crc != crc16_sum(resp[0:6]):
        return None
    return value


def set_output_mode(mode):
    pkt = build_write_packet(12, mode)
    uart.write(pkt)


def read_register(reg):
    pkt = build_read_packet(reg)
    uart.write(pkt)
    resp = read_response(8)
    return parse_read_response(resp)


def read_summary():
    # STM32 mode1 输出 summary：14 字节
    data = read_response(14)
    if not data or len(data) < 14:
        return None
    if data[0] != 0x5A or data[1] != 0x5A:
        return None
    payload_len = data[2] << 8 | data[3]
    if payload_len != 8:
        return None
    crc = (data[12] << 8) | data[13]
    if crc != crc16_sum(data[0:12]):
        return None
    return {
        'Tmax': (data[4] << 8) | data[5],
        'Tmin': (data[6] << 8) | data[7],
        'Tavg': (data[8] << 8) | data[9],
        'Tcenter': (data[10] << 8) | data[11],
    }


def to_temperature(value):
    return value / 100.0


if __name__ == '__main__':
    led.on()
    time.sleep_ms(200)
    led.off()

    print('OpenMV -> STM32 UART communication start')
    # 先设置 STM32 输出 summary 模式
    set_output_mode(1)
    time.sleep_ms(100)

    while True:
        # 读取 summary 数据，如果 STM32 在 mode1 的情况下，会持续发送 14 字节 summary 数据包
        summary = read_summary()
        if summary:
            print('Summary:', summary)
            print('Tmax =', to_temperature(summary['Tmax']), '°C')
            print('Tmin =', to_temperature(summary['Tmin']), '°C')
            print('Tavg =', to_temperature(summary['Tavg']), '°C')
            print('Tcenter =', to_temperature(summary['Tcenter']), '°C')
        else:
            print('No summary received, try read single register...')
            center = read_register(0)
            if center is not None:
                print('Center T register (R0):', to_temperature(center), '°C')
        time.sleep_ms(500)
