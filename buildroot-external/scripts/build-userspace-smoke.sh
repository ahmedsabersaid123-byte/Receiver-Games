#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
BUILDROOT_REF="a6436748da8ece8865971fd303aa43c41d436294"
BUILDROOT_DIR="${1:-/tmp/receiver-games-csky-buildroot}"
OUTPUT_DIR="${2:-/tmp/receiver-games-csky-output}"
BUILDROOT_URL="https://github.com/c-sky/buildroot.git"

if ! command -v git >/dev/null 2>&1 || ! command -v make >/dev/null 2>&1; then
  echo "git and make are required on a Linux build host." >&2
  exit 2
fi

if [ ! -d "$BUILDROOT_DIR/.git" ]; then
  git clone --filter=blob:none --no-checkout "$BUILDROOT_URL" "$BUILDROOT_DIR"
fi

git -C "$BUILDROOT_DIR" fetch --depth 1 origin "$BUILDROOT_REF"
git -C "$BUILDROOT_DIR" checkout --detach FETCH_HEAD

make -C "$BUILDROOT_DIR" \
  BR2_EXTERNAL="$ROOT/buildroot-external" \
  O="$OUTPUT_DIR" \
  qmax_userspace_smoke_defconfig

make -C "$BUILDROOT_DIR" \
  BR2_EXTERNAL="$ROOT/buildroot-external" \
  O="$OUTPUT_DIR" \
  -j"${JOBS:-2}"

echo
echo "Userspace smoke build finished."
echo "Target application: $OUTPUT_DIR/target/usr/bin/receiver-games"
echo "Rootfs archive:     $OUTPUT_DIR/images/rootfs.tar"
echo "This output is NOT a Qmax boot image. Do not flash it."
