ARG DEBIAN_RELEASE=trixie
FROM docker.io/library/debian:${DEBIAN_RELEASE}

RUN dpkg --add-architecture armhf \
 && apt-get update \
 && apt-get install -y --no-install-recommends \
      build-essential cmake ninja-build pkg-config file openssh-client \
      crossbuild-essential-armhf \
      libgpiod-dev:armhf \
      crossbuild-essential-armhf gdb-multiarch \
      ca-certificates git \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /work
