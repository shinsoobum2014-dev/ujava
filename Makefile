CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
BIN = build

all: $(BIN)/ujavac $(BIN)/ujvm

$(BIN):
	mkdir -p $(BIN)

$(BIN)/ujavac: compiler/ujavac.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/ujvm: runtime/ujvm.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

run-example: all
	$(BIN)/ujavac examples/hello.uj $(BIN)/hello.ujc
	$(BIN)/ujvm $(BIN)/hello.ujc

clean:
	rm -rf $(BIN)

.PHONY: all run-example clean
