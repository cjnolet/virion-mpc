CXX ?= c++
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Werror -pedantic
CPPFLAGS += -Iinclude

.PHONY: all test demo clean
HEADERS := $(wildcard include/virion/*.hpp)
all: build/engine-test build/features-test build/preset-test build/sysex-test build/render-demo build/preset-tool

build:
	mkdir -p $@

build/engine-test: tests/engine_test.cpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

build/features-test: tests/features_test.cpp tests/allocation_probe.cpp tests/allocation_probe.hpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< tests/allocation_probe.cpp -o $@

build/preset-test: tests/preset_test.cpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

build/sysex-test: tests/sysex_test.cpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

build/render-demo: tools/render_demo.cpp tools/patch_files.hpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

build/preset-tool: tools/preset_tool.cpp tools/patch_files.hpp $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

test: build/engine-test build/features-test build/preset-test build/sysex-test build/render-demo build/preset-tool
	./build/engine-test
	./build/features-test
	./build/preset-test
	./build/sysex-test
	python3 tests/cli_test.py

demo: build/render-demo
	./build/render-demo build/virion-engine-pad.wav pad
	./build/render-demo build/virion-engine-pluck.wav pluck
	./build/render-demo build/virion-engine-motion.wav motion

clean:
	rm -rf build
