CC := cc
CFLAGS := -std=c11 -Wall -Wextra -O2 -D_GNU_SOURCE -Isrc/include
APP := src/app/main.c
LIB_SRCS := src/lib/input.c src/lib/row.c src/lib/table.c src/lib/meta.c src/lib/statement.c
OBJS := $(LIB_SRCS:.c=.o) src/app/main.o
OUT_DIR := output
BIN := $(OUT_DIR)/main

.PHONY: all clean run test

all: $(BIN)

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

$(BIN): $(OUT_DIR) $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

src/lib/%.o: src/lib/%.c
	$(CC) $(CFLAGS) -c $< -o $@

src/app/%.o: src/app/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	$(BIN)

test: $(BIN)
	chmod +x run_tests.sh
	./run_tests.sh

clean:
	rm -f $(OBJS) $(BIN)
	rmdir $(OUT_DIR) 2>/dev/null || true


