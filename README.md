# 听见晴天 · Summer Chime

海风吹起牵牛花纸签，金鱼风铃轻响。视线越过玻璃上的一点阳光，追上海岸线旁的红色电车。

**[下载原版 MP4](https://github.com/SJMAHAHA/summer-chime/raw/refs/heads/main/film/SummerChime.mp4)**　·　[立体声母带](score/SummerChime.wav)　·　[渲染与声音制作说明](docs/RENDER.md)

[![风铃上的金鱼和纸签上的牵牛花，背后是失焦的蓝色海岸](docs/chime.webp)](film/SummerChime.mp4)

**5 秒　/　1920 × 1080　/　60 fps　/　300 帧　/　48 kHz 立体声**

这支单镜头短片由 C++20 程序逐帧绘制。风铃的弧面决定金鱼纹样的变形，纸签随气流弯折。镜头向右移动时，焦点从玻璃转向海面，列车穿过高架桥，车窗依次掠过阳光。远处的云海与小镇使用 AI 生成的背景绘画，波光、飞鸟、列车与前景花叶由程序驱动。

[![阳光从积云间照到海面，红色双节电车驶过桥梁](docs/coast.webp)](film/SummerChime.mp4)

## 仓库内容

| 目录 | 内容 |
| --- | --- |
| [film](film/) | 无水印原片，H.264 画面和 AAC 音轨 |
| [src](src/) | 相机、景深、玻璃风铃、电车、花叶、海鸟与光效 |
| [assets](assets/) | 六张成片贴图、可编辑的 SVG 原画和列车图案生成器 |
| [score](score/) | 立体声 WAV 母带，以及生成音乐、风铃和海岸环境声的 Python 源码 |
| [scripts](scripts/) | 素材转换、编译、分段渲染、合成与校验 |

## 从源码生成

建议先查看[依赖与平台说明](docs/RENDER.md)。从仓库根目录运行以下命令。完整渲染约需 4 GiB 的空余磁盘空间。

```bash
./scripts/build.sh
./scripts/render.sh
./scripts/encode.sh
python3 scripts/verify.py build/SummerChime.mp4
```

输出文件位于 `build/SummerChime.mp4`。封装时默认读取仓库内的 WAV 母带。只想观看或核对成片时，可直接打开 [film/SummerChime.mp4](film/SummerChime.mp4)，或运行 `python3 scripts/verify.py` 校验原始文件。
