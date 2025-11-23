CC = gcc
CFLAGS = -Wall -Wextra -I./include
LDFLAGS = -lraylib

SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
TARGET = tower_defense

# Détection du système d'exploitation
UNAME_S := $(shell uname -s)

# Configuration pour macOS
ifeq ($(UNAME_S),Darwin)
    # Vérifier si Homebrew est installé
    BREW := $(shell command -v brew 2> /dev/null)
    ifdef BREW
        RAYLIB_PATH := $(shell brew --prefix raylib 2>/dev/null)
        ifneq ($(RAYLIB_PATH),)
            CFLAGS += -I$(RAYLIB_PATH)/include
            LDFLAGS += -L$(RAYLIB_PATH)/lib
        endif
    endif
endif

# Configuration pour Linux
ifeq ($(UNAME_S),Linux)
    LDFLAGS += -lGL -lm -lpthread -ldl -lrt -lX11
endif

# Configuration pour Windows (MinGW)
ifeq ($(OS),Windows_NT)
    TARGET = tower_defense.exe
    LDFLAGS += -lopengl32 -lgdi32 -lwinmm
endif

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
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