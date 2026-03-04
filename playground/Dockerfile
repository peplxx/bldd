FROM ubuntu:24.04

ARG VERSION=dev
LABEL org.opencontainers.image.source="https://github.com/peplxx/bldd"
LABEL org.opencontainers.image.description="BLDD Playground Environment"
LABEL org.opencontainers.image.version="${VERSION}"
LABEL org.opencontainers.image.licenses="MIT"

ENV DEBIAN_FRONTEND=noninteractive
ENV PLAYGROUND_VERSION="${VERSION}"

RUN apt-get update && apt-get install -y \
#   Build-Esential Tooling
    catch2 \
    ccache \
    build-essential \
    gcc \
    g++ \
    cmake \
    make \
#   Targets Dependensies
    pkg-config \
    libssl-dev \
    openssl \
#   Exploraion, Misc Tooling
    binutils \
    file \
    strace \
    ltrace \
    vim \
    git \
    curl \
    wget \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace
RUN echo 'echo "🎮 Playground version: $PLAYGROUND_VERSION"' >> /etc/bash.bashrc

ENV PATH="/usr/lib/ccache:${PATH}"
ENV CCACHE_DIR="/workspace/.ccache"

CMD ["/bin/bash"]
