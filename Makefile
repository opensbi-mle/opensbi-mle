# 环境配置 ~/mini_kernel
export WORK_SPACE=${HOME}/opensbi-mle
export OPENSBI_HOME=$(WORK_SPACE)/opensbi
export AM_HOME=$(WORK_SPACE)/abstract-machine
export ISA=riscv64

# 默认目标
.PHONY: demo

demo: build_opensbi build_demo

# 构建 OpenSBI
build_opensbi:
	@echo "Building OpenSBI..."
	cd $(OPENSBI_HOME) && make all PLATFORM=generic PLATFORM_RISCV_XLEN=64 PLATFORM_RISCV_ABI=lp64d PLATFORM_RISCV_ISA=rv64imafdc_zicsr_zifencei_

# 构建并运行 Demo
build_demo:
	@echo "Building and running demo..."
	cd $(WORK_SPACE)/mini-kernel-test/rvv && make ARCH=riscv64-sbiqemu run TEST=matmul
