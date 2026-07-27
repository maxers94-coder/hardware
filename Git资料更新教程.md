# Git 资料更新教程

本文档用于记录本资料库后续新增、修改和上传硬件资料的常用流程。仓库路径：

```powershell
D:\电赛资料\模块
```

GitHub 仓库：

```text
https://github.com/maxers94-coder/hardware
```

## 一、日常更新流程

每次新增或修改资料后，按下面步骤上传。

### 1. 进入资料库目录

```powershell
cd D:\电赛资料\模块
```

### 2. 查看当前变化

```powershell
git status
```

常见状态含义：

| 状态 | 含义 |
|---|---|
| `untracked files` | 新增文件，还没有加入 Git |
| `modified` | 已跟踪文件被修改 |
| `deleted` | 已跟踪文件被删除 |
| `nothing to commit` | 当前没有需要提交的变化 |

### 3. 添加要上传的文件

上传全部变化：

```powershell
git add -A
```

只上传某个文件或目录：

```powershell
git add README.md
git add ADC模块
git add 运算模块\比较器
```

### 4. 提交到本地 Git

```powershell
git commit -m "Update hardware materials"
```

建议提交信息写清楚改了什么，例如：

```powershell
git commit -m "Add TLV3501 comparator materials"
git commit -m "Update ADC module index"
git commit -m "Refresh search site"
```

### 5. 上传到 GitHub

```powershell
git push
```

上传完成后，可在 GitHub 仓库中刷新页面查看。

## 二、推荐资料整理方式

新增模块时，建议按下面顺序整理。

### 1. 放入对应分类目录

| 模块类型 | 推荐目录 |
|---|---|
| ADC | `ADC模块` |
| DAC / DDS / 信号源 | `DAC模块` |
| 普通运放 / 缓冲 / 放大 | `普通运放模块` |
| 仪表放大 / 差分 / VGA / PGA | `专用运放模块` |
| RMS / 幅相 / 阻抗 / 采样保持 / 衰减器 | `信号处理模块` |
| 滤波器 | `滤波器模块` |
| 电源 / 基准 / LDO / PD | `电源模块` |
| 继电器 / 切换 | `继电器模块` |
| 比较器 / 加法器 / 乘法器 | `运算模块` |

### 2. 更新检索文件

如果新增了模块，建议同步更新对应的检索文件，例如：

```text
ADC模块\ADC模块检索文件.md
DAC模块\DAC模块检索文件.md
运算模块\运算模块检索文件.md
```

检索文件里至少补充：

- 模块编号
- 核心器件
- 模块类型
- 关键参数
- 当前状态
- 推荐用途
- 检索关键词
- GitHub 资料目录

### 3. 更新网页检索

如果希望 `index.html` 里的检索结果也包含新模块，需要重新生成 `index.html`。

最简单的做法是让 Codex 帮你刷新：

```text
帮我根据最新检索文件重新生成 index.html，并推送到 GitHub
```

## 三、常用命令速查

查看远程仓库：

```powershell
git remote -v
```

查看最近提交：

```powershell
git log --oneline -5
```

查看还没提交的变化：

```powershell
git status --short
```

查看某个文件改了什么：

```powershell
git diff README.md
```

取消暂存某个文件：

```powershell
git restore --staged 文件名
```

只提交某个文件：

```powershell
git add 文件名
git commit -m "说明这次改动"
git push
```

## 四、注意事项

### 1. 单文件大小限制

GitHub 普通 Git 仓库不允许上传超过 100 MB 的单个文件。上传前可以检查大文件：

```powershell
Get-ChildItem -Recurse -File | Where-Object { $_.Length -gt 100MB } | Select-Object FullName,Length
```

如果发现超过 100 MB 的文件，可以考虑：

- 压缩并拆分
- 删除重复资料
- 使用 Git LFS
- 只保留下载链接或说明文档

### 2. 不建议上传的文件

以下文件通常不建议上传：

```text
~$*
*.tmp
Thumbs.db
Desktop.ini
```

仓库里的 `.gitignore` 已经忽略了这些常见临时文件。

### 3. 上传前先看一眼状态

每次 `git add -A` 前，建议先执行：

```powershell
git status --short
```

确认没有把临时文件、重复解压目录或不想公开的文件一起上传。

### 4. 公开仓库注意版权和隐私

当前仓库是公开仓库。上传前请确认资料可以公开，尤其是：

- 商家资料包
- 学校或实验室内部资料
- 个人账号、订单、联系方式
- 含序列号或授权信息的软件资料

## 五、一次完整示例

假设新增了一个 TLV3501 比较器资料包：

```powershell
cd D:\电赛资料\模块
git status --short
git add 运算模块\比较器
git commit -m "Add TLV3501 comparator materials"
git push
```

如果同时更新了检索文件和网页：

```powershell
git add 运算模块\比较器 运算模块\运算模块检索文件.md index.html
git commit -m "Update TLV3501 comparator index"
git push
```

## 六、最省心的方式

后续如果不想手动操作，可以直接对 Codex 说：

```text
帮我把新增资料提交并上传到 GitHub
```

如果还改了检索文件，可以说：

```text
帮我更新检索网页，然后提交并推送
```

Codex 会先检查文件变化，再提交和推送。
