# DipStick for the NanoVNA-F V2 (Artery AT32F403A). Bare metal: needs only arm-none-eabi-gcc.
#   make            -> build/NanoVNA-FV2_DipStick-$(VERSION).bin         (Rev.D)
#   make REVC=1     -> build/NanoVNA-FV2-RevC_DipStick-$(VERSION).bin    (Rev.C)
#   make V3=1       -> build/NanoVNA-FV3_DipStick-$(V3VERSION).bin        (NanoVNA-F V3: has run on one real unit so far)
# To install: rename the file to update.bin, power on holding the middle key, copy it to the drive
# that appears, power off and on. (The unit's bootloader only looks for a file called update.bin.)
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size
DEFS    = -DDT_V2 -DDT_FV2 -DDT_SCALE2=3
BOARD   = FV2
LD      = link.ld
ifeq ($(REVC),1)
DEFS   += -DDT_FV2_REVC
BOARD   = FV2-RevC
LD      = link_revc.ld
endif
RF      = rf.c
CFLAGS  = -mcpu=cortex-m3 -mthumb -O2 -ffunction-sections -fdata-sections -fno-strict-aliasing \
          -Wall -Wextra -Wno-unused-parameter -Wno-unused-function -Wno-unused-variable -std=gnu11 $(DEFS) -I. -I.. -I../vna_modules
LDFLAGS = -T $(LD) -nostartfiles -Wl,--gc-sections -specs=nano.specs -specs=nosys.specs
SRCS    = dipstick.c hw.c $(RF) startup.c dt_fonts_x15.c ../vna_modules/dt_screens.c ../vna_modules/dt_gfx.c
VERSION = V0.17
OUT     = build/NanoVNA-$(BOARD)_DipStick-$(VERSION)
V3VERSION = V0.4-MP2
ifneq ($(REVC),1)
ifneq ($(V3),1)
DEFS += -DDT_FV2D_TOOLBOX
VERSION = V0.4-MP3D
SRCS += usb_fv2.c fv2_pc_link.c
endif
endif
ifeq ($(V3),1)
DEFS   += -DDT_FV3 -DDT_FV3_TOOLBOX
# F3 only: size optimize application/graphics; retain RF/hardware driver O2.
V3_OBJECTS = $(addprefix build/v3-objects/,$(notdir $(SRCS:.c=.o)))
LD      = link_v3.ld
RF      = rf_v3.c
OUT     = build/NanoVNA-FV3_DipStick-$(V3VERSION)
endif

all: $(OUT).bin
$(OUT).elf: Makefile $(SRCS) callsign.c hw.h rf.h otm8009a_init.h lcd_panels.h $(LD) ../vna_modules/dt_ui.c ../vna_modules/dt_analyzer.c ../vna_modules/dt_screens.h ../vna_modules/rf_toolbox/rf_capabilities.h ../vna_modules/rf_toolbox/rf_contract.h
	@mkdir -p build
ifeq ($(V3),1)
	@mkdir -p build/v3-objects
	@set -e; for src in $(SRCS); do \
	  opt=-O2; case "$$src" in dipstick.c|*/dt_screens.c|*/dt_gfx.c) opt=-Os;; esac; \
	  $(CC) $(filter-out -O2,$(CFLAGS)) $$opt -c "$$src" -o build/v3-objects/$$(basename "$$src" .c).o; \
	done
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(V3_OBJECTS) -lm
else
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(SRCS) -lm
endif
ifeq ($(V3),1)
$(OUT).elf: ../NANOVNA_F/s21_ui.h ../NANOVNA_F/s21_store.h ../NANOVNA_F/filter_ui.h ../NANOVNA_F/tdr_ui.h ../vna_modules/rf_toolbox/filter_math.h ../vna_modules/rf_toolbox/tdr_math.h ../vna_modules/rf_toolbox/s21_math.h
endif
ifneq ($(REVC),1)
ifneq ($(V3),1)
$(OUT).elf: usb_fv2.h ../NANOVNA_F/pc_rf.h ../NANOVNA_F/pc_protocol.h ../NANOVNA_F/s21_ui.h ../NANOVNA_F/s21_store.h ../NANOVNA_F/tdr_ui.h ../NANOVNA_F/filter_ui.h
endif
endif
$(OUT).bin: $(OUT).elf
	$(OBJCOPY) -O binary $< $@
	$(SIZE) $<
# The V3 tuning code on a PC: build/v3check <1 = LMX type, 0 = MAX type> <Hz or "init"> prints what it would send
v3check: rf_v3.c rf.h
	@mkdir -p build
	cc -O1 -Wall -DV3_TEST -I. -o build/v3check rf_v3.c -lm
clean:
	rm -rf build
