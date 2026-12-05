# Android PDF picker preview

Tap **Open PDF** and select a local PDF in Android’s document picker. A worker borrows the selected provider’s read-only descriptor and renders page 1 into a 720 × 1024 bitmap. The current preview stays visible after picker cancellation or a failed open. The app uses one Android Activity, a small Smali bridge assembled directly to DEX, and the pinned PDFium C API. This step implements opening and previewing, with editing and Save As remaining separate.

The provider descriptor must supply seekable regular-file data. The adapter honors the start offset and declared length, or resolves the length from EOF when the provider omits it. Reads stay within the selected range and the caller closes the descriptor when rendering completes. Empty inputs, inputs above 64 MiB and pipe-backed providers receive an on-screen refusal. A locally saved copy is the path for pipe-backed providers in this preview. The app requests no Internet or broad storage permissions.

## Host package and behavior checks

[build.grease](build.grease) takes seven absolute paths in order:

1. Extracted Google Android NDK r27d, revision `27.3.13750724`.
2. Android SDK root with Android 34 platform and build-tools `35.0.0`.
3. Pinned `pdfium-android-arm.tgz`, with the byte digest in the parent experiment.
4. Pinned `pdfium-android-arm64.tgz`, with the byte digest in the parent experiment.
5. The [public internal signing key](https://github.com/isomorphismes/wegert/blob/89dcfb840cec1a66ee04c7f7404954cbd6c09839/_/build/app/wegert-debug.keystore).
6. The pinned Smali 3.0.10 jar at SHA-256 `32fa0e88a6c397b3922201adf5f3e534fbaed5a663c71d0c558c3ddce0af844a`.
7. A new scratch output directory with an existing parent.

The host build verifies the DEX route, ABI, launcher, SDK metadata, native symbols, engine bytes, 16 KiB APK alignment, internal signer and retained engine notices. The ARMv7 PDFium engine has 4 KiB ELF load segments. The AArch64 engine has 16 KiB ELF load segments. The APKs retain the prior test package ID `org.isomorphisms.pdfiumgate.test`, increment the version to 2 and use the same test certificate. The existing fixture-only version can be replaced where its signer matches.

[verify-descriptor.grease](verify-descriptor.grease) uses the [same pinned ICK host driver and Linux PDFium extract](../README.md#host-reproduction) as the form experiment. It executes the Android adapter’s shared C reader against the AcroForm and scanned fixtures, compares the direct form rendering with a bounded asset slice above 4 GiB, and checks oversized, malformed and pipe-backed input. Both host architecture-specific Android packages passed inspection. Android picker execution, visible output, and physical A1 and C67 execution remain unobserved.

The Android adapter uses the NDK’s API 24 drivers. The [pinned ICK Android boundary](https://github.com/dilapidated-shed/ick/blob/c61e448251744a2f40ad743ebef1a027bdcd2f9d/qualification/android-boundary/README.md) qualifies selected ARMv7 compilation and separate Android NDK link routes. JNI Bitmap locking and the external PDFium shared link still require a matching ICK Android receipt. The Linux descriptor and edit tests use ICK.
