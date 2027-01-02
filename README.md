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

The WaveSoundBuffer callback fix comes from [KRPlayer commit 3fabd0a](https://github.com/yoofcat/krplayer/commit/3fabd0a9da1d093655002c159126956eddf13f83).
Both slices include the Layer construction fix from FIS-172. Use the combined
[KRPlayer sources](https://github.com/yoofcat/krplayer/commit/85833e7ca6312410ad1e9ef55300ded4347e142e) and rebuild with
`python3 Scripts/build-native-runtime.py --sdks both` and copy the updated
`QueueSoundBufferImpl.h`, `SoundDecodeThread.h`, `SoundEventThread.h` and
`SoundPlayer.h` from `Build/Native/Source/external/krkrz/sound` into each slice's Headers directory.

The AlphaMovie subclass binding update comes from [KRPlayer 37268be](https://github.com/yoofcat/krplayer/commit/37268be03ab5a82306c5ac2e1d510e5998bcd3af).
Both arm64 archives were updated incrementally from 5d37ad9 using the Release
CMake target for AlphaMovieModule.cpp. All other archive members are unchanged.
To rebuild from source, run `python3 Scripts/build-native-runtime.py --sdks both`
at that commit.

The Motion D3D alpha composition and TVPGL span blending update comes from
[KRPlayer 64b4abc](https://github.com/yoofcat/krplayer/commit/64b4abc069dea963033a434966bbeb76093c3855).
Both arm64 archives include the AlphaMovie subclass binding update. Rebuild
with `python3 Scripts/build-native-runtime.py --sdks both` at that commit.

The FIS-188 game font lookup and fallback changes come from
[KRPlayer feea767](https://github.com/yoofcat/krplayer/commit/feea7676be03f3c49336a47b09d390afce329b18).
Both arm64 slices were built incrementally from 2f03bb3 with the Release CMake
flags for FontSystem, FreeType, FreeTypeFontRasterizer, LayerBitmapImpl and
SDLApplication. All other archive members were verified byte-for-byte. To rebuild
from that source, run `python3 Scripts/build-native-runtime.py --sdks both` and
include the updated FreeTypeFontRasterizer.h in both slices.

FIS-192 adds the host callback `kr_host_after_startup` on normal startup
script completion. Both arm64 slices retain the font changes from ad58124
and replace only `ScriptMgnIntf.cpp.o` with the corresponding object from
c2af1fc, built from the [KRPlayer startup patch](https://github.com/yoofcat/krplayer/commit/b9a9902392e6642f5af72dcdbf3e4435f80a0daa).
Use the matching host bridge. For a full rebuild run
`python3 Scripts/build-native-runtime.py --sdks both` on the combined
[KRPlayer PR 133](https://github.com/yoofcat/krplayer/pull/133) sources.

FIS-138 adds PackinOne's nested slice loader while retaining the standalone
API. Both arm64 archives use the Release LayerTiles.cpp.o built from
[KRPlayer a11e0ec](https://github.com/yoofcat/krplayer/commit/a11e0ec2f0b3330e51bf06b3509d8569ed0a9d90).
All other object members match b8286d5 byte for byte. To rebuild both slices
from the linked source run `python3 Scripts/build-native-runtime.py --sdks both`.

FIS-176 aligns fftgraph with the original spectrum and peak behavior, corrects
its invalidation rectangle and uses TVPFillMask for layerExBTOA. Both arm64
archives were rebuilt from the combined [KRPlayer 436fffd](https://github.com/yoofcat/krplayer/commit/436fffd98165bca86325764c503bd527bf7788b6)
with `python3 Scripts/build-native-runtime.py --sdks both`.

FIS-198 restores ordinary mobile Window dimensions when the BGRA host
bypasses the SDL renderer. Both arm64 archives replace only
`SDLApplication.cpp.o` from the Release target built with Xcode 27.3 from
[KRPlayer e19db1c](https://github.com/yoofcat/krplayer/commit/e19db1c49e43c0656582ff9ef7326fb54b483ccd).
All other object members match 01a30a9 byte for byte. For a full rebuild,
run `python3 Scripts/build-native-runtime.py --sdks both` at KRPlayer 7eb4b96648893b5d9fc9bc53ab1849b018e54c10.

FIS-203 recovers terminal XP3 info capacities using the enclosing File and
a complete UTF-16 name. Both arm64 archives replace only
`XP3Archive.cpp.o` from the Xcode 27.3 Release target built from
[KRPlayer ea3813f](https://github.com/yoofcat/krplayer/commit/ea3813f3bb71a3d7eaa47a6d32bbffb2ec2d4126).
All other object members match 6cdafe2 byte for byte. For a full rebuild
run `python3 Scripts/build-native-runtime.py --sdks both` at that commit.

FIS-197 shares XP3 validation between the engine and a read-only file
descriptor probe. Both arm64 archives replace XP3Archive.cpp.o and ship the
corresponding patched header. Rebuild with python3 Scripts/build-native-runtime.py
--sdks both from [KRPlayer a1d7b5e92566becdb1c7266ae3d67007d3138b10](https://github.com/yoofcat/krplayer/commit/a1d7b5e92566becdb1c7266ae3d67007d3138b10).

FIS-209 routes image loads, including worker loads, by signature and enables
24-bit RGB and 32-bit RGBA JPEG XR. Both arm64 archives replace only
GraphicsLoaderIntf.cpp.o, GraphicsLoadThread.cpp.o, LoadPNG.cpp.o and
LoadJXR.cpp.o using Xcode 27.3 Release flags. All other object members match
16eaec1 byte for byte. Rebuild both slices with
`python3 Scripts/build-native-runtime.py --sdks both` at
[KRPlayer 2cdf43ba7fe22b8451244198d254d5e374bac0a7](https://github.com/yoofcat/krplayer/commit/2cdf43ba7fe22b8451244198d254d5e374bac0a7).
The host must supply kr_host_decode_picture and kr_host_picture_header.

GraphicLoadTypes.h exports the callback types and load mode from the
first marked interface section of external/krkrz/visual/GraphicsLoaderIntf.h.
This keeps SDL storage internals out of Objective-C++ host builds.

FIS-199 defers releasing removed member values in `tTJSCustomObject::DeleteByName`
until the symbol slot is cleared and `Count` is decremented, preventing reentrant
finalizers from crashing in `TJS_strcmp` or corrupting the hash table. Both arm64
archives were rebuilt from [KRPlayer eb8d9c4](https://github.com/yoofcat/krplayer/commit/eb8d9c4)
with `python3 Scripts/build-native-runtime.py --sdks both`.

FIS-213 updates WindowExModule, EventImpl, SDLApplication and WindowImpl in both arm64 archives. Rebuild from [KRPlayer f54ecbdd544adc355a547c007afe27f9857808f4](https://github.com/fishercat-studio/krplayer/commit/f54ecbdd544adc355a547c007afe27f9857808f4) with `python3 Scripts/build-native-runtime.py --sdks both`.

FIS-213 activation epoch guard prevents superseded outer `kr_windowex_host_active` calls from delivering stale `Window.onDeactivate` / `System.onDeactivate` notifications after a nested foreground transition inside `System.breathe()`. Both arm64 archives were rebuilt with `python3 Scripts/build-native-runtime.py --sdks both`.

For FIS-217, both LayerIntf.h exports come from the patched krkrz tree in [KRPlayer 9674d5d](https://github.com/yoofcat/krplayer/tree/9674d5d). The static libraries are unchanged. Run KRPlayer's `Scripts/sync_layer_header.py` against this XCFramework when publishing either slice.

FIS-216 bounds Motion tree expansion, updates game font handling and preserves
Wave playback state across pause and seek. Rebuild both archives from
[KRPlayer 3fb8d1207863a097bfb3347d13b214083e6ad9b7](https://github.com/yoofcat/krplayer/commit/3fb8d1207863a097bfb3347d13b214083e6ad9b7)
with `python3 Scripts/build-native-runtime.py --sdks both --offline` using the
locked source cache. Verify both exports with
`python3 Scripts/sync_layer_header.py <path-to-YFKirikiriCore.xcframework>`.

Ordinary Motion sub-players now consume the current progress delta when the parent is stopped. Both arm64 archives were rebuilt from [KRPlayer d15b1aab4f1e651482863581794b67e8ffc75b77](https://github.com/fishercat-studio/krplayer/commit/d15b1aab4f1e651482863581794b67e8ffc75b77) with `python3 Scripts/build-native-runtime.py --sdks both --offline`. Both LayerIntf.h exports were verified with `python3 Scripts/sync_layer_header.py`.

FIS-106 adds the post-mix audio callback in both arm64 archives. The host must supply `kr_host_output_mix`. Rebuild with `python3 Scripts/build-native-runtime.py --sdks both --offline` from [KRPlayer 914770dc1fe265f2e70000c283c75ce978eca7c9](https://github.com/yoofcat/krplayer/commit/914770dc1fe265f2e70000c283c75ce978eca7c9).

Both Motion queue dispatch slices and MotionBatch.h come from [KRPlayer 81a80fd5](https://github.com/yoofcat/krplayer/commit/81a80fd5f8e3ac7e446cd84efea5721ef4ddf752). Rebuild with `python3 Scripts/build-native-runtime.py --sdks both` and install ThirdParty/RuntimeExtras/Motion/motion-support/MotionBatch.h in both Headers directories.

The mesh transform cache and completed canvas exchange come from [KRPlayer c47b8569](https://github.com/yoofcat/krplayer/commit/c47b85690da01c05a913abecc5dd19b4cb5cec70). Rebuild with `python3 Scripts/build-native-runtime.py --sdks both` and install ThirdParty/RuntimeExtras/Motion/motion-support/MotionBatch.h in both Headers directories.

The optional window presentation sink and corresponding ABI come from [KRPlayer 3ad47f02](https://github.com/yoofcat/krplayer/commit/3ad47f0258a213776bce108da9dedadc7799639a). Rebuild with `python3 Scripts/build-native-runtime.py --sdks both` and install ThirdParty/RuntimeExtras/Motion/motion-support/MotionBatch.h in both Headers directories.

The unrounded cell derivatives and corresponding ABI come from [KRPlayer 64803250](https://github.com/yoofcat/krplayer/commit/6480325067ef6235bd5c4a99cd7fb503ad647102). Rebuild with `python3 Scripts/build-native-runtime.py --sdks both` and install ThirdParty/RuntimeExtras/Motion/motion-support/MotionBatch.h in both Headers directories.

The Motion layer ID allocator fix comes from [KRPlayer 4265357e](https://github.com/yoofcat/krplayer/commit/4265357e45c3ef4a8330659ffbf7342afd9235e3).
Rebuild both arm64 libraries with `python3 Scripts/build-native-runtime.py --sdks both` at that revision. The public headers and ABI are unchanged.

TextRender now restores the default font size on `%;` while keeping other styles.
Build [KRPlayer 5891a456](https://github.com/yoofcat/krplayer/commit/5891a456f31490e96656d040cb90e2c28efd7f4a)
with `python3 Scripts/build-native-runtime.py --sdks both --offline`. For each
arm64 slice, replace only `TextRenderModule.cpp.o` in the existing archive
with the corresponding built object using `ar -r`.

PackinOne delegates bare names to krkrz and drops a missing registered image suffix only when the remaining name allows native extension lookup. Build [KRPlayer 37aa8fc5](https://github.com/yoofcat/krplayer/commit/37aa8fc53fe4317316f861612133aedf4b98bd8a) with `python3 Scripts/build-native-runtime.py --sdks both --offline`. For each arm64 slice replace only `LayerTiles.cpp.o` in the archive at `4801cc9` using `ar -r`. Verify both Layer headers with `python3 Scripts/sync_layer_header.py`.

Both arm64 archives restore weak PSB parent links, remove the Motion source cache self-reference, balance loaded bytecode ownership and invalidate remaining script instances at embedded shutdown. Rebuild with `python3 Scripts/build-native-runtime.py --sdks both` from [KRPlayer 29a3474c](https://github.com/yoofcat/krplayer/commit/29a3474c94ce0f788b36b215e75bd80c570e827e). Public headers and ABI are unchanged.

FIS-154 adds inline translation to KAGParser and KAGParserEx. Both arm64 archives were rebuilt from [KRPlayer 5238cd83](https://github.com/yoofcat/krplayer/commit/5238cd83bb92b7a5d1b6062696d6366937b5f161) with `python3 Scripts/build-native-runtime.py --sdks both --offline`, including the Motion and TJS session lifetime fixes. The source lock matches that checkout.

Both arm64 archives release cached WaveFlags and ncbind property accessors. Rebuild with `python3 Scripts/build-native-runtime.py --sdks both --offline` from [KRPlayer d3a2371c](https://github.com/yoofcat/krplayer/commit/d3a2371cc9a491683d11fc6c2fcaa3810861906f). Public headers and ABI are unchanged.

The TextRender timing, layout and callback changes use [KRPlayer 81d27dca](https://github.com/fishercat-studio/krplayer/commit/81d27dca070bd2ce96aaa72a8bd6414658c6512d). Rebuild both arm64 archives with `python3 Scripts/build-native-runtime.py --sdks both --offline` and verify the Layer headers with `python3 Scripts/sync_layer_header.py`. The exported headers are unchanged.

The multitrack queue update uses [KRPlayer d8144f38](https://github.com/yoofcat/krplayer/commit/d8144f38b96df66f66e49f2751cd85491f622454). Both arm64 slices retain the TextRender changes in 8887c32. Only QueueSoundBufferImpl.cpp.o and the exported SoundSamples.h change in each slice. To rebuild, run `python3 Scripts/build-native-runtime.py --sdks both --offline` from that checkout and export `Build/Native/Source/external/krkrz/sound/SoundSamples.h` to both Headers directories. The host must provide the C++ function `tjs_uint kr_host_wave_buffer_frames(const tTVPWaveDecoder *, tjs_uint)`. Upgrade the host and package together. The decoder vtables, source lock and licenses are unchanged.

### FIS-216 combined runtime

Use [KRPlayer 48185b5d](https://github.com/yoofcat/krplayer/commit/48185b5d6b739416bb2ea906d5d0227a145ce901) and `python3 Scripts/build-native-runtime.py --sdks both` to rebuild from the locked sources. Both arm64 slices retain TextRender and the audio queue hook. They also preserve pending main-window frames across modal windows, deliver WindowEx visibility callbacks, and discard stale asynchronous bitmap completions during shutdown.

The distributed archives combine the four window objects from a2628be, QueueSoundBufferImpl.cpp.o and SoundSamples.h from 8b32f0a, and GraphicsLoadThread.cpp.o from 697e560. The remaining object groups match 8887c32. The host must implement kr_host_wave_buffer_frames.

### Hosted window routing

[KRPlayer a75b79d0](https://github.com/yoofcat/krplayer/commit/a75b79d0d5244f7a8d756e8a2e1f46fae66d8bec) contains the locked sources, ordered patches and corresponding bridge. Secondary windows start hidden. The single canvas follows the drawable foreground, while focus and keyboard interception determine key delivery. The bridge uses the private functions `krkrsdl2_host_input_epoch`, `krkrsdl2_host_key_epoch`, `krkrsdl2_host_key_owner` and the boolean result of `krkrsdl2_post_host_touch`.

For a full rebuild use `python3 Scripts/build-native-runtime.py --sdks both` at that revision. These incremental slices start with 21da889. Stage the locked sources and patches, compile the SDL2 versions of SDLApplication.cpp and WindowImpl.cpp for both arm64 SDKs with their CMake Release flags, including the prefix map described below, and replace the two matching archive members with `ar -r` followed by `ranlib`. Verify all remaining members byte for byte and check the public Layer headers with `Scripts/sync_layer_header.py`.

### Parser shutdown

Rebuild both slices from [KRPlayer b36b3872](https://github.com/yoofcat/krplayer/commit/b36b3872f460747e304d5c20beb9056338a6ccef) with `python3 Scripts/build-native-runtime.py --sdks both`. Starting from e77205f, replace only KAGParserExModule.cpp.o, KAGParserExbModule.cpp.o, ExtKAGParserModule.cpp.o, ScriptMgnIntf.cpp.o and tjsObject.cpp.o in each matching archive using `xcrun ar -r` and rebuild its index with `xcrun ranlib`. All other object groups and exported headers are unchanged. The host reads `krkrsdl2_script_shutdown_failure()` on the engine thread before releasing its session.

### PackinOne static image measurement

Source revision in KRPlayer is `a8265290dc8d998ee006f687037ba90474231b56`.
Both arm64 slices add the optional `kr_link_pack_image_size` entry point.
The host calls it only when linking PackinOne. Existing hosts need no changes.
Build with `python3 Scripts/build-native-runtime.py --sdks both --offline`
using Xcode 27.3. For each SDK reuse the Release Ninja compile commands for
LayerTiles.cpp, GraphicsLoaderIntf.cpp, LoadJPEG.cpp and LoadPNG.cpp with
`-ffile-prefix-map=$PWD/Build/Native/Source=krkrsdl2` from the KRPlayer root
to omit local source paths. Replace those four .cpp.o members in the
corresponding aa1527f archive using `ar -r` and run `ranlib`. Verify both
Layer headers with `python3 Scripts/sync_layer_header.py`. The other archive
members, public headers, dependency revisions and licenses are unchanged.

### Mouse-up dispatch lifetime

[KRPlayer 281b31e9](https://github.com/yoofcat/krplayer/commit/281b31e9b486dfa4d1dc0cc9451cc8494b82475d)
keeps the layer manager alive when a mouse-up handler invalidates its
window. Both arm64 slices retain the public headers and ABI of 589d3f8.

To reproduce with Xcode 27.3, use the pinned sources and Release configuration
in KRPlayer's `Scripts/build-native-runtime.py --sdks both --offline`.
For each SDK, take the Ninja target
`CMakeFiles/krkrsdl2common.dir/external/krkrz/visual/LayerManager.cpp.o`
from that SDK's build. Starting from the matching archive at 589d3f8, set
`ZERO_AR_DATE=1`, replace that member using `xcrun ar -r`, and rebuild the
index with `xcrun ranlib`. Compare the ordered archive members and their
digests, excluding the symbol index. Only LayerManager.cpp.o should change.

### Continuous events across embedded sessions

[KRPlayer 9c6bc74a](https://github.com/yoofcat/krplayer/commit/9c6bc74acc4ff03cf1e748bcdad0a27c6f94bf29)
reads the current continuous event frequency when delivery starts. A new
session without a frequency option resumes normal frame scheduling.

To reproduce with Xcode 27.3, build the locked sources at that revision with
`python3 Scripts/build-native-runtime.py --sdks both --offline`. For each
SDK take `Build/Native/<sdk>/CMakeFiles/krkrsdl2common.dir/src/core/base/sdl2/EventImpl.cpp.o`.
Starting from the corresponding arm64 archive at c559bcd, use
`ZERO_AR_DATE=1 xcrun ar -r` followed by `ZERO_AR_DATE=1 xcrun ranlib`.
Only EventImpl.cpp.o changes in each archive, excluding the symbol index.
Verify both exported Layer headers with `Scripts/sync_layer_header.py`.

### Window arguments and shutdown ownership

[KRPlayer #286](https://github.com/yoofcat/krplayer/pull/286) is included in
[9c6bc74a](https://github.com/yoofcat/krplayer/commit/9c6bc74acc4ff03cf1e748bcdad0a27c6f94bf29).
Use Xcode 27.3 and the locked sources with
`python3 Scripts/build-native-runtime.py --sdks both --offline`.
For each SDK compile WindowExModule, WindowImpl, WindowIntf, ScriptMgnIntf,
EventIntf and tjsObject with the matching arm64 CMake Release flags.
Use the SDL precompiled header as a textual forced include where applicable
and `-ffile-prefix-map=$PWD/Build/Native/Source=krkrsdl2`.
Starting from Core 0349f05, replace only these six .cpp.o members per
archive with `ZERO_AR_DATE=1 xcrun ar -r` and run `ZERO_AR_DATE=1 xcrun ranlib`.
Copy the staged src/core/visual/sdl2/WindowImpl.h into both Headers directories.
Verify the two Layer headers with Scripts/sync_layer_header.py and compare
all other archive members including EventImpl.cpp.o and LayerExRasterModule.cpp.o
byte for byte with 0349f05.

### On-demand XP3 script environment

[KRPlayer b458b918](https://github.com/yoofcat/krplayer/commit/b458b9181ac36acf82f4873039650f65fbf2f69c)
combines the isolated script utilities with first-entry initialization and
streaming for modes other than 1. The first stream retains its context and
log calls remain restricted to the thread that linked the plugin.

For both SDKs use Xcode 27.3 and the locked Release build at that revision
(`python3 Scripts/build-native-runtime.py --sdks both --offline`).
Use the `krplayer_ncbind_plugins` target's
`src/plugins/native/kirikiroid2/Kirikiroid2Module.cpp.o` for each architecture.
Replace only this member of the corresponding arm64 archive with
`ZERO_AR_DATE=1 xcrun ar -r` and rebuild its index with
`ZERO_AR_DATE=1 xcrun ranlib`. Compare ordered member names and hashes excluding
the symbol table. Validate the two exported headers with
`Scripts/sync_layer_header.py`. No dependencies or license terms changed.

### XP3 member read errors

[KRPlayer bcdbb64b](https://github.com/yoofcat/krplayer/commit/bcdbb64b189c3fee13e9bda502861fa11588adea)
isolates a structurally valid raw entry with overstated lengths at open time.
Lookup still selects the same archive. An attempt to open the entry fails
before creating a stream or invoking content filters.

Use Xcode 27.3 and the locked sources at that revision. Build the two
Release targets with `python3 Scripts/build-native-runtime.py --sdks both --offline`.
The incremental build uses the same CMake configuration and targets only
`CMakeFiles/krkrsdl2common.dir/external/krkrz/base/XP3Archive.cpp.o`
in each SDK build tree. Starting with the corresponding library at b0a6b79,
replace just that object with `ZERO_AR_DATE=1 xcrun ar -r` and run
`ZERO_AR_DATE=1 xcrun ranlib`. Compare every archive member in order excluding
the symbol index. The public headers, source lock and licenses are unchanged.

### Motion.Player coordinates

[KRPlayer 00ac607e](https://github.com/yoofcat/krplayer/commit/00ac607e6196c5e8ee9d942fba041c84851c04f6)
keeps the upstream Motion.Player.setCoord binding. Build with Xcode 27.3
and `python3 Scripts/build-native-runtime.py --sdks both --offline`.
For each SDK use the Release object
`Build/Native/<sdk>/CMakeFiles/krplayer_ncbind_plugins.dir/src/plugins/native/motionplayer/main.cpp.o`.
Starting with eb8c5c4, replace only the main.cpp.o that references
motion::Player::playCompat (first member, excluding the symbol table).
Preserve the other main.cpp.o and archive order. Regenerate the symbol
table with `ZERO_AR_DATE=1 xcrun ranlib` and compare member digests.
Both new objects also reference motion::Player::setCoordCompat.

### Numeric TextRender font sizes

[KRPlayer 559a1b7d](https://github.com/yoofcat/krplayer/commit/559a1b7dc4f7dce35faf68718fdd97efdf77c622)
accepts numeric size fields in TextRender font dictionaries without treating
them as string commands. Build the locked sources with Xcode 27.3 using
`python3 Scripts/build-native-runtime.py --sdks both`. For each SDK take
`Build/Native/<sdk>/CMakeFiles/krplayer_ncbind_plugins.dir/src/plugins/native/textrender/TextRenderModule.cpp.o`.
Starting from the corresponding slice on the parent commit, replace this member
with `ZERO_AR_DATE=1 xcrun ar -r` and refresh the index with
`ZERO_AR_DATE=1 xcrun ranlib`. Verify the member against the full build and
compare all other members in order with the parent. This preserves unrelated
runtime changes. Public headers, third-party revisions and licenses are unchanged.

### Squirrel numeric conversion and KAG parser adapters

[KRPlayer b64cf288](https://github.com/yoofcat/krplayer/commit/b64cf28821d8d40a1d846b26cf47c9ba5d81a9c0)
stops numeric conversion at the first non-ASCII UTF-16 code unit. The parsing
endpoint remains relative to the original string. The two KAG adapters share
the common transformations, with byte-identical generated sources for each
variant. Both builds include the XP3 isolation patch from
[KRPlayer 87e71e94](https://github.com/yoofcat/krplayer/commit/87e71e940faf4ca1d357c7a54ad20c63e8ca11ae).
The source lock and exported headers are unchanged from edb1215.

The build used Xcode 27.3 and the iOS 17 minimum target. The full build records
the base checkout [807ea209](https://github.com/yoofcat/krplayer/commit/807ea209857a68ee72453e8cbb0f00870e7a69d7)
in its revision string. From that clean checkout, apply both native source
changes below. Build timestamps and absolute FFmpeg paths may vary.
Set `CORE` to a clean package checkout at edb1215 (including Motion.Player.setCoord and numeric TextRender sizes).

```sh
git diff 87e71e94^ 87e71e94 -- Scripts/build-native-runtime.py \
    ThirdParty/Patches/krkrsdl2-ios-xp3-member-isolation.patch | git apply
git diff b64cf288^ b64cf288 -- Scripts/build-native-runtime.py ThirdParty/RuntimeExtras | git apply
python3 Scripts/prepare-runtime-sources.py
export CFLAGS="-ffile-prefix-map=$PWD/Build/Native/Source=krkrsdl2"
export CXXFLAGS="$CFLAGS"
python3 Scripts/build-native-runtime.py --sdks both --offline
for slice in ios-arm64 ios-arm64-simulator; do
    src="$PWD/ThirdParty/Artifacts/KRKRCore.xcframework/$slice/libKRKRCore.a"
    dst="$CORE/YFKirikiriCore.xcframework/$slice/libKRKRCore.a"
    tmp=$(mktemp -d)
    (cd "$tmp" && xcrun ar -x "$src" sqbaselib.cpp.o sqlexer.cpp.o sqstdstring.cpp.o &&
        ZERO_AR_DATE=1 xcrun ar -r "$dst" sqbaselib.cpp.o sqlexer.cpp.o sqstdstring.cpp.o &&
        ZERO_AR_DATE=1 xcrun ranlib "$dst")
done
python3 Scripts/sync_layer_header.py "$CORE/YFKirikiriCore.xcframework"
```

Each arm64 Release slice replaces only these three Squirrel objects. Excluding
the archive index, all 1,663 members retain their order and 1,660 retain
their bytes, including the Motion, XP3 and legacy raster objects. Compare
the full symbol multiset and member hashes against edb1215. The notices
include the Squirrel bridge modification and sqobject attribution.

The PSBFile script root fix comes from [KRPlayer 822438f8](https://github.com/fishercat-studio/krplayer/commit/822438f844240cb9cbf5ef56a6d3426f5ae9abf7).
To reproduce the Release objects, run `python3 Scripts/build-native-runtime.py --sdks both`
there. In both 474c336 archives replace only member 36 (one-based, excluding
the index), the main.cpp.o defining kr_psbfile_registration_anchor immediately
before PSBValue.cpp.o, with the corresponding object from
`Build/Native/<sdk>/CMakeFiles/krplayer_ncbind_plugins.dir/src/plugins/native/motion-deps/psbfile/`.
Regenerate the archive index with xcrun ranlib. The other 1,662 members in
each archive are byte-identical. Public headers and licenses are unchanged.

The FIS-216 runtime compatibility update is built from
[KRPlayer 1136ea09](https://github.com/yoofcat/krplayer/commit/1136ea0990ff4357f31fe69e6a0a8339473a69ef).
Run `python3 Scripts/build-native-runtime.py --sdks both` there and copy each
Release libKRKRCore.a from ThirdParty/Artifacts/KRKRCore.xcframework to the
corresponding arm64 directory. Run `python3 Scripts/sync_layer_header.py
"$CORE/YFKirikiriCore.xcframework"` to verify the exported Layer headers.
Use the matching App host bridge for display rotation and plugin callbacks.
The PSD implementation uses the locked wamsoft/psdfile and psdparse sources
with Kirikiri and MIT notices. The previous Boost PSD dependency is removed.

For the exception-safe Window.close detach, use [KRPlayer 94cf8d62](https://github.com/yoofcat/krplayer/commit/94cf8d628f8f5060c1cad51cb3ffae86b59b0181).
Rebuild both Release slices with `python3 Scripts/build-native-runtime.py --sdks both`.
In each f1877f9 archive, replace SDLApplication.cpp.o with the corresponding
CMake krkrsdl2common object using xcrun ar -r and xcrun ranlib. All other
1,683 members per slice are byte-identical. Headers and licensing are unchanged.

Mouse-down and hover callback lifetime protection comes from
[KRPlayer 00111132](https://github.com/fishercat-studio/krplayer/commit/00111132b1f636a879243bf7779a91c268bcb7f4).
Rebuild with `python3 Scripts/build-native-runtime.py --sdks both`.
For the incremental Release build from f56efd6, use each SDK's CMake
krkrsdl2common target for external/krkrz/visual/LayerManager.cpp.o,
then xcrun ar -r and xcrun ranlib on its libKRKRCore.a. The other 1,683
members in each arm64 archive are byte-identical. The exported headers,
Kirikiri Z licensing and third-party notices are unchanged.

The O25 update handles a void key in indirect TJS2 type queries when an
object has no default property. Rebuild from
[KRPlayer d2b5b92f](https://github.com/yoofcat/krplayer/commit/d2b5b92f8f5830c516d5556422ab2e088d2e73de)
with `python3 Scripts/build-native-runtime.py --sdks both`. Copy each
`libKRKRCore.a` from `ThirdParty/Artifacts/KRKRCore.xcframework` to its
matching slice here. Public headers, source revisions and licenses are unchanged.

### Motion camera coordinates

[KRPlayer b255f93b](https://github.com/fishercat-studio/krplayer/commit/b255f93b7f6508a35cef30ccca5c375624745715)
accepts numeric x and y in addition to the existing point object on the three
Motion player classes. The base is the O25 distribution at 7b88e52.
Rebuild with the pinned Xcode 27.3 toolchain and
`python3 Scripts/build-native-runtime.py --sdks both --offline`.
For the incremental Release build, compile the Motion plugin's main.cpp
with the same arm64 Ninja rule for each SDK. Verify that recompiling the
FIS-216 parent reproduces its object byte for byte. Both original Motion objects match 7b88e52. Replace only the main.cpp.o
referencing EmotePlayer::setCameraOffset, then regenerate the index with
`ZERO_AR_DATE=1 xcrun ranlib`. Another main.cpp.o belongs to a different
plugin. All 1,683 other objects in each slice retain their bytes and order.
Public headers and third-party licenses are unchanged.

The iOS audio queue recovery change comes from
[KRPlayer cf78f0bd](https://github.com/yoofcat/krplayer/commit/cf78f0bd3d3c7c1029ceb93b41c783a22fecc249).
For a full rebuild use `python3 Scripts/build-native-runtime.py --sdks both`.
For this incremental build from 331708b, compile the SDL2-static
`src/audio/coreaudio/SDL_coreaudio.m.o` target with the same Release CMake
configuration for each SDK. Replace that member in each corresponding archive
with `xcrun ar -r` and refresh with `xcrun ranlib`. The other 1,683 members
per slice are byte-identical. Headers, dependency versions and licenses are unchanged.

### ARM64 alpha blend

KRPlayer 2b0247e0630220d7932ae8a475c235925d0cac89 updates the NEON AlphaBlend and AlphaBlend_o
paths to blend the fourth channel as in the KrkrZ SSE2 implementation.
For each SDK, the Release build from ecae6db was updated using the staged
KRPlayer patch and the krkrsdl2common blend_function.cpp.o target, then
`xcrun ar -r` and `xcrun ranlib`. The other 1,683 members per slice match
byte for byte. Headers, dependencies and licenses are unchanged.

### Photoshop multiply coverage

KRPlayer eec7e62bc739c59618b91392cdd36feea554e8fb updates the four PsMulBlend paths to match
KrkrZ SSE2 interpolation. The Release blend_function.cpp.o was rebuilt from
the combined ordinary alpha and multiply patches for each SDK, then replaced
with xcrun ar -r and xcrun ranlib on top of 90584f2. All other 1,683 members
per slice, headers, dependencies and licenses are unchanged.

### Hosted keyboard state

[KRPlayer c276636b](https://github.com/yoofcat/krplayer/commit/c276636b12ce21b3cb1cdd44c3167dfc8b316e57)
updates hosted key polling, repeat and modifier flags. Build the locked
sources with `python3 Scripts/build-native-runtime.py --sdks both --offline`.
For each arm64 SDK, replace SDLApplication.cpp.o in the archive from 1d0f626
using the corresponding Release object, xcrun ar -r and xcrun ranlib.
All other 1,683 members per slice, headers and licenses are unchanged.
