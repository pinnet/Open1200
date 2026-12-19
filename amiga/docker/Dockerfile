# AmigaOS 3.x cross toolchain: GCC 16.2, NDK 3.2, libnix, vasm, vlink, vbcc and amitools (vamos).
# Base image built by https://github.com/reinauer/container-amiga-gcc
# To freeze the version, set BASE to a dated tag or a digest (see README.md).
ARG BASE=stefanreinauer/amiga-gcc:gcc-v16.2
FROM ${BASE}
RUN command -v make >/dev/null || (apt-get update && apt-get install -y --no-install-recommends make && rm -rf /var/lib/apt/lists/*)
# Stop here if the toolchain is not usable.
RUN m68k-amigaos-gcc --version && command -v vasmm68k_mot && command -v vamos
WORKDIR /work
