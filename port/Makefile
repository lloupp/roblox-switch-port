# Reproducible build for the libnx test harness (was ad-hoc commands before e16).
# DEVKITPRO must point at a devkitA64 + libnx tree; SWITCH_TOOLS at a dir with elf2nro.
#   make -C port DEVKITPRO=$HOME/devkitpro all
ifeq ($(strip $(DEVKITPRO)),)
$(error DEVKITPRO is not defined, e.g. $HOME/devkitpro)
endif
SWITCH_TOOLS ?= /opt/devkitpro/tools/bin

TARGET  := cordial-switch-test
BUILD   := build
SRC     := switch/test_main.cpp
CXX     := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-g++
INC     := -I$(DEVKITPRO)/libnx/include
# e19 (2026-12-24): -O1 -> -O2. Resultado ambíguo sob emulador: probes mínimos
# sobreviveram uma vez em cada flag, mas harness E launcher simples panicam (~2 s,
# assinatura libnx "Userspace PANIC info2=0x4" + salto p/ endereço não mapeado) nos
# dois níveis de otimização => não é nível de otimização. Evidência definitiva =
# teste em hardware real (Sphaira/hbmenu); ver docs/CAMINHOS-2026.md e release v0.2.
FLAGS   := -O2 -g3 -std=c++17 -fno-rtti -march=armv8-a
LDFLAGS := -L$(DEVKITPRO)/libnx/lib \
  -Wl,--start-group -lnx -lstdc++ -lc -lgcc -lm -Wl,--end-group \
  -T$(DEVKITPRO)/libnx/switch.ld --specs=nosys.specs \
  -Wl,--allow-multiple-definition -Wl,--defsym,_DYNAMIC=0

# Two variants: full (audout path) and -DBISECT_NO_AUDIO (bisect e14).
all: $(BUILD)/$(TARGET).nro $(BUILD)/$(TARGET)-noaudio.nro

EXTRA_FLAGS := # target-specific override below for the bisect variant

$(BUILD):
	@mkdir -p $@

$(BUILD)/%.elf: $(SRC) | $(BUILD)
	@echo "++ CXX $<"
	@$(CXX) $(FLAGS) $(EXTRA_FLAGS) $(INC) -o $@ $< $(LDFLAGS)

$(BUILD)/cordial-switch-test.nro: $(BUILD)/cordial-switch-test.elf | $(BUILD) $(BUILD)/roblox-switch.nacp
	$(SWITCH_TOOLS)/elf2nro $< $@ --icon=../launcher/icon.png --nacp=$(BUILD)/roblox-switch.nacp

# bisect e14 variant
$(BUILD)/cordial-switch-test-noaudio.elf: EXTRA_FLAGS := -DBISECT_NO_AUDIO
$(BUILD)/cordial-switch-test-noaudio.nro: $(BUILD)/cordial-switch-test-noaudio.elf | $(BUILD) $(BUILD)/roblox-switch.nacp
	$(SWITCH_TOOLS)/elf2nro $< $@ --icon=../launcher/icon.png --nacp=$(BUILD)/roblox-switch.nacp

# .nacp is reused from the launcher build (title "Roblox Switch Port").
$(BUILD)/roblox-switch.nacp: ../launcher/build/roblox-switch.nacp | $(BUILD)
	@cp $< $@

clean:
	rm -f $(BUILD)/*.o $(BUILD)/*.elf $(BUILD)/*-noaudio.* $(BUILD)/$(TARGET).nro \
	      $(BUILD)/cordial-switch-test-noaudio.elf

.PHONY: all clean