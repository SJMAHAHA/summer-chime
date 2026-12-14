# 渲染与声音制作说明

[返回《听见晴天》](../README.md)

## 画面如何生成

[主程序](../src/main.cpp) 按时间取样，先绘制天空与海面，再按前后关系叠加海鸟、列车、高架桥、花丛、风铃和近处的水滴。画面按宽高各两倍渲染，降采样后再合成多个曝光时刻，最后写出每通道 16 位的 PPM 文件。

| 帧号（从 0 开始） | 每帧曝光采样次数 | 可以观察的细节 |
| --- | ---: | --- |
| 0–83 | 6 | 玻璃轮廓、金鱼纹样、铃舌摆动和纸签扭转 |
| 84–237 | 4 | 风铃离开画面，焦点移向海湾，列车驶上高架桥 |
| 238–299 | 5 | 车窗反光、前景花瓣和掠过积云的海鸟 |

相机位移、视野和转焦曲线在 [draw.hpp](../src/draw.hpp) 的 `Cam` 中。风铃的悬挂、摆动和玻璃表面在 [bell.hpp](../src/bell.hpp) 中。电车使用沿轨道的局部坐标，速度约为每秒 14 米，见 [rail.hpp](../src/rail.hpp)。[sky.hpp](../src/sky.hpp) 负责海面闪光与镜头虚化，[light.hpp](../src/light.hpp) 负责花瓣、水滴和光晕。

## 准备环境

原片制作环境为 Debian 13、GCC 14、Python 3、Pillow 和 FFmpeg 7.1。渲染器使用 OpenMP 和四个 CPU 线程。编码依赖 FFmpeg 的 libx264、AAC 和 zscale。播放仓库中的 MP4 无需安装开发工具。

在 Debian 13 上可安装以下软件包。

```bash
sudo apt install g++ python3 python3-pil ffmpeg
```

macOS 上可使用 Xcode 命令行工具和 Homebrew 的 `libomp`，编译脚本提供了 Apple Clang 分支。需要另行准备 Python 3、Pillow 和带上述组件的 FFmpeg。macOS 分支尚未实机验证。

```bash
brew install libomp python ffmpeg
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install Pillow
ffmpeg -hide_banner -filters | grep zscale
```

如果最后一行没有输出，请使用启用了 libzimg 的 FFmpeg 构建。也可以用 `CXX` 指定带 OpenMP 支持的 GCC。

## 从一帧开始

以下命令都从仓库根目录执行。首次构建会把 PNG 展开为渲染器读取的 RGB 或 RGBA 数据。修改过源码或 PNG 后，请重新运行构建。

```bash
./scripts/build.sh
./scripts/render.sh 49
```

输出为 `build/frames/r0049.ppm`。传入两个帧号可以渲染闭区间，例如 `./scripts/render.sh 84 100`。脚本会根据帧号选用原片的曝光参数，覆盖该范围内先前生成的帧。

完成整个镜头并封装为 MP4 的命令如下。

```bash
./scripts/render.sh
./scripts/encode.sh
python3 scripts/verify.py build/SummerChime.mp4
```

原版成片、音频和贴图留在各自的素材目录，新生成的内容写入 `build/`。原始帧总计约 3.48 GiB。不同处理器的浮点指令、编译选项与编码器版本都可能带来细微差异。

## 调整贴图

背景海景由 OpenAI 图像生成工具生成。金鱼、纸签纹样和电车外观的 SVG 位于 [assets](../assets/)。使用 Node.js 执行 `node assets/car.js` 会重新写入车头和两侧的 SVG。编辑矢量图后，请先按原尺寸导出同名 PNG，再执行构建。车身文字使用 Noto Sans CJK JP 字体。

| 图片 | 像素尺寸 | 读取方式 |
| --- | --- | --- |
| sea.png | 1672 × 941 | RGB |
| fish.png | 1650 × 1050 | RGBA，保留透明背景 |
| tanzaku.png | 480 × 1616 | RGB |
| side0.png、side1.png | 3320 × 584 | RGB |
| face.png | 560 × 584 | RGB |

## 声音

成片母带为 [SummerChime.wav](../score/SummerChime.wav)，48 kHz、32 位浮点立体声。重做视频时可以直接使用它。

如需从头生成声音，在 Debian 13 上安装以下可选依赖。钢琴音色用 FluidSynth 和 TimGM6mb 渲染，仓库中不包含第三方音色库。原版脚本读取系统提供的 `libfluidsynth.so.3` 和 `/usr/share/sounds/sf2/TimGM6mb.sf2`。

```bash
sudo apt install python3-numpy python3-scipy libfluidsynth3 timgm6mb-soundfont
./scripts/sound.sh
./scripts/encode.sh build/audio/c.wav
```

[weather.py](../score/weather.py) 合成风、雨滴、海鸟和列车的环境声。[alternative.py](../score/alternative.py) 生成钢琴、弦乐与高音层。[lacquer.py](../score/lacquer.py) 用多组频率相近的衰减振荡模拟玻璃风铃的余音，再混合全部声部。最终输出为 `build/audio/c.wav`。

## 校验

`python3 scripts/verify.py` 读取 [SHA256SUMS](../SHA256SUMS)，核对原片、声音母带和六张贴图，再解码检查视频与音频。传入一个 MP4 路径时只检查该视频的格式、时长和可解码性。

如已生成全部 300 帧，可在安装 NumPy 与 SciPy 后运行 `python3 scripts/audit.py`。它将新成片与 PPM 序列及原版母带对照，检查帧时间戳、画面误差、峰值和声音偏移。结果写入 `build/tmp/`。该检查的阈值针对原片设定，改编画面或配乐后需要相应调整。
