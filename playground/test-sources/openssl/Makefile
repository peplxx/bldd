CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = main

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    CXX = clang++
endif

OPENSSL_CFLAGS := $(shell pkg-config --cflags openssl 2>/dev/null)
OPENSSL_LIBS := $(shell pkg-config --libs openssl 2>/dev/null)

ifeq ($(OPENSSL_LIBS),)
    OPENSSL_LIBS = -lssl -lcrypto
endif

LDFLAGS = $(OPENSSL_LIBS)

all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) $(OPENSSL_CFLAGS) -o $(TARGET) main.cpp $(LDFLAGS)

clean:
	rm -f $(TARGET)
