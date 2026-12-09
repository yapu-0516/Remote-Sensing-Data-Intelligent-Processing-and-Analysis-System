# 遥感数据智能处理与分析系统

一个基于 C++ 的遥感数据课程项目，使用面向对象设计统一管理卫星影像和点云数据，完成基础统计、滤波、遥感指数计算、序列化与多格式导出。项目使用 Visual Studio 2022 构建，影像读写依赖 OpenCV。

> 当前程序是控制台自动化演示，不包含图形界面或交互式菜单。启动后会依次执行四组冒烟测试并自动退出。

## 功能概览

| 模块 | 已实现内容 | 演示入口 |
| --- | --- | --- |
| 数据对象 | 公共 ID、名称、路径、大小、创建时间、元数据、克隆与对象计数 | `DataObject.*` |
| 卫星影像 | 随机/常量影像构造、OpenCV 图像读写、波段与子图访问、均值/标准差、NDVI/NDWI/SAVI、温度、归一化、重采样、高斯滤波、中值滤波 | `SatelliteImage.*`、`Pixel.h` |
| 点云数据 | 点增删与访问、包围盒、平均高度、高差、体素滤波、统计离群点移除、点云合并 | `PointCloudData.*` |
| 数据管理 | 按 ID 去重、分类、查找、过滤、排序、统计和合并 | `DataManager.h` |
| 遥感算法 | NDVI、NDWI、SAVI、EVI、MNDWI、AWEI、K-Means、卷积、熵和直方图工具 | `Algorithms.h` |
| 数据导出 | 点云 TXT、对象元数据 CSV/JSON、批量导出与导出计数 | `DataExporter.h` |

`main.cpp` 当前覆盖影像加载、影像二进制序列化、模拟稀疏点云、模拟稠密点云、体素滤波及批量导出；`DataManager` 和部分遥感算法已实现，但尚未接入默认演示流程。

## 快速开始

### 环境要求

- Windows 10/11 x64
- Visual Studio 2022，安装“使用 C++ 的桌面开发”工作负载
- MSVC v143 工具集
- OpenCV 4.1.1（工程链接名为 `opencv_world4110d`）

工程当前只给 `Debug|x64` 配置了 OpenCV。`Release` 和 `Win32` 平台需要在项目属性中补充相同的包含目录、库目录和依赖项。

### 配置 OpenCV

[遥感数据智能处理与分析系统.vcxproj](遥感数据智能处理与分析系统.vcxproj) 中硬编码了作者本机的 OpenCV 路径：

```text
包含目录：C:\Users\Wangyingpu\Desktop\opencv\build\include
包含目录：C:\Users\Wangyingpu\Desktop\opencv\build\include\opencv2
库目录：  C:\Users\Wangyingpu\Desktop\opencv\build\x64\vc16\lib
依赖项：  opencv_world4110d.lib
```

当前检出环境中没有这个路径。重新编译前请安装匹配的 OpenCV，或根据本机位置修改以下项目属性：

1. `C/C++ > 常规 > 附加包含目录`
2. `链接器 > 常规 > 附加库目录`
3. `链接器 > 输入 > 附加依赖项`

运行时还需要把对应的 `opencv_world4110d.dll` 放到可执行文件目录，或把 OpenCV 的 `bin` 目录加入 `PATH`：

```powershell
Copy-Item `
  -LiteralPath "C:\path\to\opencv\build\x64\vc16\bin\opencv_world4110d.dll" `
  -Destination ".\x64\Debug"
```

### 在 Visual Studio 中构建

1. 打开 [遥感数据智能处理与分析系统.sln](遥感数据智能处理与分析系统.sln)。
2. 选择 `Debug` 和 `x64`。
3. 确认 OpenCV 路径和链接项正确。
4. 执行“生成解决方案”。
5. 将调试工作目录设为项目根目录，确保程序能找到 `Keyframes`、`SparseModel`、`DenseModel` 和 `output`。

也可以从已配置好的 Developer PowerShell 构建：

```powershell
msbuild ".\遥感数据智能处理与分析系统.sln" /p:Configuration=Debug /p:Platform=x64
```

### 运行

从项目根目录启动：

```powershell
.\x64\Debug\遥感数据智能处理与分析系统.exe
```

程序使用相对路径读取示例数据，因此不要直接在 `x64\Debug` 中双击运行；如果必须从其他目录启动，应先同步当前工作目录或调整源码中的固定路径。

## 演示流程

程序按以下顺序运行：

1. **影像测试**：创建随机影像并测试二进制序列化，再读取固定的关键帧 JPEG，输出处理后的副本。
2. **稀疏点云测试**：生成 200 个模拟点，计算包围盒，导出 TXT/CSV，并测试二进制序列化。
3. **稠密点云测试**：生成 5000 个模拟点，统计高度、执行 `0.2` 体素滤波，并导出 CSV/JSON。
4. **导出器测试**：创建影像和点云对象，测试单对象保存、批量导出与导出统计。

关键流程：

```text
JPEG / 模拟数据
      │
      ▼
SatelliteImage / PointCloudData
      │
      ├── 统计、滤波、遥感指数
      ├── .dat 二进制序列化
      └── TXT / CSV / JSON 导出
      │
      ▼
output/、SparseModel/、DenseModel/
```

## 遥感指数

`SatelliteImage` 的 `Pixel<double>` 固定包含五个通道：

| 下标 | 通道 |
| --- | --- |
| 0 | Red |
| 1 | Green |
| 2 | Blue |
| 3 | NIR |
| 4 | Thermal |

主要公式：

```text
NDVI = (NIR - Red) / (NIR + Red)
NDWI = (Green - NIR) / (Green + NIR)
SAVI = (NIR - Red) × (1 + L) / (NIR + Red + L)
Temperature = 273.15 + Thermal × 0.1
```

普通 RGB JPEG 经 `loadImage()` 后只有 3 个波段；NDVI、NDWI、SAVI 和温度接口面向自定义五波段数据，不能直接用于该 RGB 演示影像。

## 项目结构

```text
遥感数据智能处理与分析系统/
├─ 遥感数据智能处理与分析系统.sln       # Visual Studio 解决方案
├─ 遥感数据智能处理与分析系统.vcxproj   # 工程与 OpenCV 配置
├─ main.cpp                             # 四组自动化演示
├─ DataObject.h/.cpp                    # 抽象数据对象与元数据
├─ Pixel.h                              # 五通道像素模板
├─ SatelliteImage.h/.cpp                # 卫星影像模型与处理
├─ PointCloudData.h/.cpp                # 点与点云模型及滤波
├─ DataManager.h                        # 泛型数据管理模板
├─ DataExporter.h                       # 序列化与 CSV/JSON 导出
├─ Algorithms.h                         # 遥感算法与通用算法
├─ Keyframes/                           # 无人机关键帧示例
├─ SparseModel/                         # 稀疏重建示例结果
├─ DenseModel/                          # 稠密重建示例结果
├─ output/                              # 默认演示输出目录
├─ 设计文档.docx / 设计文档.pdf         # 课程设计说明
├─ 类图.png                             # 类关系图
├─ 运行图1.png / 运行图2.png            # 程序运行截图
├─ 大作业设计/                          # 设计汇报 PPT
└─ 2025302132109_王瑛璞_大作业/        # 提交归档副本，不是主编译入口
```

### 类关系

```mermaid
classDiagram
    DataObject <|-- SatelliteImage
    DataObject <|-- PointCloudData
    SatelliteImage *-- Pixel
    DataExporter ..> DataObject
    DataManager ..> DataObject
    Algorithms <.. SatelliteImage
    Algorithms <.. Pixel
```

- `DataObject` 定义统一的显示、克隆、导出、保存和加载接口。
- `SatelliteImage` 以二维 `Pixel<double>` 网格保存影像数据。
- `PointCloudData` 保存 `Point3D` 集合并维护三维包围盒。
- `DataManager<T>` 管理同一类型对象，以对象 ID 去重。
- `DataExporter` 负责对象持久化和统计文件。

## 示例数据与输出

当前目录中的主要数据规模如下：

| 目录 | 内容 | 当前演示是否读取真实内容 |
| --- | --- | --- |
| `Keyframes/` | 两个架次共 193 张 JPEG，约 276 MB | 只读取其中一张固定图片 |
| `SparseModel/` | `sfm_sparse.txt`、`points3D.ply`、`cloud_and_poses.ply` 等 | 否，点云由随机数生成 |
| `DenseModel/` | `scene_dense_mesh.ply` 等，约 104 MB | 否，点云由随机数生成 |
| `output/` | 小型测试影像、处理结果和序列化对象 | 运行后重新生成 |

默认运行会生成或更新：

```text
output/
├─ processed_keyframe.jpg
├─ small_test.dat
├─ sparse_model.dat
├─ dense_model.dat
├─ data_1.csv
├─ data_2.csv
└─ export_stats.txt

SparseModel/
├─ sfm_sparse.txt
├─ data_1.csv
└─ export_stats.txt

DenseModel/
├─ data_1.csv
├─ data_1.json
└─ export_stats.txt
```

批量导出的 `data_N.*` 编号取决于已有 `export_stats.txt` 中的计数，重复运行可能产生不同编号。

## 文件格式

- `.dat`：程序自定义二进制格式，保存尺寸、属性、像素或点坐标。没有版本号和魔数，且包含本机 `int`/`double` 的二进制表示，应在相同平台和编译器下读取。
- 点云 TXT：每行依次为 `x y z intensity classification`。
- 影像 TXT：第一行为 `width height bands`，其后为逐像素通道值。
- CSV/JSON：当前 `DataExporter` 只输出对象的 ID、名称、路径和大小等元数据，不包含完整像素或点坐标。

## 已知限制

- `main.cpp` 没有解析 `SparseModel` 或 `DenseModel` 中的 PLY 文件；所谓稀疏/稠密点云均为随机模拟数据。
- 默认影像路径固定为 `Keyframes/djifly_20260214_112854/1773454567033_00000001.jpg`，更换数据时需修改源码。
- 普通 JPEG 载入路径按三通道彩色影像处理，不是多光谱或高光谱读取器。
- 统计离群点移除为两两距离计算，时间复杂度约为 O(n²)，不适合直接用于大规模点云。
- 工程没有独立单元测试；`main.cpp` 是端到端冒烟演示，失败时主要依赖控制台输出定位。
- 影像对象以逐像素 `Pixel<double>` 网格存于内存，大尺寸高光谱影像会产生较高内存开销。

## 相关链接

- GitHub：https://github.com/yapu-0516/Remote-Sensing-Data-Intelligent-Processing-and-Analysis-System
- Gitee：https://gitee.com/Wang-ying-pu/c-homework

GitHub 仓库使用 Git LFS 保存 JPEG、PNG 和 PLY 示例数据。首次克隆后如媒体文件尚未下载，执行：

```powershell
git lfs install
git lfs pull
```
