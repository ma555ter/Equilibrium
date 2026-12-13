CC = gcc
CFLAGS = -O3 -Wall -Wextra -lm
TARGET = bin/equilibrium

all: $(TARGET)

$(TARGET): src/main.c
	mkdir -p bin
	$(CC) $(CFLAGS) src/main.c -o $(TARGET)

run: $(TARGET)
	./$(TARGET)
	python3 scripts/plot_3d.py

web:
	open web/index.html

clean:
	rm -rf bin *.csv *.png
