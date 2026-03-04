OUTPUT_DIR ?= ../bin

.PHONY: all clean openssl libc objc directories

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
    TARGETS = libc objc
    # Only build openssl if available
    ifneq ($(shell pkg-config --exists openssl 2>/dev/null && echo yes),)
        TARGETS += openssl
    endif
else
    TARGETS = libc openssl
endif

all: directories $(TARGETS)

directories:
	mkdir -p $(OUTPUT_DIR)

openssl:
	@echo "Building OpenSSL test application..."
	$(MAKE) -C openssl
	mv openssl/main $(OUTPUT_DIR)/openssl

libc:
	@echo "Building libc test application..."
	$(MAKE) -C libc
	mv libc/main $(OUTPUT_DIR)/libc

objc:
ifeq ($(UNAME_S),Darwin)
	@echo "Building Objective-C test application..."
	$(MAKE) -C objc
	mv objc/main $(OUTPUT_DIR)/objc
endif

clean:
	rm -rf $(OUTPUT_DIR)
	$(MAKE) -C openssl clean || true
	$(MAKE) -C libc clean || true
	$(MAKE) -C objc clean || true

list:
	@echo "Available test binaries:"
	@ls -lh $(OUTPUT_DIR)/ 2>/dev/null || echo "No binaries built yet. Run 'make all'"
