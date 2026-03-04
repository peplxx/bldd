CC = clang
CFLAGS = -Wall -Wextra
TARGET = main
FRAMEWORKS = -framework Foundation

all: $(TARGET)

$(TARGET): main.m
	$(CC) $(CFLAGS) -o $(TARGET) main.m $(FRAMEWORKS)

clean:
	rm -f $(TARGET)
