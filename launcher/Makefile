ifeq ($(strip $(DEVKITPRO)),)
$(error DEVKITPRO is not defined)
endif
include $(DEVKITPRO)/devkitA64.mk

TARGET := roblox-switch
BUILD_DIR := build
SOURCE_DIR := source

LIBNX_DIR := $(DEVKITPRO)/libnx

all: $(BUILD_DIR)/$(TARGET).nro

$(BUILD_DIR)/$(TARGET).nro: $(BUILD_DIR)/$(TARGET).elf
	nodepad -o $@ $< -d $(BUILD_DIR) -i icon.png -p $(BUILD_DIR)/$(TARGET).nacp

$(BUILD_DIR)/$(TARGET).nacp:
	@mkdir -p $(BUILD_DIR)
	@nacp-gen --name="Roblox Switch Port" --author="Switch Port" --version="1.0.0" $@

$(BUILD_DIR)/$(TARGET).elf: $(BUILD_DIR)/$(TARGET).nacp $(BUILD_DIR)/main.o
	@$(CPP) -L$(DEVKITPRO)/libnx/lib -o $@ $(BUILD_DIR)/main.o -Wl,--start-group -lnx -lstdc++ -lc -lgcc -lm -Wl,--end-group -T$(DEVKITPRO)/libnx/switch.ld --specs=nosys.specs -Wl,--allow-multiple-definition -Wl,--defsym,_DYNAMIC=0

$(BUILD_DIR)/main.o: $(SOURCE_DIR)/main.cpp
	@mkdir -p $(BUILD_DIR)
	@$(CPP) -I$(LIBNX_DIR)/include -I$(DEVKITPRO)/devkitA64/include -O2 -std=c++17 -fno-rtti -fno-exceptions -march=armv8-a -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET).nro

.PHONY: all clean
