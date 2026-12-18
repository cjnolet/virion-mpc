CXX ?= c++
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Werror -pedantic
CPPFLAGS += -Iinclude

.PHONY: all test demo clean
all: build/engine-test build/render-demo

build:
	mkdir -p $@

build/engine-test: tests/engine_test.cpp include/virion/engine.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

build/render-demo: tools/render_demo.cpp include/virion/engine.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

test: build/engine-test
	./build/engine-test

demo: build/render-demo
	./build/render-demo build/virion-demo.wav

clean:
	rm -rf build
