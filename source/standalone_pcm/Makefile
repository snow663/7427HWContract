CROSS ?= m68hc11-
BUILD := build
IMAGE := $(BUILD)/7427-bringup

.DELETE_ON_ERROR:
.PHONY: all check clean
all: $(IMAGE).elf $(IMAGE).s19 $(IMAGE).bin $(IMAGE).lst

$(BUILD):
	mkdir -p $@

$(BUILD)/startup.o: startup.s registers.inc reference.inc sync_plan.inc | $(BUILD)
	$(CROSS)as -m68hc11 --short-branches --fatal-warnings -o $@ $<

$(IMAGE).elf: $(BUILD)/startup.o pcm7427.ld
	$(CROSS)ld --fatal-warnings -T pcm7427.ld -Map $(IMAGE).map -o $@ $<

$(IMAGE).s19: $(IMAGE).elf
	$(CROSS)objcopy -O srec $< $@

$(IMAGE).bin: $(IMAGE).elf
	$(CROSS)objcopy -O binary --gap-fill 0xff $< $@

$(IMAGE).lst: $(IMAGE).elf
	$(CROSS)objdump -d -h -t $< > $@

check: all
	python3 check_reference.py

clean:
	rm -rf $(BUILD)
