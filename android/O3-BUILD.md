# Swap2 O3 Android build notes

This branch applies the stock-driver Mali readiness and graphics self-test
changes to [Swap2-Native `2aa460b`](https://github.com/mamcjr/Swap2-Native/tree/2aa460bae7d414f7e15a6b4f1febdca61aadf9b4).
It does not change game profiles or add game data, firmware, signing material
or a prebuilt APK.

## Local debug build

Use JDK 17, the Gradle 8.14.3 wrapper and Android Gradle Plugin 8.13.2.
Install SDK Platform 36, Build Tools 35.0.0, CMake 3.22.1 and NDK 28.2.13676358
with [Android SDK Manager](https://developer.android.com/tools/sdkmanager).
Set `JAVA_HOME` and `ANDROID_HOME` for your installation.

Build the arm64 packer stage with [the upstream script](ondevice/build.sh)
on its supported macOS host. It pins sources for
[CPython 3.14.6](https://www.python.org/downloads/release/python-3146/),
[Capstone](https://pypi.org/project/capstone/5.0.7/),
[lz4](https://pypi.org/project/lz4/4.4.5/) and
[zbic](https://pypi.org/project/zbic/1.0.1.post1/). The stage also needs
[.NET 10](https://dotnet.microsoft.com/en-us/download/dotnet/10.0) for the
NativeAOT translator and
[SPIRV-Tools](https://github.com/KhronosGroup/SPIRV-Tools/tree/vulkan-sdk-1.4.363.0).
See [Android build notes](README.md#build-the-apk).

From the repository root, with `work` set to an empty absolute directory
outside the checkout and QNN environment settings unset:

```sh
bash android/ondevice/build.sh "$work"
(
  cd android/app
  ./gradlew -PnxGames=040074A01BF12000 -PnxGame=040074A01BF12000 \
    -PnxApp=o3 '-PnxLabel=Swap2 O3' -PnxProfileUrl= \
    -PnxPackEngine=native -PnxPackStage="$work/stage" \
    -PnxVersion=0.1-o3-2aa460b-stock -PnxVersionCode=3 \
    -Pandroid.injected.build.abi=arm64-v8a assembleDebug
)
```

The build selects the Donkey Kong Bananza profile and disables remote profile
downloads. This is a local debug build of `com.swap2native.o3`, not a
byte-for-byte reproduction of the earlier APK with a locally staged Linux
toolchain and a different debug signature.

## Host-only readiness check

Run from the repository root with a JDK; no game files or device are needed.

```sh
classes=$(mktemp -d)
s=android/app/src
pkg=dev/nxnative/android
javac -d "$classes" "$s/main/java/$pkg/Readiness.java" \
  "$s/jvmtest/java/$pkg/ReadinessJvmTest.java"
java -cp "$classes" dev.nxnative.android.ReadinessJvmTest
```

The prior O3 device check exercised the native library from the debug APK,
not the installed launcher or gameplay. It did not establish frame rate,
resolution or game compatibility.

Keep the upstream [license](../LICENSE) and [notices](../NOTICE.md). If
distributing an APK, provide its corresponding source and build materials
as described in the notices. Do not commit game files or credentials.
