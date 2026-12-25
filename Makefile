CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
BUILD := build
ifeq ($(OS),Windows_NT)
  EXE := .exe
  MKDIR := if not exist $(BUILD) mkdir $(BUILD)
  RM := rmdir /s /q $(BUILD)
else
  EXE :=
  MKDIR := mkdir -p $(BUILD)
  RM := rm -rf $(BUILD)
endif
all: $(BUILD)/ujavac$(EXE) $(BUILD)/ujvm$(EXE)
$(BUILD):
	$(MKDIR)
$(BUILD)/ujavac$(EXE): compiler/ujavac.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@
$(BUILD)/ujvm$(EXE): runtime/ujvm.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@
run-example: all
	$(BUILD)/ujavac$(EXE) examples/hello.uj $(BUILD)/hello.ujc
	$(BUILD)/ujvm$(EXE) $(BUILD)/hello.ujc
clean:
	$(RM)
.PHONY: all run-example clean
