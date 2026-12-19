FROM ubuntu:22.04

ARG SDK_VERSION=0.17.4
ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates curl git cmake ninja-build gperf device-tree-compiler \
    python3 python3-venv python3-dev gcc g++ make xz-utils wget file \
    && rm -rf /var/lib/apt/lists/*

RUN useradd --create-home --shell /bin/bash learner \
    && python3 -m venv /opt/zephyr-venv \
    && /opt/zephyr-venv/bin/pip install --no-cache-dir 'west==1.5.0' \
    && chown -R learner:learner /opt/zephyr-venv

WORKDIR /opt
RUN set -eu; \
    base="https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v${SDK_VERSION}"; \
    bundle="zephyr-sdk-${SDK_VERSION}_linux-x86_64_minimal.tar.xz"; \
    curl -fSL --retry 2 -o "$bundle" "$base/$bundle"; \
    curl -fSL --retry 2 -o sha256.sum "$base/sha256.sum"; \
    grep -F " $bundle" sha256.sum | sha256sum -c -; \
    tar -xf "$bundle"; \
    rm "$bundle" sha256.sum; \
    cd "zephyr-sdk-${SDK_VERSION}"; \
    ./setup.sh -t arm-zephyr-eabi

ENV PATH="/opt/zephyr-venv/bin:${PATH}" \
    ZEPHYR_TOOLCHAIN_VARIANT=zephyr \
    ZEPHYR_SDK_INSTALL_DIR="/opt/zephyr-sdk-${SDK_VERSION}"
USER learner
