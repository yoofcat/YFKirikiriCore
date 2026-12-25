# 许可证源码索引

以下文件位于已校验的固定源码目录；构建和分发时保留各文件的完整授权文本。

- FFTGraph/fftsg.c：Takuya OOURA, 1996–2001，[General Purpose FFT Package](https://www.kurims.kyoto-u.ac.jp/~ooura/fft.html)，取自 krkrz/fftgraph cc73ac6e0e06 的单精度版本，仅引入变换库。授权文本见 App 声明。
- `.`：`LICENSE`, `README.en_US.md`, `README.md`
- `external/FAudio`：`external/FAudio/LICENSE`, `external/FAudio/README`
- `external/SDL`：`external/SDL/LICENSE.txt`, `external/SDL/README-SDL.txt`, `external/SDL/README.md`
- `external/krkrz`：`external/krkrz/LICENSE`, `external/krkrz/README.md`
- `external/meson_toolchains`：`external/meson_toolchains/LICENSE`
- `external/simde`：`external/simde/COPYING`, `external/simde/README.md`
- `external/zlib`：`external/zlib/README`
- `external/krkrz/external/freetype`：`external/krkrz/external/freetype/README`, `external/krkrz/external/freetype/README.git`
- `external/krkrz/external/jxrlib`：`external/krkrz/external/jxrlib/LICENSE`, `external/krkrz/external/jxrlib/README.md`
- `external/krkrz/external/libjpeg-turbo`：`external/krkrz/external/libjpeg-turbo/LICENSE.md`, `external/krkrz/external/libjpeg-turbo/README.ijg`, `external/krkrz/external/libjpeg-turbo/README.md`
- `external/krkrz/external/libogg`：`external/krkrz/external/libogg/COPYING`, `external/krkrz/external/libogg/README`
- `external/krkrz/external/lpng`：`external/krkrz/external/lpng/LICENSE`, `external/krkrz/external/lpng/README`
- `external/krkrz/external/onig`：`external/krkrz/external/onig/COPYING`, `external/krkrz/external/onig/README`, `external/krkrz/external/onig/README.ja`, `external/krkrz/external/onig/README.md`
- `external/krkrz/external/opus`：`external/krkrz/external/opus/COPYING`, `external/krkrz/external/opus/README`
- `external/krkrz/external/opusfile`：`external/krkrz/external/opusfile/COPYING`, `external/krkrz/external/opusfile/README.txt`

- MotionPlayer / E-mote 使用 `Krkr2` 7149e207a12209430f5d44ee7d2307f9e2fba6c7 的 `cpp/plugins/motionplayer`，注册方式参考 krkrw e39711aa 的 `reference/krkr2/cpp/plugins/EmotePlayer.cpp`。两份 Kirikiri LICENSE 相同，全文已随 App 打包在 ThirdPartyNotices.txt 的 MotionPlayer 条目下。
- Blend2D: krkrw e39711aa32556399c1632cac88a9bd2a7264d417 `reference/blend2d`; zlib license in `Licenses/Blend2D.txt`, included in App notices. LayerExDraw native adaptation and source generation use the same fixed commit; Kirikiri licenses remain included.
- TCWF decoder: krkrw e39711aa32556399c1632cac88a9bd2a7264d417 `ports/wutcwf-wasm` native branch, based on Kirikiri 2 `cpp/plugins/wutcwf.cpp`. Included with the Kirikiri notices.
- PSD decoder: krkrw e39711aa32556399c1632cac88a9bd2a7264d417 `ports/psdfile-wasm` and Kirikiri 2 parser sources. Boost 1.85.0 headers are SHA-256 pinned. App notices carry both the Kirikiri attribution and `Licenses/Boost.txt`.
- AlphaMovie: wamsoft/AlphaMovie 0a910880af86800b5c6efa09bc82582ca1c06f2a, T.Imoto. The author's notice refers to the Kirikiri license, which is included in the App notices.
- FFmpeg 8.1.4: revision `b591b1fc0f69af869a2462963b96ef8aeeb456b6`, `COPYING.LGPLv2.1` included in the App notices. The static LGPLv2.1 decoding subset (ASF/WMV, MOV/MP4, MPEG-PS, AVI, Ogg/Theora, Matroska/WebM, H.264/HEVC/MPEG-1/2/4/VP8/VP9/MJPEG and WMA/AAC/MP1-3/Vorbis/Opus/PCM) is configured in `Scripts/build-native-runtime.py`. A distributed binary must be accompanied by the source and a means to relink it with a modified FFmpeg.
- libarchive 3.8.11: revision `03036ffa409a2aa1c5bbad35be2202641a040fda`, BSD distribution notice in `COPYING`. The RAR5 and encrypted ZIP directory test fixtures come from `libarchive/test/test_read_format_rar5_compressed.rar.uu` and `libarchive/test/test_read_format_zip_encryption_header.zip.uu` at that revision.
- liblzma 5.8.4: XZ revision `d3e650e63c110e830fd5391e7f8b45df0b91d3da`, core library under BSD Zero Clause, `COPYING.0BSD`. The App notices include libarchive and liblzma.
- LayerExSave: wamsoft/layerExSave revision `e90b22779826acc20eb50fe4fb03280578e0bf01`, Kirikiri license and LodePNG 20161127 zlib notice in the App.
- Tiled layers: native `MultiImage` and `SliceLayer` scripts adapted from the pinned krkrw runtime revision `e39711aa32556399c1632cac88a9bd2a7264d417`.
- Squirrel 2.2.4: portable Kirikiri bridge from the same pinned krkrw revision, based on krkrz/krkr2 `dec49af97e174d31059c3ccd7efc700ba3c6b788`. Its zlib notice is included in `Licenses/Squirrel.txt` and the App, along with the Kirikiri license.

- KAGParserExb 1.02: Biscrat, archived at sakano/krkr_archives 219902b50d897d31845bf1b88f7d0f884ba68df1; original readme follows Kirikiri license, included in App notices.
- KaichoTrans 0.251: original author archive pinned by SHA256 in runtime lock; permissive original Japanese license preserved in `Licenses/KaichoTrans.txt` and App notices. Only source and documentation entries are extracted; no Windows DLL is built or executed.

- ExtKAGParser 0143: KAICHO, original author source archive pinned SHA256 c379325129ebc8b70f063b7bb650d1c180e89a4b991f43fd66c86962fb9dbc46. Modified BSD/Kirikiri Z license; original source notices retained, original documentation included in App notices.

- Noto Sans CJK JP Regular 2.004: notofonts/noto-cjk `523d033d6cb47f4a80c58a35753646f5c3608a78`, OFL-1.1. Font and license are SHA256-pinned; font is an App resource, license in `Licenses/NotoSansCJK.txt` and App notices.

- KAGParserEx: miahmie/wtnbgo, `b8c211432d5f47b5546bafb7af88e7526ee1d305`; original W.Dee/Kirikiri license and source attribution retained; original readme included in App notices.

- YFTelemetryKit 1.0.0：Yoofcat 专有二进制 Swift Package，授权用于 Yoofcat 应用及相关项目。重新分发或修改须取得 Yoofcat 的书面许可。见 [上游许可证](https://github.com/yoofcat/YFTelemetryKit/blob/1.0.0/LICENSE)。

- LookinServer 1.2.8：仅 Debug 编译服务实现的 Swift Package，固定提交 `e553d1b689d147817dc54ad5c28fcff71e860101`。上游仓库的 `LICENSE` 为 MIT，同一标签的 CocoaPods spec 仍标记 GPL-3.0。App notices 保留仓库的 MIT 声明及内含 PeerTalk 的 MIT 声明。[源码许可证](https://github.com/QMUI/LookinServer/blob/1.2.8/LICENSE) · [CocoaPods 元数据](https://github.com/QMUI/LookinServer/blob/1.2.8/LookinServer.podspec) · [PeerTalk 许可证](https://github.com/rsms/peertalk/blob/c75cd68cf5ba682de355161aa84f9d23b0d4d491/LICENSE.txt)

- SwiftMessages 10.1.0：由 yoofcat 维护的 UIKit 提示库，固定提交 `597c5b7b82b37d75a25d70280538dbffc3599849`。MIT 许可证保存在 `Licenses/SwiftMessages.txt`，并随 App 分发。[依赖仓库](https://github.com/yoofcat/SwiftMessages/tree/10.1.0) · [上游许可证](https://github.com/SwiftKickMobile/SwiftMessages/blob/10.0.2/LICENSE.md)

- Alamofire 5.11.1：游戏资料搜索使用的 Swift HTTP 客户端，固定提交 `3f99050e75bbc6fe71fc323adabb039756680016`。MIT 许可证保存在 `Licenses/Alamofire.txt`，并随 App 分发。[上游许可证](https://github.com/Alamofire/Alamofire/blob/5.11.1/LICENSE)

- Krkr2Compat 的 TJS 入口来自 [吉里吉里 Z 集成版本](https://github.com/krkrz/krkrz_dev/tree/472482fc0bd2f57d95d260e6970e847b3e8cf38d/script) 的 gitlink `c89adf590b79fa7da2c540ccb0a99b0f60c068f5`。合資会社ワムソフト 三上 響。按[集成项目许可](https://github.com/krkrz/krkrz_dev/blob/472482fc0bd2f57d95d260e6970e847b3e8cf38d/LICENSE.md)的三条款声明登记，版权、条件、免责声明同 App 中 external/krkrz/LICENSE。独立脚本仓库没有单列许可，发布前复核该适用范围。仅在构建暂存区修改入口，不包含桌面程序或 DLL。
- TextRender 文字时序使用 [Wamsoft richtext](https://github.com/wamsoft/richtext/tree/f5264691e5cc8f43a08fb30215a9063da59c2b2d) 的 `TimingInfo.hpp` 和 `TimingInfo.cpp`，固定提交 `f5264691e5cc8f43a08fb30215a9063da59c2b2d`。仅原样编译时间计算模块，保留 [MIT 许可](Licenses/richtext-MIT.txt)。
