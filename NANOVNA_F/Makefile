# DipStick for the original NanoVNA-F (STM32F103VE): hardware check build. It starts, draws one screen
# and reports what it finds. It does not measure and it never writes to the unit's flash.
# NEVER RUN ON A REAL UNIT YET. Bare metal: needs only arm-none-eabi-gcc.
#   make -> build/NanoVNA-F_DipStick-check-$(VERSION).bin
# To try it: rename the file to update.bin, power on holding the middle key, copy it to the drive that
# appears, power off and on. To go back: the same with the stock update.bin and update.all.
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size
VERSION = 1
DEFS    = -DDT_FV2_REVC -DDT_F1 -DF_CHECK_VERSION=\"$(VERSION)\"
CFLAGS  = -mcpu=cortex-m3 -mthumb -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing \
          -Wall -Wextra -Wno-unused-parameter -Wno-unused-function -Wno-unused-variable -std=gnu11 $(DEFS) \
          -I. -I../NANOVNA_F_V2 -I.. -I../vna_modules
LDFLAGS = -T link.ld -nostartfiles -Wl,--gc-sections -specs=nano.specs -specs=nosys.specs
SRCS    = check.c ../NANOVNA_F_V2/hw.c ../NANOVNA_F_V2/startup.c ../NANOVNA_F_V2/dt_fonts_x15.c
OUT     = build/NanoVNA-F_DipStick-check-$(VERSION)

# The DipStick build itself (experimental, never run on a unit): make dipstick
S21 ?= 1
USB ?= 1
FILTER ?= 1
TDR ?= 1
DS_DEFS  = -DDT_V2 -DDT_FV2 -DDT_SCALE2=3 -DDT_FV2_REVC -DDT_F1
ifeq ($(S21),1)
DS_VERSION = V0.2-S21-alpha4
DS_DEFS += -DDT_F1_S21
else
DS_VERSION = V0.1
endif
## F1-only lossless font repack; override F1_FONT for controlled A/B builds.
F1_FONT ?= build/dt_fonts_f1.c
DS_SRCS  = ../NANOVNA_F_V2/dipstick.c ../NANOVNA_F_V2/hw.c rf_f1.c si5351_f.c aic3204_f.c ../NANOVNA_F_V2/startup.c \
           $(F1_FONT) ../vna_modules/dt_screens.c ../vna_modules/dt_gfx.c
ifeq ($(S21)$(USB),11)
DS_VERSION = V0.3-USB-alpha2
DS_DEFS += -DDT_F1_USB
DS_SRCS += usb_cdc.c
ifeq ($(FILTER),1)
DS_VERSION = V0.4-RF-Toolbox-alpha2d
DS_DEFS += -DDT_F1_FILTER -DDT_F1_PC_O2
ifeq ($(TDR),1)
DS_VERSION = V0.4-BAT4
DS_DEFS += -DDT_F1_TDR -DDT_F1_BAT3
endif
endif
endif
# Explicitly labelled full-feature MP1 physical-test image. Default is the
# BAT4-labelled comparison build used to isolate code changes from branding.
MP1_TEST ?= 0
ifeq ($(MP1_TEST),1)
ifneq ($(S21)$(USB)$(FILTER)$(TDR),1111)
$(error MP1_TEST=1 requires the full BAT4 feature set)
endif
DS_VERSION = V0.4-MP1
DS_DEFS += -DDT_MP1_TEST
endif
DS_OUT   = build/NanoVNA-F_DipStick-$(DS_VERSION)
DS_CFLAGS = $(filter-out $(DEFS),$(CFLAGS)) $(DS_DEFS)
# F1 vendor bootloader accepts only 160 KiB. Keep the V2 linker untouched.
DS_LINK = link_dipstick_f1.ld
DS_OBJECTS = $(addprefix $(DS_OUT).objects/,$(notdir $(DS_SRCS:.c=.o)))
# Size-optimize application/UI only; hardware, RF and USB drivers retain O2.
# exp3: keep GCC 14 -Oz for graphics; compact TDR application code.
# Optional APP_OPT=-Oz affects the main application TU; keep explicit PC O2 pragmas.
APP_OPT ?= -Os
ifeq ($(S21)$(USB)$(FILTER)$(TDR),1111)
GFX_OPT ?= -Oz
else
GFX_OPT ?= -Os
endif
HOST_NAV_OPT ?= -Os
.DELETE_ON_ERROR:

all: $(OUT).bin

build/dt_fonts_f1.c: ../NANOVNA_F_V2/dt_fonts_x15.c ../tools/pc/pack_f1_fonts.py
	python3 ../tools/pc/pack_f1_fonts.py $< $@

.PHONY: test-fonts
test-fonts: build/dt_fonts_f1.c
	python3 ../tools/pc/pack_f1_fonts.py ../NANOVNA_F_V2/dt_fonts_x15.c build/dt_fonts_f1.c

dipstick: $(DS_OUT).bin
$(DS_OUT).elf: Makefile $(DS_LINK) $(DS_SRCS) f_shim.h si5351_f.h ../NANOVNA_F_V2/hw.h ../NANOVNA_F_V2/rf.h ../NANOVNA_F_V2/link_revc.ld ../vna_modules/dt_ui.c ../vna_modules/dt_analyzer.c s21_math.h s21_store.h s21_ui.h usb_cdc.h pc_protocol.h pc_rf.h filter_math.h ../vna_modules/rf_toolbox/filter_math.h filter_ui.h tdr_math.h ../vna_modules/rf_toolbox/tdr_math.h tdr_ui.h battery_f1.h battery_hw.inc ../vna_modules/dt_screens.h ../vna_modules/rf_toolbox/rf_capabilities.h ../vna_modules/rf_toolbox/rf_contract.h ../vna_modules/rf_toolbox/s21_math.h
	@mkdir -p build
	@mkdir -p $(DS_OUT).objects
	@set -e; for src in $(DS_SRCS); do \
	  opt=-O2; case "$$src" in */dipstick.c) opt=$(APP_OPT);; */dt_screens.c|*/dt_gfx.c) opt=$(GFX_OPT);; esac; \
	  obj=$(DS_OUT).objects/$$(basename "$$src" .c).o; \
	  echo "$(CC) $(filter-out -O2,$(DS_CFLAGS)) $$opt -c $$src -o $$obj"; \
	  $(CC) $(filter-out -O2,$(DS_CFLAGS)) $$opt -c "$$src" -o "$$obj"; \
	done
	$(CC) $(DS_CFLAGS) -T $(DS_LINK) -nostartfiles -Wl,--gc-sections,-Map,$(DS_OUT).map -specs=nano.specs -specs=nosys.specs -o $@ $(DS_OBJECTS) -lm
$(DS_OUT).bin: $(DS_OUT).elf ../tools/pc/check_f1_image.py
	$(OBJCOPY) -O binary $< $@
	python3 ../tools/pc/check_f1_image.py $@
	$(SIZE) $<
$(OUT).elf: $(SRCS) ../NANOVNA_F_V2/hw.h link.ld
	@mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(SRCS)
$(OUT).bin: $(OUT).elf
	$(OBJCOPY) -O binary $< $@
	$(SIZE) $<
clean:
	rm -rf build

# Linux/WSL native simulator (no ARM compiler or physical unit needed).
HOSTCC ?= gcc
.PHONY: all dipstick clean test-s21
test-s21: $(F1_FONT)
	@mkdir -p build/s21_test
	$(HOSTCC) -O1 -g -fno-strict-aliasing -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-int-to-pointer-cast $(filter-out -DDT_F1_S21 -DDT_F1_USB,$(DS_DEFS)) -DDT_F1_S21 -I../vna_modules -I../NANOVNA_F_V2 -o build/s21_test/s21_f1_test ../tools/sim/s21_f1_test.c ../vna_modules/dt_screens.c ../vna_modules/dt_gfx.c $(F1_FONT) -lm
	cd build/s21_test && ./s21_f1_test

.PHONY: test-usb
test-usb:
	@mkdir -p build/usb_test
	$(HOSTCC) -std=c11 -Wall -Wextra -O1 -g -fsanitize=undefined -fno-sanitize-recover=undefined -o build/usb_test/test ../tools/sim/usb_f1_test.c
	build/usb_test/test

.PHONY: test-filter
test-filter: $(F1_FONT)
	@mkdir -p build/filter_test
	$(HOSTCC) -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=undefined -o build/filter_test/test ../tools/sim/filter_universal_test.c -lm
	build/filter_test/test
	$(HOSTCC) -O1 -g -std=gnu11 -fno-strict-aliasing -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-int-to-pointer-cast $(filter-out -DDT_F1_USB -DDT_F1_FILTER -DDT_F1_S21,$(DS_DEFS)) -DDT_F1_FILTER -DDT_F1_S21 -I../vna_modules -I../NANOVNA_F_V2 -o build/filter_test/ui_test ../tools/sim/filter_ui_test.c ../vna_modules/dt_screens.c ../vna_modules/dt_gfx.c $(F1_FONT) -lm
	cd build/filter_test && ./ui_test

# Exercise the real menu dispatcher and rendering, not just a standalone S21 model.
.PHONY: test-navigation prepare-update
test-navigation: $(F1_FONT)
	@mkdir -p build/nav_test/out
	$(HOSTCC) $(HOST_NAV_OPT) -g -std=gnu11 -fno-strict-aliasing -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-int-to-pointer-cast -DDT_V2 -DDT_FV2 -DDT_SCALE2=3 -DDT_FV2_REVC -DDT_F1 -DDT_F1_S21 -DDT_F1_USB -DDT_F1_FILTER $(filter -DDT_F1_TDR -DDT_F1_BAT3,$(DS_DEFS)) -DDT_F1_NAV_TEST -I../vna_modules -I../NANOVNA_F_V2 -o build/nav_test/test ../tools/sim/dt_sim.c ../vna_modules/dt_screens.c ../vna_modules/dt_gfx.c $(F1_FONT) -lm
	cd build/nav_test && ./test

# Explicit staging only; do not write to the instrument automatically.
ifeq ($(S21)$(USB)$(FILTER),111)
ifeq ($(TDR),1)
ifeq ($(MP1_TEST),1)
FLASH_DIR = build/flash-mp1
IMAGE_FLAGS = --toolbox --tdr --mp1
else
FLASH_DIR = build/flash-bat4
IMAGE_FLAGS = --toolbox --tdr --bat4
endif
else
FLASH_DIR = build/flash-alpha2d
IMAGE_FLAGS = --toolbox
endif
prepare-update:
	@mkdir -p $(FLASH_DIR)
	rm -f $(FLASH_DIR)/update.bin $(FLASH_DIR)/update.tmp $(FLASH_DIR)/SHA256SUMS.txt
	$(MAKE) $(DS_OUT).bin
	$(OBJCOPY) -O binary $(DS_OUT).elf $(FLASH_DIR)/update.tmp
	cmp $(DS_OUT).bin $(FLASH_DIR)/update.tmp
	python3 ../tools/pc/check_f1_image.py $(FLASH_DIR)/update.tmp $(IMAGE_FLAGS)
	mv $(FLASH_DIR)/update.tmp $(FLASH_DIR)/update.bin
	cd $(FLASH_DIR) && sha256sum update.bin > SHA256SUMS.txt && cat SHA256SUMS.txt
	@echo 'Verified image: NANOVNA_F/$(FLASH_DIR)/update.bin' 
else
prepare-update:
	@echo 'prepare-update requires S21=1 USB=1 FILTER=1'; exit 1
endif

.PHONY: test-tdr
test-tdr:
	@mkdir -p build/tdr_test
	$(HOSTCC) -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=undefined -o build/tdr_test/test ../tools/sim/tdr_test.c -lm
	build/tdr_test/test

.PHONY: test-battery
test-battery:
	@mkdir -p build/battery_test
	$(HOSTCC) -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=undefined -o build/battery_test/math ../tools/sim/battery_f1_test.c
	build/battery_test/math
	$(HOSTCC) -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=undefined -o build/battery_test/hw ../tools/sim/battery_hw_test.c
	build/battery_test/hw

.PHONY: test-rf-contract
test-rf-contract:
	@mkdir -p build/rf_contract_test
	python3 ../tools/mp/test_capabilities.py
	$(HOSTCC) -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=undefined -o build/rf_contract_test/test ../tools/sim/rf_contract_test.c -lm
	build/rf_contract_test/test
