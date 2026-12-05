# Android PDFium render gate

This internal qualification APK opens the bundled [synthetic AcroForm](../fixtures/blank-acroform.pdf). It loads the stock Android NativeActivity from the launcher and resolves the packaged PDFium C library. It opens the document on window creation, resize and redraw, renders the single page and displays its form widgets in a native window buffer. The success log means the expected region has contrasting pixels and the native window post succeeded. Screen observation still requires running the APK.

The separate package `org.isomorphisms.pdfiumgate.test` at version 1 has one launcher activity, no DEX, no network permission and the public Wegert **internal test** signature. Use operating-system/document-picker integration and the existing [host edit gate](../README.md) in subsequent work on editable files. This internal package opens only its fixture.

## Host package proof

[build.grease](build.grease) takes six absolute paths in order:

1. Extracted Google Android NDK r27d, revision `27.3.13750724`.
2. Android SDK root with Android 34 platform and build-tools `35.0.0`.
3. Pinned `pdfium-android-arm.tgz`, byte digest recorded in the parent experiment.
4. Pinned `pdfium-android-arm64.tgz`, byte digest recorded in the parent experiment.
5. The [public internal signing key](https://github.com/isomorphismes/wegert/blob/89dcfb840cec1a66ee04c7f7404954cbd6c09839/_/build/app/wegert-debug.keystore) with the documented certificate.
6. A new scratch output directory with an existing parent.

The ABI-only adapter uses the NDK’s API 24 drivers. The [pinned ICK Android boundary](https://github.com/dilapidated-shed/ick/blob/c61e448251744a2f40ad743ebef1a027bdcd2f9d/qualification/android-boundary/README.md) qualifies ARMv7 selected compilation and separate NDK link routes. The NativeActivity window callbacks and shared PDFium link here have no corresponding ICK receipt on these two targets. This experiment uses the NDK for the adapter compile and link. ICK still qualifies the separate Linux PDFium edit experiment.

The package check verifies ABI, launcher, SDK metadata, imported/exported entry points, fixture and engine bytes, 16 KiB APK alignment, internal signing certificate and retained engine notices. The ARMv7 engine itself has 4 KiB ELF load segments. The AArch64 engine has 16 KiB ELF load segments. APK alignment and ELF alignment are distinct.

An off-device run on Linux x86_64 checked both the A1 ARMv7 and C67 AArch64 packages. Android install, launch, native-buffer results and physical screens remain unobserved. Test-only builds are not suitable for public installation or release.
