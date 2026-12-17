.PHONY: all bin build run clean asan msan

CC=gcc
STD=-std=c17
WFLAGS=-Wall -Wextra -D_POSIX_C_SOURCE=200809L
SFLAGS=
APPNAME=program
LIBS= -pthread -lrt

# Directorios
BIN   = bin
BUILD = build
SRC   = .
INC   = .

DIRS = $(shell find -L $(SRC) -type d)
FSOURCE = $(wildcard $(DIRS:%=%/*.c))
FHEADER = $(wildcard $(INC)/*.h)
FOBJECT = $(FSOURCE:$(SRC)/%.c=$(BUILD)/%.o)

all: $(BIN)/$(APPNAME)

$(BIN)/$(APPNAME): $(FOBJECT) | bin
	$(CC) $(FOBJECT) -o $@ $(LIBS) -g

$(BUILD)/%.o: $(SRC)/%.c $(FHEADER) | build
	$(CC) $(STD) $(WFLAGS) -g -I$(INC) -c $< -o $@

$(BIN)/pipeleak/testpipeleak: pipeleak/testpipeleak/unit_tests.c | $(BIN)/pipeleak
	$(CC) $(STD) $(WFLAGS) -g $< -o $@

$(BIN):
	mkdir -p $@

$(BIN)/pipeleak:
	mkdir -p $@

$(BUILD):
	mkdir -p $@

run:
	./$(BIN)/$(APPNAME) $(N) $(M) $(K_MIN) $(K_MAX) $(T_MIN) $(T_MAX) $(Q) $(T_MAX_BUS)

clean:
	rm -rf $(BIN) $(BUILD)

asan: $FLAGS += -fsanitize=address
asan: $(BIN)/$(APPNAME)

msan: $FLAGS += -fsanitize=memory
msan: CC = clang
msan: $(BIN)/$(APPNAME) 
