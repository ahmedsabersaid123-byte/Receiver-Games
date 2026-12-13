# C-SKY cross-build procedure

Updated: 2026-12-13

## Purpose

The workflow `.github/workflows/csky-cross-build.yml` downloads the C-SKY external toolchain package referenced by the GX6605S Buildroot source, verifies its SHA-256, and cross-compiles `games/fb-snake.c`. This is a build-only validation step.

## Toolchain source and verification

- Archive: `csky-linux-tools-x86_64-uclibc-linux-4.9.56-20171205.tar.gz`
- Source location referenced by Buildroot: `https://github.com/c-sky/tools/raw/master/`
- SHA-256 recorded in the Buildroot reference: `2988cf692b3513aad0fed254093ca64cdd0eae6b2e98d90ffa9a685daef6a7f6`
- The archive name corresponds to the C-SKY CK610 / ABI V1 toolchain family in the reference Buildroot makefile.

The workflow refuses to continue if the archive checksum does not match, if the compiler is missing, or if the compiler target does not identify C-SKY.

## Run it

1. Open the repository's **Actions** tab.
2. Select **C-SKY cross-build Snake**.
3. Choose **Run workflow** on branch `ci/csky-cross-build`.
4. Wait for the job to finish.
5. If successful, download the `receiver-snake-csky-abi-v1` artifact and inspect `build-info.txt`, `compiler-target.txt`, and `elf-header.txt`.

The workflow also runs when files under `games/` or the workflow itself change.

## What success proves

- The checksum-verified external C-SKY toolchain can run in the CI environment.
- The compiler identifies itself as a C-SKY target.
- The Snake program compiles and links as a C-SKY ELF executable.
- The workflow records the compiler target/version and binary SHA-256.

## What success does not prove

- It does not prove the executable runs on the Qmax MST-999 H2 Mini.
- It does not prove the Qmax board uses identical ABI/runtime libraries or that its HDMI/framebuffer, USB, IR, or evdev drivers are supported.
- It does not create or publish a Qmax boot image.
- It does not write to or modify the receiver.

The workflow uploads only the game executable and build metadata. It does not upload a development-board image and does not flash any storage device.


## Latest run and fallback investigation

- Run #5 (`49057173871`) failed at the archive download with HTTP 404. No compiler was executed and no C-SKY ELF was produced.
- The referenced archive is no longer present in the current `c-sky/tools` repository, so the workflow's current download URL is stale.
- A separate GX/NationalChip project, `McMCCRU/minisatip-gx`, documents the vendor PPA package `csky-linux-tools-uclibc-2.8.01` and the compiler command `csky-linux-gcc` for `--host=csky-linux`. This is a promising GX ecosystem lead, not a verified available package or successful build. It must be checked in CI before replacing the workflow's toolchain source.
- Do not use an unverified compiler archive or publish a target binary until its provenance, target triple, and ELF machine are checked.
