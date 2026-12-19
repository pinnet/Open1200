# Raspberry Pi Pico toolchain: Arm GCC, Pico SDK, TinyUSB, Pico-PIO-USB and picotool.
# Every version is pinned here. Change one, then run: bash tools/pico.sh image
FROM debian:trixie-slim
ARG PICO_SDK=2.3.1
ARG PICOTOOL=2.3.1
# Newer than the copy inside the SDK, which can't talk to USB MIDI devices.
ARG TINYUSB=0.21.0
# The revision TinyUSB 0.21.0 is tested with.
ARG PIO_USB=675543bcc9baa8170f868ab7ba316d418dbcf41f
RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates git cmake ninja-build python3 gcc g++ libc6-dev \
      gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib \
    && rm -rf /var/lib/apt/lists/*
RUN git clone -q --depth 1 -b ${PICO_SDK} https://github.com/raspberrypi/pico-sdk.git /opt/pico-sdk \
    && git -C /opt/pico-sdk submodule update -q --init --depth 1 lib/mbedtls \
    && git clone -q --depth 1 -b ${TINYUSB} https://github.com/hathach/tinyusb.git /opt/tinyusb \
    && git init -q /opt/pico-pio-usb \
    && git -C /opt/pico-pio-usb fetch -q --depth 1 https://github.com/sekigon-gonnoc/Pico-PIO-USB.git ${PIO_USB} \
    && git -C /opt/pico-pio-usb checkout -q FETCH_HEAD
ENV PICO_SDK_PATH=/opt/pico-sdk PICO_TINYUSB_PATH=/opt/tinyusb PICO_PIO_USB_PATH=/opt/pico-pio-usb
# picotool turns the compiled program into a .uf2. It doesn't need USB access for that.
RUN git clone -q --depth 1 -b ${PICOTOOL} https://github.com/raspberrypi/picotool.git /tmp/picotool \
    && cmake -S /tmp/picotool -B /tmp/picotool/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DPICOTOOL_NO_LIBUSB=1 \
    && cmake --build /tmp/picotool/build && cmake --install /tmp/picotool/build && rm -rf /tmp/picotool
# Stop here if the toolchain is not usable.
RUN arm-none-eabi-gcc --version && picotool version
WORKDIR /work
