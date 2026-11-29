.SUFFIXES:
ifeq ($(strip $(PSL1GHT)),)
$(error "Define PSL1GHT")
endif
PKGFILES := $(CURDIR)/pkgfiles
ICON0 := $(CURDIR)/pkgfiles/ICON0.PNG
include $(PSL1GHT)/ppu_rules
.RECIPEPREFIX := >

VERSION   := 0.1
FECHA_PKG ?= $(shell date +"%m%d-%H%M")
export FECHA_PKG
PKG_NAME  := OpenTESArena_PS3_$(VERSION)-$(FECHA_PKG)
TARGET    := $(PKG_NAME)
BUILD     := build
ENGINE    := ../juego-original
TITLE     := OpenTESArena PS3 $(VERSION)-$(FECHA_PKG)
APPID     := ARENA0001
CONTENTID := UP0001-$(APPID)_00-0000000000000000
REMOTE_IP := 192.168.100.82
REMOTE_PORT := 21
REMOTE_PKG_DIR := /dev_hdd0/packages
REMOTE_LOG := /dev_hdd0/opentesarena_ps3.log

SRCDIRS := source compat $(ENGINE)/OpenTESArena/src/World $(ENGINE)/OpenTESArena/src/Voxels $(ENGINE)/OpenTESArena/src/Rendering $(ENGINE)/OpenTESArena/src/Math $(ENGINE)/components/vfs $(ENGINE)/components/archives \
  $(ENGINE)/components/debug $(ENGINE)/components/utilities \
  $(ENGINE)/OpenTESArena/src/Assets $(ENGINE)/OpenTESArena/src/Utilities
CPPLIST := main.cpp screen.cpp RenderDrawCall.cpp RenderFrameSettings.cpp RenderInitSettings.cpp RenderMaterialUtils.cpp scene_setup.cpp LGTFile.cpp scene_setup.cpp LGTFile.cpp engine_stubs.cpp ChunkUtils.cpp Vector3.cpp Vector2.cpp VoxelUtils.cpp MathUtils.cpp ArenaMathUtils.cpp TextureBuilder.cpp SoftwareRenderer.cpp BoundingBox.cpp Matrix4.cpp RenderBuffer.cpp RenderTextureUtils.cpp RenderCamera.cpp RenderDrawCommand.cpp RenderBackend.cpp RendererUtils.cpp Platform.cpp ps3_stubs.cpp Random.cpp manager.cpp archive.cpp bsaarchive.cpp Debug.cpp Bytes.cpp \
  Directory.cpp File.cpp Path.cpp String.cpp IMGFile.cpp COLFile.cpp \
  Compression.cpp Color.cpp
INCLUDES := compat $(ENGINE) $(ENGINE)/OpenTESArena/src $(ENGINE)/OpenTESArena/src/Rendering
LIBDIRS  := $(PS3DEV)/portlibs/ppu

CFLAGS   = -O2 -Wall -mcpu=cell $(MACHDEP) $(INCLUDE) -I$(PS3DEV)/portlibs/ppu/include/SDL2
CXXFLAGS = -DNDEBUG -std=gnu++20 -fpermissive -D_GNU_SOURCE -D__PS3__ -include ps3_compat.h -DOPENTESARENA_PKG_NAME=\"$(PKG_NAME)\" $(CFLAGS)
LDFLAGS  = $(MACHDEP) -Wl,-Map,$(notdir $@).map
LIBS     := -lSDL2main -lSDL2 -lrsx -lgcm_sys -lio -laudio -lsysutil -lsysmodule -lrt -llv2 -lm

ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT   := $(CURDIR)/$(TARGET)
export VPATH    := $(foreach d,$(SRCDIRS),$(CURDIR)/$(d))
export DEPSDIR  := $(CURDIR)/$(BUILD)
export BUILDDIR := $(CURDIR)/$(BUILD)
export LD       := $(CXX)
export OFILES   := $(CPPLIST:.cpp=.o)
export INCLUDE  := $(foreach d,$(INCLUDES),-I$(CURDIR)/$(d)) $(LIBPSL1GHT_INC) -I$(CURDIR)/$(BUILD)
export LIBPATHS := $(foreach d,$(LIBDIRS),-L$(d)/lib) $(LIBPSL1GHT_LIB)
.PHONY: $(BUILD) clean
$(BUILD):
> @[ -d $@ ] || mkdir -p $@
> @$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile
clean:
> @rm -fr $(BUILD) $(OUTPUT).elf $(OUTPUT).self $(OUTPUT).fake.self
pkg: $(BUILD) $(OUTPUT).pkg
else
DEPENDS := $(OFILES:.o=.d)
$(OUTPUT).self: $(OUTPUT).elf
$(OUTPUT).elf: $(OFILES)
-include $(DEPENDS)
endif

LAST_PKG := $(lastword $(sort $(wildcard $(CURDIR)/OpenTESArena_PS3_*.pkg)))
LAST_PKG_NAME := $(notdir $(LAST_PKG))

backup_pkg:
> @mkdir -p ../backups
> @PKG="$(LAST_PKG)"; \
> if [ -z "$$PKG" ]; then echo "No hay PKG OpenTESArena_PS3_*.pkg en ps3/"; exit 1; fi; \
> cp "$$PKG" ../backups/; echo "Backup: backups/$$(basename $$PKG)"

enviar_ps3:
> @PKG="$(LAST_PKG)"; NAME="$(LAST_PKG_NAME)"; \
> if [ -z "$$PKG" ]; then echo "No hay PKG OpenTESArena_PS3_*.pkg en ps3/"; exit 1; fi; \
> echo "== FTP PS3 $(REMOTE_IP):$(REMOTE_PORT) =="; \
> python3 tools/ftp_upload_pkg.py "$$PKG" "$$NAME" "$(REMOTE_IP)" "$(REMOTE_PORT)" "$(REMOTE_PKG_DIR)" "$(REMOTE_LOG)"; \
> rc=$$?; \
> if [ $$rc -ne 0 ]; then \
>   echo "[FTP] FALLO. El PKG quedó en $$PKG y en backups/"; \
>   echo "[FTP] Si la PS3/HEN estaba apagada, enciéndela y avísame; reintento con: make -C ps3 enviar_ps3"; \
>   exit $$rc; \
> fi

todo: pkg
> @$(MAKE) --no-print-directory -C $(CURDIR) -f $(CURDIR)/Makefile backup_pkg
> @$(MAKE) --no-print-directory -C $(CURDIR) -f $(CURDIR)/Makefile enviar_ps3
> @echo "TODO listo"
