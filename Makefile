CC = gcc
CFLAGS = -Wall -Wextra -I./include
LDFLAGS = -lraylib

SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
TARGET = tower_defense

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
    BREW := $(shell command -v brew 2> /dev/null)
    ifdef BREW
        RAYLIB_PATH := $(shell brew --prefix raylib 2>/dev/null)
        ifneq ($(RAYLIB_PATH),)
            CFLAGS += -I$(RAYLIB_PATH)/include
            LDFLAGS := -L$(RAYLIB_PATH)/lib $(LDFLAGS)
        endif
    endif
endif

ifeq ($(UNAME_S),Linux)
    LDFLAGS += -lGL -lm -lpthread -ldl -lrt -lX11
endif

ifeq ($(OS),Windows_NT)
    TARGET = tower_defense.exe
    LDFLAGS += -lopengl32 -lgdi32 -lwinmm
endif

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Ajouter les dépendances des headers
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(wildcard $(INCLUDE_DIR)/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: all
	./$(TARGET)

info:
	@echo "Système détecté: $(UNAME_S)"
	@echo "Compilateur: $(CC)"
	@echo "CFLAGS: $(CFLAGS)"
	@echo "LDFLAGS: $(LDFLAGS)"

.PHONY: all clean run info