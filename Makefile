##advent-of-code-2026 Makefile: usage: make <command> [BUILD_TYPE=release|debug]
##
##Commands:

.DEFAULT_GOAL := help

BUILD_TYPE ?= release
BUILD_DIR := build/$(BUILD_TYPE)
# DAY=2 or DAY=02 -> day02 (awk, because sh's printf rejects 08 and 09)
DAY_NAME = day$(shell echo $(DAY) | awk '{printf "%02d", $$1}')
PART ?= 1
INPUT ?= test.txt
LLVM_BIN := /opt/homebrew/opt/llvm/bin
SOURCES = $(shell find libs days -name '*.cpp' -o -name '*.h')

.PHONY: help setup build test run lint fmt clean

# Configure the build directory the first time it's needed (Meson reconfigures itself after that)
$(BUILD_DIR)/build.ninja:
	meson setup --reconfigure $(BUILD_DIR) --buildtype=$(BUILD_TYPE)

##  setup:        (re)configure the build directory
setup:
	meson setup --reconfigure $(BUILD_DIR) --buildtype=$(BUILD_TYPE)

##  build:        build everything
build: $(BUILD_DIR)/build.ninja
	meson compile -C $(BUILD_DIR)

##  test:         build quietly, then run all unit tests
test: $(BUILD_DIR)/build.ninja
	@meson compile -C $(BUILD_DIR) > build/make.log 2>&1 || { cat build/make.log; exit 1; }
	@meson test -C $(BUILD_DIR) --no-rebuild --print-errorlogs

##  run:          build quietly, then run a day: make run DAY=2 [PART=2] [INPUT=input.txt]
run: $(BUILD_DIR)/build.ninja
	@test -n "$(DAY)" || { echo "usage: make run DAY=2 [PART=2] [INPUT=input.txt]"; exit 1; }
	@meson compile -C $(BUILD_DIR) > build/make.log 2>&1 || { cat build/make.log; exit 1; }
	@$(BUILD_DIR)/days/$(DAY_NAME)/$(DAY_NAME) --part $(PART) < days/$(DAY_NAME)/$(INPUT)

##  lint:         run clang-tidy and check formatting on libs/ and days/ (fails if either fails)
lint: $(BUILD_DIR)/build.ninja
	@status=0; \
	$(LLVM_BIN)/run-clang-tidy -clang-tidy-binary $(LLVM_BIN)/clang-tidy -p $(BUILD_DIR) -quiet '/(libs|days)/' || status=1; \
	$(LLVM_BIN)/clang-format --dry-run --Werror $(SOURCES) || status=1; \
	exit $$status

##  fmt:          reformat libs/ and days/ in place
fmt:
	@$(LLVM_BIN)/clang-format -i $(SOURCES)

##  clean:        delete the build directory
clean:
	rm -rf $(BUILD_DIR)

##  help:         show this help
help:
	@fgrep -h "##" $(MAKEFILE_LIST) | fgrep -v fgrep | sed -e 's/\\$$//' | sed -e 's/.*##//'
