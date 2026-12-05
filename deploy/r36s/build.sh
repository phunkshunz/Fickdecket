#!/usr/bin/env bash
# Build the R36S PortMaster package: dist/Fickdecket-r36s.zip
set -euo pipefail
cd "$(dirname "$0")/../.."
docker build -t fickdecket-r36s deploy/r36s
docker run --rm -v "$PWD":/work fickdecket-r36s bash -c '
  cargo build --release -p opendeck-app --features renderer-sdl &&
  strip -o /tmp/opendeck target/release/opendeck &&
  echo "glibc needed:" && (objdump -T /tmp/opendeck | grep -o "GLIBC_[0-9.]*" | sort -uV | tail -1) &&
  cp /tmp/opendeck deploy/r36s/port/fickdecket/opendeck &&
  mkdir -p deploy/r36s/port/fickdecket/libs.aarch64 &&
  cp -L /usr/lib/aarch64-linux-gnu/libusb-1.0.so.0 deploy/r36s/port/fickdecket/libs.aarch64/'
mkdir -p dist
(cd deploy/r36s/port && chmod +x Fickdecket.sh fickdecket/opendeck && zip -r ../../../dist/Fickdecket-r36s.zip Fickdecket.sh fickdecket)
ls -la dist/Fickdecket-r36s.zip
