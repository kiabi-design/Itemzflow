#
# Itemzflow PS5 Fork - Makefile
# Modified from original to include PS5 UI sources
# Compatible with OpenOrbis toolchain
#

ifndef ORBISDEV
$(error ORBISDEV is not set)
endif

target ?= ps4_elf_sce
TargetFile = homebrew.elf
AUTH_INFO = 000000000000000000000000001C004000FF000000000080000000000000000000000000000000000000008000400040000000000000008000000000000000080040FFFF000000F00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000

# ---------------------------------------------------------------------------
# Compiler selection
#
# BUG FIXED: the old lines were `CXX ?= orbis-clang++` etc.  GNU make predefines
# CXX=g++, CC=cc, AR=ar, AS=as, so `?=` never assigned anything and the HOST g++
# compiled the PS4 sources against the FreeBSD/libc++ headers of the toolchain
# (see "g++ -fstack-protector-all ..." in the CI log).  That is where the
# "conflicting declaration of C function 'int signbit(double)'", the
# "member with constructor not allowed in anonymous aggregate" and the
# "explicit specialization in non-namespace scope" errors came from.
# `$(origin X)` is "default" when X was not set by the user/environment.
# ---------------------------------------------------------------------------
# A name found in PATH is not enough: CI creates ccache shims called orbis-clang++ /
# orbis-clang that point to ccache, but no real compiler of that name exists
# (ccache: error: Could not find compiler "orbis-clang++" in PATH).
# So a candidate is accepted only if it really runs.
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
$(error No working clang++ found in PATH (a ccache shim named orbis-clang++ does not count). Install clang/lld (e.g. apt install clang-18 lld-18) or pass CXX=/path/to/orbis-clang++)
endif
ifeq ($(findstring clang,$(CXX)),)
$(error CXX='$(CXX)' is not clang. PS4 code must not be built with the host GCC (pass CXX=clang++ or orbis-clang++))
endif

# A plain clang has to be told to cross-compile for the PS4 (FreeBSD 12, x86_64),
# exactly like the OpenOrbis samples do.  An orbis-clang wrapper already knows it.
ifeq ($(findstring orbis-clang,$(CXX)),)
TargetFlags := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -isysroot $(ORBISDEV)
endif

# Output paths
OutPath ?= bin
BuildPath ?= build

# Linker flags - Minimal set for OpenOrbis toolchain v0.5.4
# The toolchain only provides .so files in lib/, no static .a libraries or crt files
# We use -nodefaultlibs -nostartfiles to avoid default libraries/startup but keep dynamic linking
# All PS4 system calls AND GLES2/EGL functions are stubbed in source/ps4_stubs.cpp
# We explicitly link only what we need: c, c++, c++abi, m, pthread
# Link as EXECUTABLE (ET_EXEC) for create-fself -eboot compatibility
# Use -nostartfiles and provide our own _start in asm.s that calls main
# Add dynamic linker path for PS4 (/libexec/ld-elf.so.1)
# --export-dynamic: export all symbols to .dynsym for create-fself
# --no-as-needed: force DT_NEEDED entries for all specified libraries
LinkerFlags += -nodefaultlibs -nostartfiles -fPIC -Wl,--dynamic-linker=/libexec/ld-elf.so.1 -Wl,-e,_start -Wl,--export-dynamic -Wl,--no-as-needed -lc -lc++ -lc++abi -lm -lpthread

# Compiler flags
CompilerFlagsCpp += $(TargetFlags)
CompilerFlagsCpp += -fstack-protector-all -Wall -DFMT_HEADER_ONLY
# precompiled shader blobs (include/shaders/*.essl.h) are `const char[]` initialised with
# values > 127: that is a hard error for narrowing in C++11 (GCC: -Wno-narrowing)
CompilerFlagsCpp += -Wno-narrowing -Wno-c++11-narrowing
CompilerFlagsCpp += -std=c++17 -D_FILE_OFFSET_BITS=64 -DHAVE_CONFIG_H \
                    -D_U_="__attribute__((unused))" -D__ORBIS__=1 -D_ORBIS_ -DNDEBUG -D_BSD_SOURCE \
                    -fno-exceptions -frtti
CompilerFlags += $(TargetFlags) -D_FILE_OFFSET_BITS=64

# Use lld linker and pass sysroot
ifeq ($(findstring orbis-clang,$(CXX)),)
TargetFlags += --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -isysroot $(ORBISDEV)
# Use lld linker and pass sysroot to linker
LDFLAGS += -fuse-ld=lld -Wl,--sysroot=$(ORBISDEV)
endif

# Include paths - try both official SDK layout and OpenOrbis layout
# (SDK dirs are -isystem: SDK headers are not ours to warn about; order is unchanged)
IncludePath += -Iinclude
IncludePath += -isystem $(ORBISDEV)/usr/include
IncludePath += -isystem $(ORBISDEV)/usr/include/c++/v1
IncludePath += -isystem $(ORBISDEV)/usr/include/orbis
IncludePath += -isystem $(ORBISDEV)/usr/include/orbis/freetype-gl
# OpenOrbis toolchain paths
IncludePath += -isystem $(ORBISDEV)/include
IncludePath += -isystem $(ORBISDEV)/include/c++/v1
IncludePath += -isystem $(ORBISDEV)/include/orbis
IncludePath += -isystem $(ORBISDEV)/include/orbis/freetype-gl
# LLVM builtin headers (only if the toolchain ships them)
IncludePath += $(foreach d,$(wildcard $(ORBISDEV)/lib/clang/*/include),-isystem $(d))

# Library paths
LibraryPath += -L$(ORBISDEV)/usr/lib
LibraryPath += -L$(ORBISDEV)/lib

# Source files - ORIGINAL + PS5 UI
SourceFiles = source/main.cpp \
              source/GLES2_rects.cpp \
              source/GLES2_ani.cpp \
              source/GLES2_menu.cpp \
              source/GLES2_panel.cpp \
              source/GLES2_itemzflow.cpp \
              source/GLES2_filemanager.cpp \
              source/GLES2_dump_frame.cpp \
              source/GLES2_textures.cpp \
              source/GLES2_fonts.cpp \
              source/GLES2_ps5_background.cpp \
              source/GLES2_ps5_tiles.cpp \
              source/ps5_icons.cpp \
              source/ps5_ui.cpp \
              source/freetype_gl_stub.cpp \
              source/user_mem_stub.cpp \
              source/demo-font.cpp \
              source/http.cpp \
              source/ini.cpp \
              source/installpkg.cpp \
              source/itemzcore_init.cpp \
              source/lang.cpp \
              source/log.cpp \
              source/ls_dir.cpp \
              source/md5.cpp \
              source/patcher.cpp \
              source/png.cpp \
              source/shader_common.cpp \
              source/sig_handler.cpp \
              source/sql.cpp \
              source/utils.cpp \
              source/zip.cpp \
              source/feature_classes.cpp \
              source/ps4_stubs.cpp \
              source/asm.s

# Object files
ObjectFiles = $(SourceFiles:.cpp=.o)
ObjectFiles := $(ObjectFiles:.s=.o)

# Build rules
all: $(OutPath)/homebrew.elf

$(OutPath)/homebrew.elf: $(ObjectFiles)
	@mkdir -p $(OutPath)
	$(CXX) $(CompilerFlagsCpp) $(IncludePath) $(LibraryPath) $(LDFLAGS) -o $@ $^ $(LinkerFlags)

%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CompilerFlagsCpp) $(IncludePath) -c $< -o $@

%.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CompilerFlags) $(IncludePath) -c $< -o $@

# Install
install:
	@cp $(OutPath)/homebrew.self /hostapp/homebrew.self
	@echo "Installed!"

# Create SELF - use create-fself from toolchain to create proper fself
# Try orbis-elf-create -> create-fself -lib pipeline FIRST (works better)
# Fall back to create-fself -eboot if orbis-elf-create not available
eboot:
	@echo "Creating ItemzCore5.self..."
	@mkdir -p bin
	export OO_PS4_TOOLCHAIN="$(ORBISDEV)" && \
	( \
		# First, try to find orbis-elf-create and use the OELF pipeline
		if command -v orbis-elf-create >/dev/null 2>&1; then \
			echo "Using orbis-elf-create -> create-fself pipeline..."; \
			orbis-elf-create bin/homebrew.elf bin/homebrew.oelf && \
			( \
				if command -v create-fself >/dev/null 2>&1; then \
					create-fself -authinfo $(AUTH_INFO) -in bin/homebrew.oelf -lib bin/ItemzCore5.self; \
				else \
					CREATE_FSELF=$$(find $(ORBISDEV) -name "create-fself" -type f 2>/dev/null | head -1); \
					if [ -n "$$CREATE_FSELF" ]; then \
						$$CREATE_FSELF -authinfo $(AUTH_INFO) -in bin/homebrew.oelf -lib bin/ItemzCore5.self; \
					else \
						echo "ERROR: create-fself not found"; \
						exit 1; \
					fi; \
				fi \
			); \
		else \
			echo "orbis-elf-create not found, trying create-fself -eboot directly..."; \
			if command -v create-fself >/dev/null 2>&1; then \
				create-fself -authinfo $(AUTH_INFO) -in bin/homebrew.elf -eboot bin/ItemzCore5.self; \
			else \
				CREATE_FSELF=$$(find $(ORBISDEV) -name "create-fself" -type f 2>/dev/null | head -1); \
				if [ -n "$$CREATE_FSELF" ]; then \
					$$CREATE_FSELF -authinfo $(AUTH_INFO) -in bin/homebrew.elf -eboot bin/ItemzCore5.self; \
				else \
					echo "ERROR: create-fself not found in toolchain"; \
					exit 1; \
				fi; \
			fi; \
		fi \
	)
	# Verify SELF was created
	@if [ -f bin/ItemzCore5.self ] && [ -s bin/ItemzCore5.self ]; then \
		echo "ItemzCore5.self created successfully:"; \
		ls -la bin/ItemzCore5.self; \
		file bin/ItemzCore5.self; \
	else \
		echo "ERROR: Failed to create ItemzCore5.self"; \
		exit 1; \
	fi

# Keep oelf as alias for backward compatibility
oelf:
	@echo "OELF step skipped (using create-fself directly)"

# Build PKG - use PkgTool.Core from toolchain (fork version)
pkg_build:
	DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1 $(ORBISDEV)/bin/linux/PkgTool.Core pkg_build App-Media-Assets/itemzflow_fork.gp4 .

# Clean
clean:
	rm -rf $(OutPath) $(BuildPath) bin/obj

.PHONY: all install oelf eboot pkg_build clean