.PHONY: all run clean

CC=g++
STD=-std=c++11
WFLAGS=-Wall -Wextra
SFLAGS= # Special flags
APPNAME=main
BUILD=build

all: $(APPNAME)

$(APPNAME): main.cpp | $(BUILD)
	$(CC) $(STD) $(WFLAGS) $(SFLAGS) -g -I. main.cpp -o $(APPNAME)

$(BUILD):
	mkdir -p $@

run:
	./$(APPNAME)

clean:
	rm -rf $(BUILD) $(APPNAME)
