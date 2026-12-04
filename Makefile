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

# Compiler and tools (OpenOrbis toolchain)
CXX ?= orbis-clang++
CC  ?= orbis-clang
AR  ?= orbis-ar
AS  ?= orbis-clang
LD  ?= orbis-clang++
OBJCOPY ?= orbis-objcopy

# Output paths
OutPath ?= bin
BuildPath ?= build

# Linker flags - PS4 system libraries
LinkerFlags += -ltag -lSceShellCoreUtil_stub -ldumper -lc++ -lc++abi -lc++experimental -luser_mem_sys \
               -lkernel_sys_stub -lSceLibcInternal_stub -lSceSysmodule_stub -lSceSystemService_stub \
               -lSceNet_stub -lSceUserService_stub -lScePigletv2VSH_stub -lSceVideoOut_stub \
               -lSceImeDialog_stub -lSceGnmDriver_stub -lorbis -lorbisGl -lScePad_stub \
               -lSceCommonDialog_stub -lSceMsgDialog_stub -lSceAudioOut_stub -lSceIme_stub \
               -lSceAppInstUtil_stub -lSceBgft_stub -lSceSysUtil_stub -lSceHttp_stub \
               -lSceSsl_stub -lSceNetCtl_stub -lfreetype-gl -lSceFreeTypeOl_stub \
               -lkernel_sys_stub -lSceLncUtil_stub -lSQLite -lSceSaveData_stub \
               -lSceShellUIUtil_stub -lSceSysCore_stub

# Compiler flags
CompilerFlagsCpp += -fstack-protector-all -Wall -DFMT_HEADER_ONLY
CompilerFlagsCpp += -std=c++17 -D_FILE_OFFSET_BITS=64 -DHAVE_CONFIG_H \
                    -D_U_="__attribute__((unused))" -D__ORBIS__=1 -D_ORBIS_ -DNDEBUG -D_BSD_SOURCE \
                    -fno-exceptions -frtti
# Workaround for OpenOrbis toolchain math.h bug:
# The toolchain's math.h declares signbit, fpclassify, isfinite, isinf, isnan
# as static inline functions with C linkage for float/double/long double,
# which conflicts in C++ mode. Disable these builtins to avoid conflicts.
CompilerFlagsCpp += -fno-builtin-signbit -fno-builtin-fpclassify \
                    -fno-builtin-isfinite -fno-builtin-isinf -fno-builtin-isnan
CompilerFlags += -D_FILE_OFFSET_BITS=64

# Include paths - try both official SDK layout and OpenOrbis layout
IncludePath += -Iinclude
IncludePath += -I$(ORBISDEV)/usr/include
IncludePath += -I$(ORBISDEV)/usr/include/c++/v1
IncludePath += -I$(ORBISDEV)/usr/include/orbis
IncludePath += -I$(ORBISDEV)/usr/include/orbis/freetype-gl
# OpenOrbis toolchain paths
IncludePath += -I$(ORBISDEV)/include
IncludePath += -I$(ORBISDEV)/include/c++/v1
IncludePath += -I$(ORBISDEV)/include/orbis
IncludePath += -I$(ORBISDEV)/include/orbis/freetype-gl
# LLVM builtin headers
IncludePath += -I$(ORBISDEV)/lib/clang/18/include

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
              source/asm.s

# Object files
ObjectFiles = $(SourceFiles:.cpp=.o)
ObjectFiles := $(ObjectFiles:.s=.o)

# Build rules
all: $(OutPath)/homebrew.elf

$(OutPath)/homebrew.elf: $(ObjectFiles)
	@mkdir -p $(OutPath)
	$(CXX) $(CompilerFlagsCpp) $(IncludePath) $(LibraryPath) -o $@ $^ $(LinkerFlags)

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

# Create OELF
oelf:
	orbis-elf-create bin/homebrew.elf bin/homebrew.oelf >/dev/null 2>&1

# Create SELF
eboot:
	$(ORBISDEV)/linux/bin/make_fself.py --auth-info $(AUTH_INFO) bin/homebrew.oelf bin/ItemzCore.self

# Build PKG
pkg_build:
	$(ORBISDEV)/linux/bin/pkgTool pkg_build ../App-Media-Assets/itemzflow.gp4 .

# Clean
clean:
	rm -rf $(OutPath) $(BuildPath) bin/obj

.PHONY: all install oelf eboot pkg_build clean