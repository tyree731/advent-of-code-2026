##advent-of-code-2026 Makefile: usage: make <command> [BUILD_TYPE=Release|Debug]
##
##Commands:

.DEFAULT_GOAL := help

BUILD_TYPE ?= Release
BUILD_LOG := build/build.log
TEST_DIRS = $(wildcard libs/*/build/$(BUILD_TYPE) days/*/build/$(BUILD_TYPE))

.PHONY: build test help

##  build:        build every workspace package (tests are compiled but not run)
build:
	conan workspace build --build=missing -s build_type=$(BUILD_TYPE)

##  test:         build quietly (log shown only on failure), then run every package's unit tests
test:
	@mkdir -p $(dir $(BUILD_LOG))
	@conan workspace build --build=missing -s build_type=$(BUILD_TYPE) \
		> $(BUILD_LOG) 2>&1 || { cat $(BUILD_LOG); exit 1; }
	@status=0; for dir in $(TEST_DIRS); do \
		if [ -f $$dir/CTestTestfile.cmake ]; then ctest --test-dir $$dir --output-on-failure || status=1; fi; \
	done; exit $$status

##  help:         show this help
help:
	@fgrep -h "##" $(MAKEFILE_LIST) | fgrep -v fgrep | sed -e 's/\\$$//' | sed -e 's/.*##//'
