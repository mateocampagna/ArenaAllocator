CC := cc
CMAKE := cmake
BUILD_DIR := build

.PHONY: all build clean run

all: build

build:
	@mkdir -p $(BUILD_DIR)
	$(CMAKE) -S . -B $(BUILD_DIR)
	$(CMAKE) --build $(BUILD_DIR) -- -j

run: build
	./$(BUILD_DIR)/arena-allocator

clean:
	rm -rf $(BUILD_DIR)
