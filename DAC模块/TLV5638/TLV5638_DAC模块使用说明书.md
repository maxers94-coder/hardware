# TLV5638 双通道 12 位 DAC 模块使用说明书

> 适用硬件：`TLV5638_V1_1` 双通道 DAC 模块  
> 核心器件：TLV5638CDRG4  
> 说明书版本：V1.0  
> 推荐工作方式：+5 V 供电、3.3 V 数字控制、内部 2.048 V 基准、快速模式

---

## 1. 模块简介

本模块采用 TLV5638 双通道 12 位电压输出 DAC，可通过三线串行接口控制两路模拟电压：

- 两路独立模拟输出：`OUTA`、`OUTB`
- 12 位分辨率，数字码范围为 `0～4095`
- 支持内部 1.024 V 或 2.048 V 基准
- 支持外部参考电压
- 支持快速模式和慢速模式
- 快速模式典型建立时间约 1 μs
- 慢速模式典型建立时间约 3.5 μs
- 最大串行时钟频率为 20 MHz
- 接口只有写入功能，没有 MISO，也不能读回寄存器

模块本身为单电源 DAC。虽然板上引出了 `-5V`，但 TLV5638 芯片只使用 `+5V` 和 `GND`，`-5V` 不会使输出变成负电压。

在推荐的内部 2.048 V 基准模式下：

```text
理想输出范围：0～4.095 V
理想分辨率：1 mV/LSB
```

---

## 2. 模块正面方向

以下接口方向均以：

- PCB 元件面朝上；
- SMA 接口位于右侧；
- 控制排针位于左侧；

作为观察方向。

右侧两个 SMA 接口：

```text
上方 SMA：OUTB
下方 SMA：OUTA
```

左侧五针控制排针从上到下为：

```text
DIN
CLK
CS
V-REF
GND
```

白色四针电源接口从左到右为：

```text
-5V
GND
GND
+5V
```

板上方右侧还有一组辅助电源排针，丝印同样标有 `-5V / GND / +5V`。板上方左侧排针为辅助地端子。

板下方标有 `NC` 的排针不得作为信号接口使用。

---

## 3. 接口定义

### 3.1 控制排针

| 实物位置 | 原理图引脚 | 名称 | 方向 | 功能 |
|---|---:|---|---|---|
| 最上方 | JP15-5 | DIN | 输入 | 串行数据输入 |
| 第2针 | JP15-4 | CLK | 输入 | 串行时钟输入，对应芯片 SCLK |
| 第3针 | JP15-3 | CS | 输入 | 片选，低电平有效 |
| 第4针 | JP15-2 | V-REF | 输入/输出 | 外部参考输入或内部参考输出 |
| 最下方 | JP15-1 | GND | 电源 | 数字控制器与模块共地 |

DIN、CLK、CS 均经过板载 50 Ω 串联电阻后进入 TLV5638，可减轻长连线产生的振铃。

### 3.2 电源接口

| 名称 | 是否必须 | 说明 |
|---|---|---|
| +5V | 必须 | TLV5638 的工作电源 |
| GND | 必须 | 电源地和数字信号参考地 |
| -5V | 不需要 | TLV5638 核心电路不使用，可悬空 |

独立使用本模块时，只连接：

```text
电源 +5V  → 模块 +5V
电源 GND  → 模块 GND
```

不要把 `-5V` 接到芯片的 `+5V` 端，也不要反接电源。

### 3.3 模拟输出接口

| 接口 | 功能 |
|---|---|
| OUTA | DAC A 通道电压输出 |
| OUTB | DAC B 通道电压输出 |

每路输出均带有板载串联隔离电阻和约 100 pF 对地电容，用于减轻高速跳变和外接电缆造成的振铃。

---

## 4. 重要电气限制

### 4.1 数字接口电平

模块由 +5 V 供电时，可直接接收常见的 3.3 V CMOS 输出，因此可连接：

- STM32 的 3.3 V GPIO；
- FPGA 的 3.3 V IO；
- 其他 3.3 V SPI 主机。

必须将主控板 GND 与 DAC 模块 GND 连接。

不要在 DAC 模块未供电时，长时间向 DIN、CLK、CS 或 V-REF 输入高电平。

### 4.2 输出负载

TLV5638 是电压输出 DAC，不是 50 Ω 功率驱动器。

推荐：

```text
负载电阻：不小于 2 kΩ
更推荐：10 kΩ或更高
示波器：使用 1 MΩ输入
```

禁止直接使用示波器的 `50 Ω终端` 测量本模块。使用 50 Ω终端时，输出会明显降低，并可能使 DAC 输出级过载。

SMA 接口可以使用 50 Ω同轴线传输，但接收端仍应设置为高阻输入。

### 4.3 输出范围

在 +5 V 供电、内部 2.048 V 基准时：

```text
VOUT = 2 × VREF × CODE / 4096
```

因此：

```text
VOUT = CODE × 1 mV
```

其中 `CODE` 范围为 `0～4095`。

最大数字码 `4095` 对应的理想输出为：

```text
4.095 V
```

不是 5 V。输出不能产生负电压。

### 4.4 V-REF 接口

本模块的 `V-REF` 排针通过 50 Ω 电阻连接到芯片 REF 引脚，并带有约 100 pF 对地电容。

使用内部基准时：

- `V-REF` 是内部参考电压的输出端；
- 不得向该引脚施加外部电压；
- 可以用高阻万用表测量；
- 不建议用它给其他大电流电路供电。

使用内部 2.048 V 基准后，V-REF 对地应测得约 2.048 V。

---

## 5. 首次上电检查

### 5.1 断电检查

上电前完成以下检查：

1. 使用万用表电阻档测量 `+5V` 与 `GND`，确认没有接近 0 Ω 的硬短路。
2. 检查白色电源插座方向。
3. 检查 OUTA、OUTB 的 SMA 中心导体与地之间没有焊锡短路。
4. 确认主控器的 DIN、CLK、CS 没有误接到 V-REF。
5. CS 在主控复位期间应保持高电平。

### 5.2 限流上电

首次建议使用可调电源：

```text
输出电压：5.0 V
限流值：50 mA
```

只连接 +5 V 和 GND，不连接 -5 V。

正常现象：

- 芯片不应明显发热；
- 未进行 SPI 初始化时，OUTA、OUTB 通常接近 0 V；
- 内部基准不会自动输出 2.048 V，必须先发送控制字；
- 整板电流应为数 mA 量级。

如果上电立即触发 50 mA 限流，应马上断电检查电源极性和焊接短路。

---

## 6. SPI 通信配置

### 6.1 推荐配置

```text
工作模式：SPI Mode 1
CPOL：0
CPHA：1，即第二个时钟边沿采样
位序：MSB First
数据长度：16 bit
CS：软件控制，低电平有效
推荐初始时钟：1 MHz
允许的最高时钟：20 MHz
```

TLV5638 在 SCLK 下降沿采样 DIN，因此主控应在下降沿到来之前准备好数据。

### 6.2 一帧数据的过程

```text
1. 空闲时 CS=1，CLK=0
2. 将 CS 拉低
3. 从 D15 开始发送
4. 共发送16位，MSB先发
5. TLV5638在每个CLK下降沿采样DIN
6. 第16位发送完成后，将CS拉高
```

如果主控 SPI 数据宽度为 8 位，应在同一次 CS 低电平期间连续发送：

```text
先发送高8位
再发送低8位
```

中间不能把 CS 拉高。

### 6.3 FPGA 位操作时序

可按下面的顺序实现：

```text
空闲：
    CS = 1
    CLK = 0

开始发送：
    CS = 0
    DIN = D15

循环16次：
    CLK = 1
    等待半个时钟周期
    CLK = 0        // TLV5638在此下降沿采样
    等待半个时钟周期
    DIN切换到下一位

结束：
    CS = 1
    CLK = 0
```

建议 FPGA 调试初期将串行时钟设置为 100 kHz～1 MHz，确认数据字正确后再提高速度。

---

## 7. 16 位数据格式

TLV5638 的每个写入字均为 16 位：

```text
D15    D14    D13    D12    D11................D0
R1     SPD    PWR    R0           12位数据
```

### 7.1 控制位

| 位 | 名称 | 0 | 1 |
|---:|---|---|---|
| D15 | R1 | 与R0共同选择寄存器 | 与R0共同选择寄存器 |
| D14 | SPD | 慢速模式 | 快速模式 |
| D13 | PWR | 正常工作 | 低功耗关断 |
| D12 | R0 | 与R1共同选择寄存器 | 与R1共同选择寄存器 |

### 7.2 寄存器选择

| R1 | R0 | 操作 |
|---:|---:|---|
| 0 | 0 | 写入 DAC B，同时写入 BUFFER |
| 0 | 1 | 只写 BUFFER，不立即改变输出 |
| 1 | 0 | 写入 DAC A，同时用 BUFFER 内容更新 DAC B |
| 1 | 1 | 写控制寄存器 |

这里最容易出错的是：

> 写入 DAC A 时，DAC B 也会同时从 BUFFER 取值更新。

因此，应明确管理 BUFFER 中保存的 B 通道数据。

---

## 8. 使用内部参考电压

## 8.1 推荐配置：内部 2.048 V，快速模式

上电后首先发送：

```text
0xD002
```

该控制字表示：

```text
R1=1，R0=1：写控制寄存器
SPD=1：快速模式
PWR=0：正常工作
REF1:REF0=10：内部2.048 V基准
```

发送完成后，用万用表测量：

```text
V-REF 对 GND ≈ 2.048 V
```

内部基准配置只需在上电初始化时写入一次。正常运行期间不需要每次写 DAC 数据前重复配置。

## 8.2 其他参考配置字

| 工作模式 | 参考电压 | 控制字 |
|---|---:|---:|
| 快速 | 内部 2.048 V | `0xD002` |
| 慢速 | 内部 2.048 V | `0x9002` |
| 快速 | 内部 1.024 V | `0xD001` |
| 慢速 | 内部 1.024 V | `0x9001` |
| 快速 | 外部参考 | `0xD000` |
| 慢速 | 外部参考 | `0x9000` |

对于一般直流控制电压，慢速模式功耗更低；对于阶跃或波形输出，推荐快速模式。

## 8.3 内部 1.024 V 模式

内部 1.024 V 基准时：

```text
理想输出范围：0～2.0475 V
分辨率：0.5 mV/LSB
```

---

## 9. 设置 DAC 输出

以下示例均按：

```text
内部2.048 V基准
快速模式
正常工作
```

进行说明。

### 9.1 写入 A 通道

```text
WORD_A = 0xC000 | CODE_A
```

例如 A 通道输出 2.048 V：

```text
CODE_A = 2048 = 0x800
WORD_A = 0xC800
```

注意：写 A 时，B 通道会同时更新为 BUFFER 中的数据。

### 9.2 写入 B 通道

```text
WORD_B = 0x4000 | CODE_B
```

例如 B 通道输出 1.000 V：

```text
CODE_B = 1000 = 0x3E8
WORD_B = 0x43E8
```

该操作会同时把相同数据写入 B 通道 BUFFER。

### 9.3 两通道同步更新

若要求 OUTA 与 OUTB 在同一时刻变化：

第一步，只把 B 数据写入 BUFFER：

```text
0x5000 | CODE_B
```

第二步，写入 A：

```text
0xC000 | CODE_A
```

第二个数据字完成后：

- DAC A 更新为 CODE_A；
- DAC B 从 BUFFER 更新为 CODE_B；
- 两路输出同步改变。

示例：

```text
目标：
OUTA = 3.300 V
OUTB = 1.000 V

发送：
0x53E8    // B=1000，先写BUFFER
0xCCE4    // A=3300，并同步更新B
```

---

## 10. 常用电压与数据字

内部 2.048 V 基准下，数字码近似等于目标毫伏数：

```text
CODE = 目标电压的毫伏值
```

| 目标电压 | CODE十进制 | CODE十六进制 | A通道快速模式 | B通道快速模式 |
|---:|---:|---:|---:|---:|
| 0 V | 0 | `0x000` | `0xC000` | `0x4000` |
| 0.500 V | 500 | `0x1F4` | `0xC1F4` | `0x41F4` |
| 1.000 V | 1000 | `0x3E8` | `0xC3E8` | `0x43E8` |
| 1.650 V | 1650 | `0x672` | `0xC672` | `0x4672` |
| 2.048 V | 2048 | `0x800` | `0xC800` | `0x4800` |
| 2.500 V | 2500 | `0x9C4` | `0xC9C4` | `0x49C4` |
| 3.300 V | 3300 | `0xCE4` | `0xCCE4` | `0x4CE4` |
| 4.095 V | 4095 | `0xFFF` | `0xCFFF` | `0x4FFF` |

实际测量值会受到内部参考误差、增益误差、零点误差、负载和万用表精度影响，不会与理想值完全相同。

---

## 11. STM32 HAL 使用示例

### 11.1 CubeMX 配置

SPI 建议设置为：

```text
Mode：Master
Direction：2 Lines 或 Transmit Only
Data Size：8 Bits
Clock Polarity：Low
Clock Phase：2 Edge
NSS：Software
First Bit：MSB First
Baud Rate：初始约1 MHz
```

CS 使用普通 GPIO 输出：

```text
空闲状态：高电平
发送状态：低电平
```

### 11.2 完整基础驱动

```c
#include "main.h"
#include <math.h>
#include <stdint.h>

extern SPI_HandleTypeDef hspi1;

/* 根据自己的工程修改 */
#define DAC_CS_GPIO_Port GPIOA
#define DAC_CS_Pin       GPIO_PIN_4

#define TLV5638_CTRL_FAST_INT_2048  0xD002u
#define TLV5638_CTRL_SLOW_INT_2048  0x9002u

#define TLV5638_A_FAST_BASE          0xC000u
#define TLV5638_B_FAST_BASE          0x4000u
#define TLV5638_BUF_B_FAST_BASE      0x5000u

static void TLV5638_Write16(uint16_t word)
{
    uint8_t tx[2];

    tx[0] = (uint8_t)(word >> 8);
    tx[1] = (uint8_t)(word & 0xFFu);

    HAL_GPIO_WritePin(DAC_CS_GPIO_Port, DAC_CS_Pin, GPIO_PIN_RESET);

    if (HAL_SPI_Transmit(&hspi1, tx, 2, 10) != HAL_OK)
    {
        /* 可在此加入错误处理 */
    }

    while (__HAL_SPI_GET_FLAG(&hspi1, SPI_FLAG_BSY))
    {
    }

    HAL_GPIO_WritePin(DAC_CS_GPIO_Port, DAC_CS_Pin, GPIO_PIN_SET);
}

static uint16_t TLV5638_CodeFromVoltage(float voltage)
{
    /* 内部2.048 V参考时，1 LSB约为1 mV */
    if (voltage <= 0.0f)
    {
        return 0u;
    }

    if (voltage >= 4.095f)
    {
        return 4095u;
    }

    return (uint16_t)(voltage * 1000.0f + 0.5f);
}

void TLV5638_Init(void)
{
    HAL_GPIO_WritePin(DAC_CS_GPIO_Port, DAC_CS_Pin, GPIO_PIN_SET);
    HAL_Delay(2);

    /* 内部2.048 V、快速模式、正常工作 */
    TLV5638_Write16(TLV5638_CTRL_FAST_INT_2048);

    /* 先清零B及BUFFER，再清零A */
    TLV5638_Write16(TLV5638_B_FAST_BASE | 0x000u);
    TLV5638_Write16(TLV5638_A_FAST_BASE | 0x000u);
}

void TLV5638_SetA(float voltage)
{
    uint16_t code = TLV5638_CodeFromVoltage(voltage);

    /*
     * 写A时会同时将BUFFER内容传给B。
     * 使用本函数前，应确保BUFFER中保存的是希望B保持的值。
     */
    TLV5638_Write16(TLV5638_A_FAST_BASE | code);
}

void TLV5638_SetB(float voltage)
{
    uint16_t code = TLV5638_CodeFromVoltage(voltage);

    /* 同时更新B输出和B的BUFFER */
    TLV5638_Write16(TLV5638_B_FAST_BASE | code);
}

void TLV5638_SetAB_Sync(float voltage_a, float voltage_b)
{
    uint16_t code_a = TLV5638_CodeFromVoltage(voltage_a);
    uint16_t code_b = TLV5638_CodeFromVoltage(voltage_b);

    /* 第一步：只更新B的BUFFER */
    TLV5638_Write16(TLV5638_BUF_B_FAST_BASE | code_b);

    /* 第二步：同时更新A和B */
    TLV5638_Write16(TLV5638_A_FAST_BASE | code_a);
}
```

### 11.3 调用示例

```c
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_SPI1_Init();

    TLV5638_Init();

    /* A输出1.65 V */
    TLV5638_SetA(1.650f);

    /* B输出2.50 V */
    TLV5638_SetB(2.500f);

    /* A=3.30 V、B=1.00 V，同步更新 */
    TLV5638_SetAB_Sync(3.300f, 1.000f);

    while (1)
    {
    }
}
```

---

## 12. FPGA 控制建议

FPGA 只需要三个输出信号：

```text
FPGA_DIN  → 模块DIN
FPGA_SCLK → 模块CLK
FPGA_CS   → 模块CS
FPGA_GND  → 模块GND
```

推荐状态机流程：

```text
IDLE
  CS=1
  SCLK=0
  等待start

LOAD
  锁存16位word
  bit_count=15
  DIN=word[15]
  CS=0

CLOCK_HIGH
  SCLK=1

CLOCK_LOW
  SCLK=0
  TLV5638在下降沿采样
  若bit_count>0：
      bit_count减1
      DIN切换到下一位
      返回CLOCK_HIGH
  否则：
      进入FINISH

FINISH
  CS=1
  SCLK=0
  输出done
  返回IDLE
```

调试时建议把 SCLK 分频到 1 MHz 左右。逻辑分析仪应观察到：

- CS 低电平期间恰好有 16 个时钟；
- DIN 从 D15 开始；
- 高字节先发送；
- CS 不应在两个字节之间变高；
- 空闲时 CS 为高，CLK 为低。

---

## 13. 首次功能验证流程

### 第一步：启用内部参考

发送：

```text
0xD002
```

测量：

```text
V-REF 对 GND ≈ 2.048 V
```

若 V-REF 仍为 0 V，应优先检查 SPI 模式、CS、位序和供电。

### 第二步：测试零码

发送：

```text
0x4000    // B=0，同时BUFFER=0
0xC000    // A=0，同时保持B=0
```

预期：

```text
OUTA ≈ 0 V
OUTB ≈ 0 V
```

由于单电源输出级存在零点误差，零码不一定精确等于 0.000 V。

### 第三步：测试中点

发送：

```text
0x4800    // B=2.048 V
0xC800    // A=2.048 V
```

预期：

```text
OUTA ≈ 2.048 V
OUTB ≈ 2.048 V
```

### 第四步：测试高电平

发送：

```text
0x4CE4    // B=3.300 V
0xCCE4    // A=3.300 V
```

预期：

```text
OUTA ≈ 3.30 V
OUTB ≈ 3.30 V
```

### 第五步：测试双通道同步更新

重复执行：

```text
0x5000 | CODE_B
0xC000 | CODE_A
```

用双通道示波器观察 OUTA 和 OUTB，应在第二个写入字完成时同步跳变。

---

## 14. 波形输出方法

TLV5638 可以输出低速任意波形，但本质上仍是逐点更新的 DAC。

以 N 点正弦表为例：

```text
CODE[n] = OFFSET + AMPLITUDE × sin(2πn/N)
```

内部 2.048 V 基准时，可令：

```text
OFFSET = 2048
```

此时输出中心电压约为 2.048 V。

例如希望输出约 2 Vpp、中心为 2.048 V 的正弦波：

```text
OFFSET = 2048
AMPLITUDE = 1000
```

对应理想输出范围：

```text
1.048 V～3.048 V
```

输出频率关系：

```text
波形频率 = DAC更新频率 / 每周期采样点数
```

例如：

```text
更新频率 = 100 kS/s
每周期点数 = 100
波形频率 = 1 kHz
```

注意事项：

- 波形输出应使用快速模式；
- 数字码不得小于 0 或大于 4095；
- 输出为单极性，不能低于 0 V；
- 若需要真正的负电压，应增加运放偏置和双电源输出级；
- 板载 100 pF 电容和外接探头电容会影响高速建立时间；
- 若需要驱动 50 Ω负载，必须在 DAC 后增加高速运放缓冲器。

---

## 15. 使用外部参考电压

虽然推荐使用内部参考，本模块也支持通过 V-REF 输入外部参考。

推荐外部参考：

```text
1.024 V
或
2.048 V
```

使用步骤：

1. 确认当前没有启用内部参考。
2. 将精密外部参考接到 V-REF。
3. 外部参考地接模块 GND。
4. 发送外部参考配置字，例如快速模式：

   ```text
   0xD000
   ```

5. 再写入 DAC 数据。

重要警告：

- 外部参考存在时，必须选择外部参考模式；
- 不得同时启用内部参考并强行向 V-REF 输入电压；
- 从外部参考切换到内部参考前，应先断开外部参考源；
- 外部参考电压过高会使输出上端削顶。

---

## 16. 低功耗模式

D13 为 PWR 位：

```text
PWR=0：正常工作
PWR=1：低功耗关断
```

推荐关断控制字：

```text
0xF002
```

它表示快速模式、内部 2.048 V参考配置并进入关断。

重新工作时，建议依次执行：

```text
1. 重新发送0xD002
2. 重新写入B通道数据
3. 重新写入A通道数据
```

这样可避免不同上电或关断状态下的寄存器不确定性。

---

## 17. 常见故障排查

### 17.1 V-REF 测不到 2.048 V

检查顺序：

1. +5 V 是否正确；
2. 模块和主控是否共地；
3. 是否发送了 `0xD002`；
4. SPI 是否为 MSB First；
5. SPI 是否为 CPOL=0、CPHA=1；
6. CS 是否在完整16位期间保持低；
7. 是否把两个8位数据的顺序发反；
8. V-REF 是否被外部电源或其他电路强行拉住。

### 17.2 OUTA、OUTB 始终为 0 V

可能原因：

- 内部参考未启用；
- SPI 时序错误；
- CS 没有下降沿；
- 发送的始终是零码；
- DIN 与 CLK 接反；
- 主控 GPIO 仍处于输入状态；
- 使用了错误的芯片寄存器前缀。

### 17.3 输出只有预期值的一半或明显偏低

优先检查：

- 示波器是否开启了 50 Ω终端；
- 负载电阻是否太小；
- 输出是否被其他模块并联；
- 是否使用了内部 1.024 V 基准；
- 外部参考电压是否只有预期值的一半。

### 17.4 写 A 时 B 通道突然变化

这是 TLV5638 的正常寄存器机制：

```text
写A时，B会从BUFFER同步更新。
```

解决方法：

- 设置 B 时使用 `0x4000 | CODE_B`，确保 BUFFER 与当前 B 相同；
- 或使用双通道同步更新流程；
- 不要把 BUFFER 当作无关寄存器。

### 17.5 V-REF 正常，但输出电压不正确

检查：

- A 通道前缀应为 `0xC000`；
- B 通道前缀应为 `0x4000`；
- 数据码是否限制在 12 位；
- 是否错误地发送了低字节在前；
- 电压换算是否按 4096 而不是 4095；
- 目标电压是否超过 4.095 V。

### 17.6 输出有毛刺或噪声

建议：

- 降低 SPI 时钟；
- 缩短杜邦线；
- 使用完整地线，不要只接信号线；
- 示波器使用短地弹簧；
- 避免数字时钟线靠近 OUTA、OUTB；
- 更新完成后再进行 ADC 采样；
- 必要时在软件中等待 1～5 μs 后读取稳定电压。

### 17.7 芯片明显发热

立即断电并检查：

- +5 V 与 -5 V 是否接反；
- 电源是否超过 5.5 V；
- OUTA 或 OUTB 是否短路到地或电源；
- 是否使用了 50 Ω终端；
- 芯片方向是否正确；
- 焊接是否存在桥连。

---

## 18. 使用注意事项

1. 独立工作只需 +5 V 和 GND，-5 V 可不接。
2. 模块输出是 0～正电压，不是双极性输出。
3. V-REF 在内部参考模式下是输出端，禁止外部强驱动。
4. OUTA、OUTB 不得互相短接。
5. OUTA、OUTB 不得直接驱动扬声器、电机或 50 Ω负载。
6. 示波器必须使用高阻输入。
7. CS 上电默认保持高电平。
8. SPI 每帧必须连续发送完整16位。
9. DIN、CLK、CS 与模块之间必须共地。
10. 不要在模块未供电时向接口持续输入高电平。
11. 底部标有 NC 的端子不应连接外部信号。
12. 长期使用前，建议对输出进行两点或多点标定。

---

## 19. 推荐初始化顺序

推荐系统软件固定采用以下顺序：

```text
1. 配置GPIO和SPI
2. CS置高，CLK保持低
3. 给DAC模块上电
4. 等待2 ms
5. 发送0xD002，启用内部2.048 V快速模式
6. 发送0x4000，将B和BUFFER清零
7. 发送0xC000，将A清零并保持B为零
8. 根据需要写入目标电压
```

最快验证命令序列：

```text
0xD002    // 启用内部2.048 V参考
0x4800    // OUTB约2.048 V
0xC800    // OUTA约2.048 V
```

测量结果应为：

```text
V-REF ≈ 2.048 V
OUTA  ≈ 2.048 V
OUTB  ≈ 2.048 V
```

---

## 20. 快速参考表

```text
供电：
    +5V、GND
    -5V不需要

SPI：
    Mode 1
    CPOL=0
    CPHA=1
    MSB First
    16 bit
    最大20 MHz
    初次建议1 MHz

内部参考：
    0xD002 = 快速、2.048 V
    0x9002 = 慢速、2.048 V

快速模式写入：
    A输出       = 0xC000 | CODE_A
    B输出       = 0x4000 | CODE_B
    B写BUFFER   = 0x5000 | CODE_B

双通道同步：
    先发0x5000 | CODE_B
    再发0xC000 | CODE_A

2.048 V参考换算：
    CODE ≈ 电压毫伏数
    1.65 V → 1650 → 0x672
    2.50 V → 2500 → 0x9C4
    3.30 V → 3300 → 0xCE4

测量：
    示波器1 MΩ输入
    不使用50 Ω终端
```

---

## 21. 资料依据

本说明书依据以下资料编写：

- 用户提供的 `TLV5638_DAC(1).pdf` 最终原理图；
- 用户提供的 `TLV5638_V1_1` 模块实物照片；
- Texas Instruments《TLV5638 2.7-V to 5.5-V Low-Power Dual 12-Bit DAC With Internal Reference and Power Down》数据手册。
