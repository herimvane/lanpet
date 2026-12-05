# syntax=docker/dockerfile:1
#
# lanpet for Linux (UOS, Kylin, Deepin, Debian, Ubuntu...), one CPU architecture per build.
# Run through package-linux.ps1, which builds every platform with Docker Desktop (QEMU emulates
# the CPUs that are not the host's) and writes the results to dist/linux-<arch>/.
#
# Built on Debian 10 "buster": Qt 5.11.3, glibc 2.28, the same as UOS 20. A program built
# against the oldest Qt and glibc it should run with also runs on newer ones (Kylin V10: Ubuntu
# 20.04, Qt 5.12, glibc 2.31; Deepin; current Debian / Ubuntu). It uses the system's Qt 5.

ARG BASE=debian:buster
FROM ${BASE} AS build

# Buster is past its end of life: its packages are on archive.debian.org (or a mirror of it).
# The image already has the last security updates, so the security archive is needed too.
ARG APT_MIRROR=http://archive.debian.org/debian
ARG APT_SECURITY_MIRROR=http://archive.debian.org/debian-security
RUN printf 'deb %s buster main\ndeb %s buster/updates main\n' "$APT_MIRROR" "$APT_SECURITY_MIRROR" > /etc/apt/sources.list \
 && rm -f /etc/apt/sources.list.d/* \
 && printf 'Acquire::Retries "5";\nAcquire::http::Timeout "60";\n' > /etc/apt/apt.conf.d/80retries \
 && apt-get -o Acquire::Check-Valid-Until=false update \
 && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        g++ make cmake ninja-build qtbase5-dev qtbase5-dev-tools \
        dpkg-dev file fonts-wqy-microhei \
 && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .
RUN bash docker/linux/build-in-container.sh /out

# Only the results leave the build: docker buildx ... --output type=local,dest=<folder>
FROM scratch AS out
COPY --from=build /out/ /
