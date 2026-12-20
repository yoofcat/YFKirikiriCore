# YFKirikiriCore

YFKirikiriCore packages the KRPlayer native Kirikiri runtime as a Swift Package binary target.

The package contains an arm64 iOS device slice and an arm64 iOS Simulator slice. The binary is a static library with the public native headers consumed by KRPlayer's Objective-C++ bridge.

## Usage

Add this repository as a Swift Package dependency and add the YFKirikiriCore product to the application target.

Example dependency URL: https://github.com/yoofcat/YFKirikiriCore.git

The package currently provides the native link product. KRPlayer keeps its host bridge and host-side Objective-C++ sources in the application target.

## Build provenance

The binary is produced from the locked native runtime sources and patches in KRPlayer. The exact source revisions and license index are included in THIRD_PARTY_LICENSE_INDEX.md and ThirdPartyNotices.txt.

This repository contains a prebuilt binary package. Rebuilding or updating it must preserve the corresponding source and license obligations, including the FFmpeg LGPLv2.1 requirements.

The font baseline fix in this build comes from [KRPlayer commit 287affe](https://github.com/fishercat-studio/krplayer/commit/287affe7a540cee4f317748e1a239c375976959d). Rebuild both slices with `python3 Scripts/build-native-runtime.py --sdks both` in that checkout.

The windowEx monitor enumeration fix in this build comes from [KRPlayer commit 269e3ee](https://github.com/yoofcat/krplayer/commit/269e3ee3a46122cc880273962da251874f3962cd). Both slices were rebuilt from that checkout with the locked sources.

FIS-176 aligns fftgraph with the original spectrum and peak behavior, corrects its invalidation rectangle and uses TVPFillMask for layerExBTOA. Both slices are built with `python3 Scripts/build-native-runtime.py --sdks both` from [KRPlayer 3b82cbb](https://github.com/fishercat-studio/krplayer/commit/3b82cbbdf619d832c59332a110a1bc0c99eea469).
