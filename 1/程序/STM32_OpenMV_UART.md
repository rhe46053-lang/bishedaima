# STM32 与 OpenMV UART 通信示例

## 1. 硬件连接

- STM32 TX -> OpenMV RX
- STM32 RX -> OpenMV TX
- 共地
- STM32 USART1 使用 115200 8N1
- OpenMV 使用对应 `UART(x, 115200)`，例如 `UART(3, 115200)`

## 2. STM32 端现状

项目中已有 `user/src/usart.c` 和 `user/inc/usart.h`，使用 DMA 接收 8 字节命令，并支持两种命令：

- `0x03` 读取寄存器
- `0x06` 写入寄存器

STM32 返回格式为：

- 头部：`0x5A 0x5A`
- 数据长度
- 数据内容
- CRC 校验

已支持的寄存器包括：

- `com_R0` 中心像素温度
- `com_R1` 传感器温度
- `com_R2` 最高温度
- `com_R3` 最低温度
- `com_R4` 平均温度
- `com_R10` 发射率
- `com_R11` 波特率
- `com_R12` 输出模式
- `com_R14` 刷新率

## 3. OpenMV 端示例脚本

已创建 `openmv_uart.py`，它实现：

- 发送读寄存器命令
- 发送写寄存器命令
- 设置 STM32 输出模式为 `mode1`（summary）
- 读取 STM32 的 summary 数据包

### 主要流程

1. 用 `build_write_packet(12, 1)` 将 `com_R12` 设为 `1`，让 STM32 发送 summary 数据
2. 用 `read_summary()` 读取 14 字节数据包并解析
3. 如果 summary 未收到，再用 `read_register(0)` 读取 `com_R0`

## 4. 使用说明

1. 将 `openmv_uart.py` 拷贝到 OpenMV
2. 按照硬件连接接线
3. 在 OpenMV 上运行脚本
4. STM32 端会返回温度 summary 或单个寄存器值

## 5. 推荐调试方法

- 先用串口调试工具确认 STM32 `USART1` 能正常发送数据
- 确保 OpenMV 与 STM32 都使用 `3.3V TTL` 串口，不要直接接 5V
- 如果要稳定传输大数据，可优先使用 summary 模式 `com_R12 = 1`
