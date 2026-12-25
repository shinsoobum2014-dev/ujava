CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
BUILD := build

all: $(BUILD)/ujavac $(BUILD)/ujvm $(BUILD)/libujdb.a

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/ujavac: compiler/ujavac.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/ujvm: runtime/ujvm.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/ujdb.o: database/ujdb.c database/ujdb.h | $(BUILD)
	$(CC) $(CFLAGS) -c database/ujdb.c -o $@

$(BUILD)/libujdb.a: $(BUILD)/ujdb.o
	ar rcs $@ $<

$(BUILD)/test_ujdb: tests/test_ujdb.c $(BUILD)/ujdb.o
	$(CC) $(CFLAGS) tests/test_ujdb.c $(BUILD)/ujdb.o -o $@

$(BUILD)/ujdb_demo: examples/ujdb_demo.c $(BUILD)/ujdb.o
	$(CC) $(CFLAGS) examples/ujdb_demo.c $(BUILD)/ujdb.o -o $@

test: $(BUILD)/test_ujdb
	$(BUILD)/test_ujdb

run-ujdb-demo: $(BUILD)/ujdb_demo
	$(BUILD)/ujdb_demo

run-example: all
	$(BUILD)/ujavac examples/hello.uj $(BUILD)/hello.ujc
	$(BUILD)/ujvm $(BUILD)/hello.ujc

clean:
	rm -rf $(BUILD)

.PHONY: all test run-ujdb-demo run-example clean
