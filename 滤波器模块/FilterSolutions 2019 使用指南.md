# FilterSolutions 2019 使用指南

## 面向省赛无源 LC 滤波器模块设计

---

## 1. 先看你当前界面的问题

你截图中已经生成了一个：

> **7 阶 Butterworth 低通滤波器**

但当前参数是：

| 参数   |               当前值 |
| ---- | ----------------: |
| 通带频率 |         **1 GHz** |
| 阻带频率 |         **2 GHz** |
| 通带衰减 |           3.01 dB |
| 阻带衰减 |             40 dB |
| 阻抗   |              50 Ω |
| 拓扑   | Minimum Inductors |
| 阶数   |         软件自动计算为7阶 |

因此，图中的元件值是：

* nH级电感；
* pF级电容。

这不是你准备的1 MHz滤波器，而是**1 GHz低通滤波器**。

你首先要把：

```text
Pass Band Frequency：1 GHz
```

改成：

```text
Pass Band Frequency：1 MHz
```

同时把：

```text
Stop Band Frequency：2 GHz
```

改成：

```text
Stop Band Frequency：2 MHz
```

---

# 2. 界面区域说明

## 2.1 Shape Types：响应类型

左上角的蓝色曲线图标用于选择滤波器响应形式，例如：

* Butterworth：通带最大平坦；
* Chebyshev：允许通带波纹，滚降更快；
* Bessel：相位和群时延较好；
* Elliptic/Cauer：过渡带最陡，但通带、阻带都有波纹。

省赛通用模块优先选择：

> **Butterworth**

选择后，左下角标题应显示：

```text
7th Order Low Pass Butterworth
```

不要只根据图标判断，要看电路图上方的文字是否确实显示`Butterworth`。

---

## 2.2 Band Classes：滤波器类型

顶部紫红色曲线图标用于选择：

* Low Pass：低通；
* High Pass：高通；
* Band Pass：带通；
* Band Stop：带阻。

选择后，中间参数栏标题会发生变化，例如：

```text
Low Pass Requirements
```

或者：

```text
High Pass Requirements
```

---

## 2.3 Implementations：实现方式

顶部中间的实现方式图标中，你当前选择的是：

> **Lumped Filter，集总参数LC滤波器**

这正适合你的LC梯形母板。

其他图标可能对应：

* 分布参数或传输线滤波器；
* 有源运放滤波器；
* 其他特殊实现方式。

对于你目前的1～10 MHz无源模块，使用：

> **Lumped LC**

不要选择微带、传输线或分布参数实现。

---

## 2.4 Update：更新计算

顶部闪电图标就是：

> **Update**

每次修改完参数后，都点击一次Update。

如果修改后电路图没有变化，通常是没有点击Update，或者修改内容没有正确确认。

---

# 3. General Requirements参数说明

你截图左侧为：

| 参数                    | 含义          |
| --------------------- | ----------- |
| Pass Band Attenuation | 通带边缘允许的衰减   |
| Stop Band Attenuation | 阻带需要达到的最小衰减 |
| Impedance             | 源阻抗和负载阻抗    |
| Inductor Q            | 电感品质因数      |
| Capacitor Q           | 电容品质因数      |

---

## 3.1 Pass Band Attenuation

Butterworth低通的截止频率通常定义为−3 dB，因此可以设置：

```text
3.01 dB
```

意思是：

* 在通带边缘频率处；
* 输出功率降低一半；
* 电压幅度约为通带幅度的0.707倍。

例如通带输出为1 V，则截止点输出约为：

```text
1 V × 0.707 ≈ 0.707 V
```

保留截图中的3.01 dB即可。

---

## 3.2 Stop Band Attenuation

你截图中设置为：

```text
40 dB
```

表示在阻带频率处，传输衰减至少达到40 dB。

电压比约为：

```text
10^(-40/20) = 0.01
```

也就是输入1 V时，理想输出不超过约10 mV。

省赛通用设置建议：

| 使用要求   |     阻带衰减 |
| ------ | -------: |
| 普通降噪   | 20～30 dB |
| 通用滤波模块 |    40 dB |
| 强谐波抑制  | 50～60 dB |

第一轮设计用40 dB比较合适。

---

## 3.3 Impedance

对于你的SMA无源LC模块，统一设置：

```text
50 Ohms
```

这里的50 Ω意味着：

* 信号源等效输出阻抗为50 Ω；
* 滤波器输出负载也是50 Ω。

实测时也必须保证50 Ω端接，否则响应会变化。

推荐测试方式：

```text
信号发生器50 Ω输出
→ LC滤波器
→ 示波器50 Ω输入
```

如果示波器没有50 Ω输入档，则在输出端并联一个49.9 Ω终端电阻。

---

## 3.4 Inductor Q和Capacitor Q

你截图中两者均为：

```text
Inf
```

即无限大，表示使用理想无损元件。

第一轮设计可以保留Inf，用于得到理论参数。

第二轮必须改成实际值，例如：

| 参数          |    初步建议值 |
| ----------- | -------: |
| Inductor Q  |    30～50 |
| Capacitor Q | 300～1000 |

最终以实际器件数据手册为准。

有限Q会导致：

* 通带插入损耗增大；
* 截止点发生变化；
* 阻带衰减变差；
* 高阶滤波器性能下降。

---

# 4. Pass Band Frequency和Stop Band Frequency

以设计**1 MHz低通**为例：

| 参数                  |    输入 |
| ------------------- | ----: |
| Pass Band Frequency | 1 MHz |
| Stop Band Frequency | 2 MHz |

软件根据以下要求自动计算阶数：

* 1 MHz处衰减3.01 dB；
* 2 MHz处衰减至少40 dB；
* Butterworth响应；
* 50 Ω系统。

在这些指标下，软件计算出7阶是合理的。

---

## 正确输入单位

建议在Value单元格内直接输入完整单位：

```text
1 MHz
2 MHz
```

不要只输入：

```text
1
2
```

也不要保留原来的GHz单位，否则会继续生成nH和pF级参数。

修改完成后点击：

> **Update**

然后检查电路图标题是否变成：

```text
Pass Band Frequency = 1.000 MHz
```

---

# 5. 自动计算阶数与Force Order

## 5.1 不勾选Force Order

软件根据以下条件自动计算最低阶数：

* 通带频率；
* 阻带频率；
* 通带衰减；
* 阻带衰减；
* 响应类型。

这种方式适合从指标出发设计。

例如：

```text
fp = 1 MHz
fs = 2 MHz
Ap = 3.01 dB
As = 40 dB
```

软件可能自动得到7阶。

---

## 5.2 勾选Force Order

如果你已经决定必须使用：

* 5阶；
* 7阶；
* 9阶；
* 11阶；

就勾选：

```text
Force Order
```

然后在出现的阶数输入位置填写目标阶数。

对于你的省赛模块，推荐：

| 用途      |   建议阶数 |
| ------- | -----: |
| 临时快速配置  |     5阶 |
| 通用成品模块  | **7阶** |
| 过渡带要求很高 |     9阶 |
| 特殊高衰减要求 |    11阶 |

普通预制模块优先7阶，不建议一开始全部做11阶。

---

# 6. Topologies拓扑选项

你截图中有四个选项：

```text
Minimum Inductors
Minimum Capacitors
Singly Terminated at Load
Singly Terminated at Source
```

---

## 6.1 Minimum Inductors

表示尽量减少电感数量。

你截图当前选择的就是这个选项，生成的7阶低通结构为：

```text
对地C
→ 串联L
→ 对地C
→ 串联L
→ 对地C
→ 串联L
→ 对地C
```

元件数量为：

* 3个电感；
* 4个电容。

截图中的电路正是：

```text
C1 - L2 - C3 - L4 - C5 - L6 - C7
```

它以对地电容开始，也以对地电容结束。

### 问题

你的现有LC母板是：

```text
输入 → 串联L1 → 对地C1 → 串联L2 → 对地C2……
```

因此截图中的Minimum Inductors结构**不能直接对应你的PCB开头位置**。

---

## 6.2 Minimum Capacitors

你的PCB应该优先选择：

> **Minimum Capacitors**

7阶低通会得到类似：

```text
串联L
→ 对地C
→ 串联L
→ 对地C
→ 串联L
→ 对地C
→ 串联L
```

元件数量为：

* 4个电感；
* 3个电容。

这正好匹配你的PCB：

```text
L1 → C1 → L2 → C2 → L3 → C3 → L4
```

因此对于你的LC梯形母板：

> **低通选择Minimum Capacitors。**

---

## 6.3 Singly Terminated at Load/Source

这两项表示滤波器只有一侧按照指定阻抗端接。

普通省赛模块暂时不要选择。

你的模块需要同时适配：

* 50 Ω信号源；
* 50 Ω负载；

因此优先使用双端端接的：

* Minimum Inductors；
* Minimum Capacitors。

---

# 7. 设计7阶1 MHz低通：完整操作

## 第一步：选择响应类型

在Shape Types选择：

```text
Butterworth
```

确认左下角标题包含：

```text
Butterworth
```

---

## 第二步：选择滤波器类型

在Band Classes选择：

```text
Low Pass
```

确认参数栏标题为：

```text
Low Pass Requirements
```

---

## 第三步：选择实现方式

在Implementations中选择：

```text
Lumped LC
```

---

## 第四步：输入通用指标

```text
Pass Band Attenuation = 3.01 dB
Stop Band Attenuation = 40 dB
Impedance = 50 Ohms
Inductor Q = Inf
Capacitor Q = Inf
```

---

## 第五步：输入频率指标

```text
Pass Band Frequency = 1 MHz
Stop Band Frequency = 2 MHz
```

---

## 第六步：固定阶数

如果你明确做7阶：

```text
Force Order = 勾选
Order = 7
```

如果不固定阶数，则让软件根据指标自动计算。

---

## 第七步：选择拓扑

选择：

```text
Minimum Capacitors
```

不要继续使用截图中的Minimum Inductors。

---

## 第八步：点击Update

点击顶部闪电图标：

```text
Update
```

---

## 第九步：检查结果

左下角标题应类似：

```text
7th Order Low Pass Butterworth
Pass Band Frequency = 1.000 MHz
```

电路应类似：

```text
50 Ω源
→ 串联L1
→ 对地C2
→ 串联L3
→ 对地C4
→ 串联L5
→ 对地C6
→ 串联L7
→ 50 Ω负载
```

编号不一定与你PCB标号相同，重点看连接顺序。

---

# 8. 1 MHz低通的理论参考值

对于：

* 7阶；
* Butterworth；
* 1 MHz截止频率；
* 50 Ω源和负载；
* 串联电感开头；

理论值应接近：

| 顺序 | 器件  |      理论值 |
| -: | --- | -------: |
|  1 | 串联L |  3.54 μH |
|  2 | 对地C |  3.97 nF |
|  3 | 串联L | 14.34 μH |
|  4 | 对地C |  6.37 nF |
|  5 | 串联L | 14.34 μH |
|  6 | 对地C |  3.97 nF |
|  7 | 串联L |  3.54 μH |

映射到你的PCB：

| PCB位置 |      焊接值 |
| ----- | -------: |
| L1    |  3.54 μH |
| C1    |  3.97 nF |
| L2    | 14.34 μH |
| C2    |  6.37 nF |
| L3    | 14.34 μH |
| C3    |  3.97 nF |
| L4    |  3.54 μH |

后续位置：

* L5～L11：短接；
* C4～C11：不焊。

---

# 9. 标准元件值替换

理论值通常买不到，需要换成标准值。

例如：

|      理论值 |         可选标准值 |
| -------: | ------------: |
|  3.54 μH |        3.6 μH |
| 14.34 μH |   14 μH、15 μH |
|  3.97 nF |        3.9 nF |
|  6.37 nF | 6.2 nF或6.8 nF |

推荐先使用：

```text
L1 = 3.6 μH
C1 = 3.9 nF
L2 = 15 μH
C2 = 6.2 nF
L3 = 15 μH
C3 = 3.9 nF
L4 = 3.6 μH
```

然后在软件中手动替换元件值，再查看实际曲线。

不要只看理想参数曲线。

---

# 10. 电路图区域怎么操作

左下角是实际电路图。

## 显示内容

包括：

* 源电阻；
* 信号源；
* 滤波器元件；
* 负载电阻；
* 每个元件值；
* 元件标号。

例如截图中：

```text
R0 = 50 Ω
R8 = 50 Ω
```

表示源和负载均为50 Ω。

---

## 常用按钮

| 按钮       | 用途              |
| -------- | --------------- |
| Print    | 打印电路图           |
| Copy     | 复制电路图           |
| Annotate | 添加标注            |
| NetList  | 查看或导出网表         |
| MCarlo   | Monte Carlo容差分析 |
| Export   | 导出数据或电路         |

建议每个模块至少保存：

* 电路图截图；
* 元件表；
* 幅频曲线；
* 网表；
* 实测结果。

---

# 11. 右侧S参数曲线怎么看

右侧显示：

```text
Lumped Filter S Parameters
```

主要有两条曲线：

* 黄色：S21/S12；
* 绿色：S11/S22。

---

## 11.1 S21：传输响应

S21表示从输入到输出传输了多少信号。

对于低通：

* 低频处接近0 dB；
* 截止频率处约−3 dB；
* 高频进入阻带后快速下降。

你最需要关注的是黄色S21曲线。

---

## 11.2 S11：输入反射

S11表示输入端匹配情况。

数值越负，匹配越好，例如：

* −10 dB：一般；
* −15 dB：较好；
* −20 dB以下：很好。

在滤波器通带内，希望S11尽量低；进入阻带后，能量可能被反射，因此S11升高属于正常现象。

---

## 11.3 dB选项

勾选：

```text
dB
```

表示使用分贝显示。

对于滤波器幅频响应，应保持dB勾选。

---

## 11.4 S12/S21和S11/S22

勾选：

```text
S12/S21
```

显示传输曲线。

勾选：

```text
S11/S22
```

显示反射曲线。

初期分析可以同时显示；查看衰减时也可以暂时取消S11/S22，只留下S21，使曲线更清楚。

---

# 12. 设置曲线显示范围

你截图右上角为：

```text
Min Freq = 500 MHz
Max Freq = 4 GHz
```

这是因为当前设计是1 GHz低通。

对于1 MHz低通，建议修改为：

```text
Min Freq = 100 kHz
Max Freq = 10 MHz
```

或者：

```text
Min Freq = 10 kHz
Max Freq = 20 MHz
```

如果勾选：

```text
Automate Min/Max
```

软件会自动选择显示范围。

初期建议保持自动；需要导出统一曲线时，再取消自动并手动设置。

---

# 13. 有限Q设计

理想设计完成后，将：

```text
Inductor Q = Inf
Capacitor Q = Inf
```

修改成实际值，例如：

```text
Inductor Q = 40
Capacitor Q = 500
```

点击Update。

重点观察：

* 通带损耗；
* 截止点是否移动；
* 阻带是否变差；
* 是否出现通带峰化。

如果通带损耗过大，可以：

1. 选择Q值更高的电感；
2. 降低滤波器阶数；
3. 使用更合适封装；
4. 缩短PCB走线；
5. 换用稍低的截止频率；
6. 对实测参数进行微调。

---

# 14. Monte Carlo容差分析

点击左下方：

```text
MCarlo
```

用于观察元件误差对滤波器响应的影响。

建议设置：

| 元件   |      容差 |
| ---- | ------: |
| 电感   |     ±5% |
| 电容   | ±2%或±5% |
| 终端电阻 |     ±1% |
| 仿真次数 | 100～500 |

重点观察：

* 截止频率变化范围；
* 通带波纹；
* 最差阻带衰减；
* 是否出现明显峰值。

高阶LC滤波器对元件误差很敏感，因此不能只看一条理想曲线。

---

# 15. 设计5 MHz和10 MHz低通

完成1 MHz工程后，复制工程并修改频率。

## 5 MHz低通

```text
Pass Band Frequency = 5 MHz
Stop Band Frequency = 10 MHz
Order = 7
Impedance = 50 Ohms
Topology = Minimum Capacitors
```

理论值约为1 MHz设计的五分之一：

| 器件    |     大致值 |
| ----- | ------: |
| L1、L4 |  708 nH |
| L2、L3 | 2.87 μH |
| C1、C3 |  794 pF |
| C2    | 1.27 nF |

---

## 10 MHz低通

```text
Pass Band Frequency = 10 MHz
Stop Band Frequency = 20 MHz
Order = 7
Impedance = 50 Ohms
Topology = Minimum Capacitors
```

理论值约为：

| 器件    |     大致值 |
| ----- | ------: |
| L1、L4 |  354 nH |
| L2、L3 | 1.43 μH |
| C1、C3 |  397 pF |
| C2    |  637 pF |

最终以FilterSolutions生成结果和标准值替换后的仿真为准。

---

# 16. 设计高通滤波器

以7阶1 MHz高通为例。

## 参数设置

```text
Shape Type = Butterworth
Band Class = High Pass
Implementation = Lumped
Pass Band Frequency = 1 MHz
Stop Band Frequency = 500 kHz
Pass Band Attenuation = 3.01 dB
Stop Band Attenuation = 40 dB
Impedance = 50 Ohms
Force Order = 7
```

高通中：

* 通带频率必须高于阻带频率；
* 例如500 kHz是阻带；
* 1 MHz是截止/通带边缘。

---

## 拓扑选择

为了匹配你的PCB，应选择能生成：

```text
串联C
→ 对地L
→ 串联C
→ 对地L
→ 串联C
→ 对地L
→ 串联C
```

通常优先选择：

```text
Minimum Inductors
```

因为这种结构包含：

* 4个串联电容；
* 3个对地电感。

映射到你的PCB：

| PCB丝印位置 | 实际焊接器件 |
| ------- | ------ |
| L1位置    | 串联电容   |
| C1位置    | 对地电感   |
| L2位置    | 串联电容   |
| C2位置    | 对地电感   |
| L3位置    | 串联电容   |
| C3位置    | 对地电感   |
| L4位置    | 串联电容   |

注意：高通时PCB丝印名称与实际器件类型相反。

---

# 17. 带通滤波器设计

软件本身可以直接选择：

```text
Band Pass
```

然后输入：

* 下截止频率；
* 上截止频率；
* 阻带指标。

但是标准LC带通通常会生成：

* 串联LC谐振支路；
* 并联LC谐振支路。

一个滤波单元可能需要两个元件，而你的母板每个位置只容纳一个主要元件。

因此，不建议把软件直接生成的标准带通硬塞进当前PCB。

更适合你的方法是：

```text
高通板 → 低通板
```

例如：

| 带通范围     | 组合               |
| -------- | ---------------- |
| 1～5 MHz  | 1 MHz高通＋5 MHz低通  |
| 1～10 MHz | 1 MHz高通＋10 MHz低通 |
| 5～10 MHz | 5 MHz高通＋10 MHz低通 |

级联后必须重新测整体曲线。

---

# 18. 带阻滤波器设计

软件可以选择：

```text
Band Stop
```

但标准LC带阻同样会使用复杂的串并联谐振支路，通常不能直接对应你的低通母板。

因此带阻建议：

* 单独设计陷波PCB；
* 或设计可插拔串联LC对地支路；
* 不要强行使用现有单元件梯形板。

FilterSolutions仍然可以用来计算：

* 陷波中心频率；
* 带阻带宽；
* 串联或并联谐振参数；
* 理想S21响应。

---

# 19. 导出和保存

每完成一个滤波器，至少保存以下内容：

```text
LPF_1MHz_7th_50R/
├── FilterSolutions工程文件
├── 理想电路图.png
├── 标准元件电路图.png
├── 理想S21曲线.png
├── 有限Q曲线.png
├── MonteCarlo曲线.png
├── 元件清单.md
└── 实测结果.md
```

通过左下角：

* Copy；
* Print；
* NetList；
* Export；

完成电路图、数据和网表导出。

---

# 20. 每块滤波器的记录模板

```markdown
# 滤波器模块记录

## 基本信息

- 编号：
- 类型：LPF / HPF / BPF / BSF
- 响应：Butterworth
- 阶数：
- 截止频率：
- 源阻抗：50 Ω
- 负载阻抗：50 Ω
- PCB版本：

## 元件参数

| PCB位置 | 理论值 | 实际安装值 | LCR实测值 |
|---|---:|---:|---:|
| L1 |  |  |  |
| C1 |  |  |  |
| L2 |  |  |  |
| C2 |  |  |  |

## 仿真结果

- 通带插入损耗：
- 实际−3 dB频率：
- 阻带衰减：
- 最大通带波纹：
- Inductor Q：
- Capacitor Q：

## 实测条件

- 信号源阻抗：50 Ω
- 示波器输入：50 Ω
- 输入幅值：
- 输入波形：
- 扫频范围：

## 实测结果

- 通带增益：
- −3 dB频率：
- 2倍截止频率衰减：
- 5倍截止频率衰减：
- 10倍截止频率衰减：
- 最大输入幅度：
```

---

# 21. 常见错误

## 错误1：把MHz输入成GHz

你当前截图就是这个问题。

必须检查标题显示：

```text
1.000 MHz
```

而不是：

```text
1.000 GHz
```

---

## 错误2：拓扑与PCB不匹配

你的PCB低通需要：

```text
串联L开始
```

所以低通选择：

```text
Minimum Capacitors
```

你截图中的Minimum Inductors是：

```text
对地C开始
```

不能直接按照原PCB顺序装配。

---

## 错误3：把所有L、C位置都焊满

7阶滤波器只需要7个储能元件。

你的板虽然有很多预留位置，但不能全部焊满后仍称为7阶。

---

## 错误4：只使用理想Q值

`Inf`只能用于理论设计。

实物设计必须测试：

```text
Inductor Q = 30～50
Capacitor Q = 300～1000
```

---

## 错误5：实测时没有50 Ω负载

50 Ω设计必须在50 Ω条件下测试。

使用示波器1 MΩ输入时，截止频率和通带响应都会发生变化。

---

## 错误6：直接使用理论非标准值

软件生成的值需要：

1. 换成可采购的标准值；
2. 重新仿真；
3. 使用LCR表筛选；
4. 焊接后扫频；
5. 根据实测微调。

---

# 22. 你当前界面的下一步

按照截图，现在立即修改：

```text
Pass Band Frequency：1 GHz → 1 MHz
Stop Band Frequency：2 GHz → 2 MHz
Topology：Minimum Inductors → Minimum Capacitors
```

保留：

```text
Pass Band Attenuation = 3.01 dB
Stop Band Attenuation = 40 dB
Impedance = 50 Ohms
Inductor Q = Inf
Capacitor Q = Inf
```

勾选：

```text
Force Order
```

输入：

```text
Order = 7
```

然后点击顶部：

```text
Update
```

正确电路应变成：

```text
50 Ω
→ L
→ C接地
→ L
→ C接地
→ L
→ C接地
→ L
→ 50 Ω
```

并且元件量级应从截图中的：

```text
nH、pF
```

变为大约：

```text
μH、nF
```

这才是适合你1 MHz无源LC模块的设计结果。
