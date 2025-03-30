# opensbi-mle

OpenSBI是RISC-V SBI的开源实现

```BASH
# 环境配置
export WORK_SPACE=${HOME}/opensbi-mle
export OPENSBI_HOME=$WORK_SPACE/opensbi
export AM_HOME=$WORK_SPACE/abstract-machine
export ISA=riscv64
# 编译参数
# qemu-system-riscv64路径
export PATH="/nfs/home/leguochun/local/bin:$PATH"
export LD_LIBRARY_PATH=/nfs/home/leguochun/local/bin:$LD_LIBRARY_PATH
# 编译器路径
export PATH="/nfs/home/leguochun/jupiter-linux/spacemit-toolchain-linux-glibc-x86_64-v1.0.5/bin:$PATH"
export CROSS_COMPILE=riscv64-unknown-linux-gnu-
# opensbi-mle环境
cd opensbi
make all PLATFORM=generic PLATFORM_RISCV_XLEN=64 PLATFORM_RISCV_ABI=lp64d PLATFORM_RISCV_ISA=rv64imafdcv_zicsr_zifencei_
# demo
cd mini-kernel-test/rvv
make ARCH=riscv64-sbiqemu run TEST=sgemm
```
