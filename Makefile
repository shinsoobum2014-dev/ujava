CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
BUILD := build
EXE ?=

all: $(BUILD)/ujavac$(EXE) $(BUILD)/ujvm$(EXE) $(BUILD)/ujava$(EXE) $(BUILD)/libujdb.a

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/ujavac$(EXE): compiler/ujavac.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/ujvm$(EXE): runtime/ujvm.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/ujdb.o: database/ujdb.c database/ujdb.h | $(BUILD)
	$(CC) $(CFLAGS) -c database/ujdb.c -o $@

$(BUILD)/libujdb.a: $(BUILD)/ujdb.o
	ar rcs $@ $<

$(BUILD)/ujava$(EXE): tools/ujava.c $(BUILD)/ujdb.o
	$(CC) $(CFLAGS) tools/ujava.c $(BUILD)/ujdb.o -o $@

$(BUILD)/test_ujdb$(EXE): tests/test_ujdb.c $(BUILD)/ujdb.o
	$(CC) $(CFLAGS) tests/test_ujdb.c $(BUILD)/ujdb.o -o $@

$(BUILD)/ujdb_demo$(EXE): examples/ujdb_demo.c $(BUILD)/ujdb.o
	$(CC) $(CFLAGS) examples/ujdb_demo.c $(BUILD)/ujdb.o -o $@

test: $(BUILD)/test_ujdb$(EXE)
	$(BUILD)/test_ujdb$(EXE)

test-cli: $(BUILD)/ujava$(EXE)
	$(BUILD)/ujava$(EXE) --version

run-ujdb-demo: $(BUILD)/ujdb_demo$(EXE)
	$(BUILD)/ujdb_demo$(EXE)

run-example: all
	$(BUILD)/ujavac$(EXE) examples/hello.uj $(BUILD)/hello.ujc
	$(BUILD)/ujvm$(EXE) $(BUILD)/hello.ujc

clean:
	rm -rf $(BUILD)

.PHONY: all test test-cli run-ujdb-demo run-example clean
