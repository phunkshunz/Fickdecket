# Build OpenDeck for ArkOS on RK3326 handhelds (R36S): old glibc (Ubuntu 18.04,
# 2.27 <= ArkOS 2.30), libstdc++ linked statically, SDL2 headers new enough for
# SDL_RenderGeometry. Run natively on an arm64 host (GitHub ubuntu-24.04-arm).
FROM ubuntu:18.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      software-properties-common ca-certificates curl git build-essential pkg-config cmake \
      libasound2-dev libusb-1.0-0-dev libdrm-dev libgbm-dev libegl1-mesa-dev libgles2-mesa-dev \
 && add-apt-repository -y ppa:ubuntu-toolchain-r/test && apt-get update \
 && apt-get install -y --no-install-recommends gcc-11 g++-11 \
 && rm -rf /var/lib/apt/lists/*
# SDL 2.26 (link-time only; the handheld's own libSDL2 is used at run time)
RUN curl -L https://github.com/libsdl-org/SDL/releases/download/release-2.26.5/SDL2-2.26.5.tar.gz | tar xz -C /tmp \
 && cd /tmp/SDL2-2.26.5 && CC=gcc-11 ./configure --prefix=/usr/local --enable-video-kmsdrm --disable-video-x11 --disable-video-wayland \
 && make -j"$(nproc)" && make install && rm -rf /tmp/SDL2-2.26.5
RUN curl -sSf https://sh.rustup.rs | sh -s -- -y --profile minimal --default-toolchain stable
ENV PATH=/root/.cargo/bin:$PATH CC=gcc-11 CXX=g++-11 \
    PKG_CONFIG_PATH=/usr/local/lib/pkgconfig \
    RUSTFLAGS="-C target-cpu=cortex-a35 -C link-arg=-static-libstdc++ -C link-arg=-static-libgcc"
WORKDIR /work
