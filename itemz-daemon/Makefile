ifndef ORBISDEV
$(error ORBISDEV is not set)
endif

target ?= ps4_elf_sce
TargetFile = daemon.elf

# ---------------------------------------------------------------------------
# Compiler selection (same as main app Makefile)
# ---------------------------------------------------------------------------
define first_tool
$(firstword $(foreach c,$(1),$(if $(shell $(c) --version >/dev/null 2>&1 && echo yes),$(c))))
endef

ifeq ($(origin CXX),default)
CXX := $(call first_tool,orbis-clang++ clang++-18 clang++-17 clang++-16 clang++)
endif
ifeq ($(origin CC),default)
CC := $(call first_tool,orbis-clang clang-18 clang-17 clang-16 clang)
endif
OBJCOPY ?= orbis-objcopy

ifeq ($(strip $(CXX)),)
$(error No working clang++ found in PATH)
endif
ifeq ($(findstring clang,$(CXX)),)
$(error CXX='$(CXX)' is not clang. PS4 code must not be built with host GCC)
endif

ifeq ($(findstring orbis-clang,$(CXX)),)
TargetFlags := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -isysroot $(ORBISDEV)
endif

# Output paths
OutPath ?= bin
BuildPath ?= build

# Linker flags - minimal set for OpenOrbis v0.5.4
# Link as EXECUTABLE (ET_EXEC) for create-fself -eboot compatibility
LinkerFlags += -nodefaultlibs -nostartfiles -Wl,--dynamic-linker=/libexec/ld-elf.so.1 -Wl,-e,_start -Wl,--export-dynamic -Wl,--no-as-needed -lc -lc++ -lc++abi -lm -lpthread

# Add daemon-specific libraries (from original Makefile)
LinkerFlags += -lfuse -lkernel_stub -lc++ -lc++abi -lc++experimental -lSceImeDialog_stub -lSceGnmDriver_stub -lorbis -lorbisGl -lScePad_stub -lSceCommonDialog_stub -lSceMsgDialog_stub -lSceAudioOut_stub -lSceIme_stub -lSceAppInstUtil_stub -lSceBgft_stub -lSceSysUtil_stub -lSceHttp_stub -lSceSsl_stub -lSceNetCtl_stub -lfreetype-gl -lSceFreeTypeOl_stub -lkernel_sys_stub -lSceLncUtil_stub -lSQLite -lSceSysCore_stub -lSceNet_stub -lSceUserService_stub -lSceAppInstUtil_stub -lSceBgft_stub -lSceSysUtil_stub -lSceLncUtil_stub -lSQLite

# Compiler flags for C++
CompilerFlagsCpp += $(TargetFlags)
CompilerFlagsCpp += -fstack-protector-all -Wall -DFMT_HEADER_ONLY
CompilerFlagsCpp += -Wno-narrowing -Wno-c++11-narrowing
CompilerFlagsCpp += -std=c++17 -D_FILE_OFFSET_BITS=64 -DHAVE_CONFIG_H \
                    -D_U_="__attribute__((unused))" -D__ORBIS__=1 -D_ORBIS_ -DNDEBUG -D_BSD_SOURCE \
                    -fno-exceptions -frtti

# Compiler flags for C
CompilerFlags += $(TargetFlags) -D_FILE_OFFSET_BITS=64
CompilerFlags += -std=c11 -D__ORBIS__=1 -D_ORBIS_ -DNDEBUG -D_BSD_SOURCE

# Use lld linker
ifeq ($(findstring orbis-clang,$(CXX)),)
TargetFlags += --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -isysroot $(ORBISDEV)
LDFLAGS += -fuse-ld=lld -Wl,--sysroot=$(ORBISDEV)
endif

# Include paths
IncludePath += -Iinclude
IncludePath += -I../include
IncludePath += -I../itemz-loader/include
IncludePath += -isystem $(ORBISDEV)/usr/include
IncludePath += -isystem $(ORBISDEV)/usr/include/c++/v1
IncludePath += -isystem $(ORBISDEV)/usr/include/orbis
IncludePath += -isystem $(ORBISDEV)/usr/include/orbis/freetype-gl
IncludePath += -isystem $(ORBISDEV)/include
IncludePath += -isystem $(ORBISDEV)/include/c++/v1
IncludePath += -isystem $(ORBISDEV)/include/orbis
IncludePath += -isystem $(ORBISDEV)/include/orbis/freetype-gl
IncludePath += $(foreach d,$(wildcard $(ORBISDEV)/lib/clang/*/include),-isystem $(d))

# Library paths
LibraryPath += -L$(ORBISDEV)/usr/lib
LibraryPath += -L$(ORBISDEV)/lib

# Source files - C and C++ and asm
CSourceFiles = source/fuse.c

CppSourceFiles = source/main.cpp \
                 source/ftp.cpp \
                 source/fuse-nfs.cpp \
                 source/log.cpp \
                 source/md5.cpp \
                 source/net.cpp \
                 source/rpc.cpp \
                 source/utils.cpp

AsmSourceFiles = source/asm.s

# Object files
CObjectFiles = $(CSourceFiles:.c=.o)
CppObjectFiles = $(CppSourceFiles:.cpp=.o)
AsmObjectFiles = $(AsmSourceFiles:.s=.o)
ObjectFiles = $(CObjectFiles) $(CppObjectFiles) $(AsmObjectFiles)

# Build rules
all: $(OutPath)/daemon.elf

$(OutPath)/daemon.elf: $(ObjectFiles)
	@mkdir -p $(OutPath)
	$(CXX) $(CompilerFlagsCpp) $(IncludePath) $(LibraryPath) $(LDFLAGS) -o $@ $^ $(LinkerFlags)

%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CompilerFlags) $(IncludePath) -c $< -o $@

%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CompilerFlagsCpp) $(IncludePath) -c $< -o $@

%.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CompilerFlags) $(IncludePath) -c $< -o $@

# Create SELF - use fixed create-fself
eboot:
	@echo "Creating daemon eboot.bin with fixed create-fself..."
	@mkdir -p bin
	@if [ -z "$(OO_PS4_TOOLCHAIN)" ]; then \
		echo "ERROR: OO_PS4_TOOLCHAIN not set"; \
		exit 1; \
	fi
	@CREATE_FSELF=$$(find $(ORBISDEV) -name "create-fself" -type f 2>/dev/null | grep -v ".exe" | head -1); \
	if [ -z "$$CREATE_FSELF" ]; then \
		echo "ERROR: create-fself not found in toolchain"; \
		exit 1; \
	fi; \
	echo "Using $$CREATE_FSELF..."; \
	$$CREATE_FSELF -in bin/daemon.elf -eboot bin/eboot.bin
	@if [ -f bin/eboot.bin ] && [ -s bin/eboot.bin ]; then \
		echo "daemon eboot.bin created successfully:"; \
		ls -la bin/eboot.bin; \
		file bin/eboot.bin; \
	else \
		echo "ERROR: Failed to create daemon eboot.bin"; \
		exit 1; \
	fi

# Clean
clean:
	rm -rf $(OutPath) $(BuildPath) bin/obj

.PHONY: all eboot clean