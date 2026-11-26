CC = gcc
CFLAGS ?= -Wall -Wextra -std=c11 -g
LDFLAGS ?=

TARGET = minerobot
TARGET_GUI = minerobot_gui

SRC_COMMON = \
	main.c \
	model.c \
	robot.c \
	policy.c \
	controller.c \
	view_cli.c

SRC_GUI = \
	$(SRC_COMMON) \
	view_gui.c

SDL_CFLAGS := $(shell pkg-config --cflags sdl2)
SDL_LIBS := $(shell pkg-config --libs sdl2)

all: $(TARGET)

$(TARGET): $(SRC_COMMON)
	$(CC) $(CFLAGS) -o $@ $(SRC_COMMON) $(LDFLAGS)

gui: CFLAGS += $(SDL_CFLAGS) -DWITH_GUI
gui: LDFLAGS += $(SDL_LIBS)
gui: $(SRC_GUI)
	$(CC) $(CFLAGS) -o $(TARGET_GUI) $(SRC_GUI) $(LDFLAGS)

clean:
	rm -f $(TARGET) $(TARGET_GUI) *.o

.PHONY: all gui clean
