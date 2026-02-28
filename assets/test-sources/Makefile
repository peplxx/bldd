OUTPUT_DIR = ../bin
.PHONY: all clean openssl libc

all: directories openssl libc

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


clean:
	rm -rf $(OUTPUT_DIR)
	$(MAKE) -C openssl clean
	$(MAKE) -C libc clean

list:
	@echo "Available test binaries:"
	@ls -lh $(OUTPUT_DIR)/ 2>/dev/null || echo "No binaries built yet. Run 'make all'"
