.DEFAULT_GOAL := all

CPPFLAGS += -Iinclude
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic

KAYNAKLAR := $(wildcard src/*.cpp)
NESNELER := $(patsubst src/%.cpp,lib/%.o,$(KAYNAKLAR))
BAGIMLILIKLAR := $(NESNELER:.o=.d)

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /D /C
HEDEF := bin/odev2.exe
CALISTIR := .\bin\odev2.exe
LDLIBS += -static
else
HEDEF := bin/odev2
CALISTIR := ./bin/odev2
endif

.PHONY: all build run clean
.DELETE_ON_ERROR:

all: run

build: $(HEDEF)

run: $(HEDEF)
	@$(CALISTIR)

$(HEDEF): $(NESNELER) | bin
	$(CXX) $(LDFLAGS) -o $@ $(NESNELER) $(LDLIBS)

lib/%.o: src/%.cpp | lib
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

bin lib:
ifeq ($(OS),Windows_NT)
	@if not exist "$@" mkdir "$@"
else
	@mkdir -p "$@"
endif

clean:
ifeq ($(OS),Windows_NT)
	@if exist "lib\*.o" del /q "lib\*.o"
	@if exist "lib\*.d" del /q "lib\*.d"
	@if exist "bin\odev2.exe" del /q "bin\odev2.exe"
else
	$(RM) $(NESNELER) $(BAGIMLILIKLAR) $(HEDEF)
endif

-include $(BAGIMLILIKLAR)
