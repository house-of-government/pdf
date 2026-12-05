# PDFium form engine experiment

The Linux host probe uses PDFium’s public C API to open a synthetic AcroForm and a synthetic image-only scan. It edits the AcroForm’s `recipient` text widget and saves it. It adds printable text and X stamps to the scan and saves a separate copy. Poppler independently extracts the marker `A1 C67` from both copies and renders the edits in the expected regions. Both originals keep their SHA-256 digests.

The two inputs in [fixtures](fixtures/) were generated with ReportLab from ordinary test shapes and labels. The scan contains a single grayscale image and no extractable source text. The AcroForm contains a second, prefilled `control` field that the verifier checks in the rendered copy.

## Host reproduction

Run [verify.grease](verify.grease) with the qualified ICK driver and the extracted Linux PDFium package, each given by absolute path. The verifier checks the compiler and its frontend, selected platform, fixture hashes and library hash before compiling. It uses the installed Poppler and ImageMagick commands to check both outputs. Untouched inputs and scan outputs missing either mark fail the same region checks. Retrying the write at an existing path fails and preserves the existing file. The temporary PDF copies are discarded after verification.

The host run used Linux x86_64, Poppler 26.05.0, the native Grease translation reporting 0.37.0 (SHA-256 `f1fd464659172d302f9efc8ce9b86b1a25cc6d1597998f477aec16424fef0f27`), and ICK `c61e448251744a2f40ad743ebef1a027bdcd2f9d`. This ICK export compiles the assignment glyphs in [probe.c](probe.c) with warnings as errors. The probe needs no libatomic operations, so the link disables the implicit libatomic helper. [Pinned ICK source](https://github.com/dilapidated-shed/ick/tree/c61e448251744a2f40ad743ebef1a027bdcd2f9d) · [Local compile declaration](../../ci/build-toolchain.tsv)

## Engine and target evidence

The archive for each row was downloaded from the same PDFium 153.0.7999.0 publication and matched its published SHA-256. The Linux engine ran the gate. Both Android archives export the form, stamp and save entry points used here. Their ELF metadata lists Android API 23 and Bionic libc, libdl and libm as dependencies. The ARMv7 library specifies Thumb-2 and NEON; the AArch64 library has 16 KiB load-segment alignment. [Upstream publication](https://github.com/bblanchon/pdfium-binaries/releases/tag/chromium/7999)

| Target | Archive and SHA-256 |
|---|---|
| Host x86_64, executed | [pdfium-linux-x64.tgz](https://github.com/bblanchon/pdfium-binaries/releases/download/chromium/7999/pdfium-linux-x64.tgz) · `c3af580f9df0fef9545b44115bc5ea440f286956b5f231df69fb373b8efc4f69` |
| MIRO A1, ARMv7 package inspected | [pdfium-android-arm.tgz](https://github.com/bblanchon/pdfium-binaries/releases/download/chromium/7999/pdfium-android-arm.tgz) · `08992009c96cb9c7b9e8bda65a8a2df9847a13c8bd4f8a69048d4d1eead7ad01` |
| MIRO C67, AArch64 package inspected | [pdfium-android-arm64.tgz](https://github.com/bblanchon/pdfium-binaries/releases/download/chromium/7999/pdfium-android-arm64.tgz) · `ed2aabb502a4e2748ca236eaf7bbf5bcaeb4e50a5aca97955138b5b981dfa5b5` |

The successful scan path stores two stamp appearances with the print flag. PDFium’s page-content rewrite, tried separately on the same input, produced a Poppler unknown-font diagnostic although the pixels rendered. The stamp path rerendered with empty standard error and the source image remained intact outside the two mark regions. Broader PDF compatibility, Unicode other than the fixture marker, text editing after reopening a stamp, rotated pages and XFA require their own evidence.

The [historical AndroidX spike](../../notes/androidx-pdf-engine-gate.md) still has no retained phone gate result. Its editable fragment requires Android S extension 18. The upstream PDFium archives above are candidates for a distinct local native route using a bundled engine. Qualify the chosen dependency revision again for any public delivery. [AndroidX editor requirements](https://developer.android.com/reference/androidx/pdf/ink/EditablePdfViewerFragment) · [Historical not-run receipt](https://github.com/Ashtray-Archer/utilities-android-phone-user/blob/7fa6a949e1a51497bfd46d600425d5a18b197bfd/pdf-filler/spike/receipts/NOT_RUN.json)

An [internal NativeActivity package gate](android-render-gate/README.md) covers compile, link and APK inspection for the bundled fixture on both planned ABIs.

## Next acceptance step

Build an off-device Android producer for the pinned probe and fixtures. Start with a normal document-picker path on a synthetic fixture, a bounded seekable file descriptor or explicit private spool, a visible page, and one Save As copy through a separate destination descriptor. Reuse existing native/direct-DEX Android boundaries for picker and input. Keep the two edited copies available for an independent viewer. Record open, real form value, saved copy, scan text and X separately, Android ABI and SDK extension, artifact digest, and time to first readable page and first accepted edit. The A1 and C67 runs each need their own installed evidence. There is no APK or installed Android result in this host experiment.
