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
