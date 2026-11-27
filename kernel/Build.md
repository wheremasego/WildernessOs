make TOOLCHAIN=llvm HOST_CC=clang run-bios QEMUFLAGS="-m 2G -serial stdio"

make TOOLCHAIN=llvm HOST_CC=clang run-bios QEMUFLAGS="-m 2G -serial file:serial.log"



cd /c/Users/mason/source/repos/Wilderness &&
make TOOLCHAIN=llvm HOST_CC=clang run-bios QEMUFLAGS="-m 2G -serial stdio"