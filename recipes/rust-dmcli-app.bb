SUMMARY = "Rust dmcli executable"

LOG_FILE = "${WORKDIR}/rust-dmcli-build.log"

LICENSE = "MIT"

LIC_FILES_CHKSUM = "file://LICENSE;md5=2e7f3427ab08fda49476f7eec09fe84c"

inherit cargo rust

DEPENDS += " ccsp-common-library dbus safec "

SRC_URI += "file://Cargo.toml"
SRC_URI += "file://Cargo.lock"
SRC_URI += "file://build.rs"
SRC_URI += "file://LICENSE"

SRC_URI += "file://src/main.rs"
SRC_URI += "file://src/cli.rs"
SRC_URI += "file://src/ffi.rs"
SRC_URI += "file://src/formatter.rs"
SRC_URI += "file://src/getvalues.rs"
SRC_URI += "file://src/setvalues.rs"
SRC_URI += "file://src/logger.rs"

SRC_URI += "file://src/wrapper.c"
SRC_URI += "file://src/logger.c"
SRC_URI += "file://src/logger.h"

S = "${WORKDIR}"

do_compile:prepend() {

echo "STARTING do_compile" >> ${LOG_FILE}
date >> ${LOG_FILE}

export RUST_TARGET_PATH="${WORKDIR}/rust-targets"

echo "Compiling wrapper.c..." >> ${LOG_FILE}

${CC} \
    -I${RECIPE_SYSROOT}/usr/include/ccsp \
    -I${RECIPE_SYSROOT}/usr/include/dbus-1.0 \
    -I${RECIPE_SYSROOT}/usr/lib/dbus-1.0/include \
    -I${S}/src \
    -c ${S}/src/wrapper.c \
    -o ${S}/wrapper.o \
    >> ${LOG_FILE} 2>&1

echo "Compiling logger.c..." >> ${LOG_FILE}

${CC} \
    -I${S}/src \
    -c ${S}/src/logger.c \
    -o ${S}/logger.o \
    >> ${LOG_FILE} 2>&1

echo "Creating libwrapper.a..." >> ${LOG_FILE}

ar rcs ${S}/libwrapper.a \
    ${S}/wrapper.o \
    ${S}/logger.o \
    >> ${LOG_FILE} 2>&1

echo "wrapper.c and logger.c compilation completed" \
    >> ${LOG_FILE}

}

do_compile:append() {

echo "cargo build completed" >> ${LOG_FILE}

echo "do_compile completed" >> ${LOG_FILE}

}

do_install() {


echo "STARTING do_install" >> ${LOG_FILE}
date >> ${LOG_FILE}

install -d ${D}${bindir}

install -m 0755 \
    ${B}/target/aarch64-rdk-linux-gnu/release/dmcli-rust \
    ${D}${bindir}/dmcli-rust \
    >> ${LOG_FILE} 2>&1

echo "do_install completed" >> ${LOG_FILE}

}


