# mini_kernel

这是一个非常小的kernel, 用来测试sbi调用的正确性.

```
环境配置
export OPENSBI_HOME=/nfs/home/leguochun/opensbi
export AM_HOME=/nfs/home/leguochun/mini_kernel/abstract-machine
export ISA=riscv64
export PATH="/nfs/home/leguochun/local/bin:$PATH"
export PATH="/nfs/home/leguochun/jupiter-linux/spacemit-toolchain-linux-glibc-x86_64-v1.0.5/bin:$PATH"
export CROSS_COMPILE=riscv64-unknown-linux-gnu-
# 例如
cd rvv
make ARCH=riscv64-sbiqemu run TEST=sgemm
```
