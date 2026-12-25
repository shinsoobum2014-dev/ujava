CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
BUILD := build
all: $(BUILD)/ujavac $(BUILD)/ujvm
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/ujavac: compiler/ujavac.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@
$(BUILD)/ujvm: runtime/ujvm.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@
run-example: all
	$(BUILD)/ujavac examples/hello.uj $(BUILD)/hello.ujc
	$(BUILD)/ujvm $(BUILD)/hello.ujc
clean:
	rm -rf $(BUILD)
.PHONY: all run-example clean
