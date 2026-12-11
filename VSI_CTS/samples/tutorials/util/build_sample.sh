#!/usr/bin/env bash

export dump_vgl=0

usage()
{
    echo
    echo "Usage: ./$0 install/clean VERSION BOARD"
    echo
    echo -e "Available VERSION: 255 265"
    echo
    echo -e "Available BOARD:  ZC702 PCIE-GEN6 IMX6Q35"
    exit
}

usage_a()
{
   echo
   echo ERROR: not found Vivante VGLite driver SDK directory
   echo You need export VIVANTE_SDK_DIR environment variable to specify driver SDK
   echo e.g
   echo     export VIVANTE_SDK_DIR=`pwd`/../DRV/build/sdk
   echo
   echo Make sure you can find VGLite driver library and header files.
   echo     \$VIVANTE_SDK_DIR/drivers/libvg_lite.so
   echo     \$VIVANTE_SDK_DIR/inc/vg_lite.h
   echo     \$VIVANTE_SDK_DIR/inc/vg_lite_error.h
   echo
   exit 0
}

VERSION=$2
case "$VERSION" in

265|275|555)
    export GPU_CHIP_ID_GCNanoUltraV=1
;;

255)
    export GPU_CHIP_ID_GCNanoUltraV=0
;;

*)
    echo
    echo "ERROR: Unknown [ $VERSION ], or not support so far."
    usage
;;
esac;

BOARD=$3

if [ -z $BOARD ]; then
    usage
fi

export VIVANTE_SDK_DIR=`pwd`/../build.s2c/sdk
export VG_GL_SUPPORT=0
if [ -z $VIVANTE_SDK_DIR ]; then
    usage_a
fi

case "$BOARD" in

ZC702)
    export SDK_DIR=$VIVANTE_SDK_DIR
    export CPU_ARCH=armv7-a
    export ARCH=arm
    export ENABLE_PCIE=0
    export CROSS_COMPILE=/home/software/Linux/zync/arm-vivante-linux-gnueabihf/bin/arm-vivante-linux-gnueabihf-
    export CC=${CROSS_COMPILE}gcc
    export CXX=${CROSS_COMPILE}g++
;;

PCIE-GEN6)
    export SDK_DIR=$VIVANTE_SDK_DIR
    export TOOLCHAIN=/usr
    export CROSS_COMPILE=""
    export ENABLE_PCIE=1
    export CPU_ARCH=0
    export ARCH=x86_64
;;

IMX6Q35)
    export SDK_DIR=$VIVANTE_SDK_DIR
    export TOOLCHAIN=/home/software/Linux/freescale/L5.15.52_RC2_20220919/Toolchain/32/sysroots/x86_64-pokysdk-linux/usr/bin/arm-poky-linux-gnueabi
    export CROSS_COMPILE=/home/software/Linux/freescale/L5.15.52_RC2_20220919/Toolchain/32/sysroots/x86_64-pokysdk-linux/usr/bin/arm-poky-linux-gnueabi/arm-poky-linux-gnueabi-
    export CPU_TYPE=cortex-a9
    export CPU_ARCH=0
    export ARCH_TYPE=arm
    export ARCH=arm
    export ENABLE_PCIE=0
    export SYSROOTFS=/home/software/Linux/freescale/L5.15.52_RC2_20220919/Toolchain/32/sysroots/cortexa9t2hf-neon-poky-linux-gnueabi
    export ROOTFS_USR=$SYSROOTFS/usr
    export CFLAGS="-D__ARM_PCS_VFP --sysroot=$SYSROOTFS"
    export PFLAGS="--sysroot=$SYSROOTFS"
    export LDFLAGS="--sysroot=$SYSROOTFS"

    source  /home/software/Linux/freescale/L5.15.52_RC2_20220919/Toolchain/32/environment-setup-cortexa9t2hf-neon-poky-linux-gnueabi
;;

CMODEL)
    export SDK_DIR=$VIVANTE_SDK_DIR
    export TOOLCHAIN=/usr
    export CROSS_COMPILE=""
    export ENABLE_PCIE=1
    export CPU_ARCH=0
    export ARCH=x86_64
    export LINUX_EMULATOR=1
;;

*)
    echo
    echo "ERROR: Unknown [ $BOARD ], or not support so far."
    usage
;;
esac;

make $1
echo $SDK_DIR
