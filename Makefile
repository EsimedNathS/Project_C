CC = gcc
TARGET = shootemup
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include

SOURCES = $(SRC_DIR)/core/main.c $(SRC_DIR)/entities/player.c $(SRC_DIR)/entities/bullet.c $(SRC_DIR)/entities/enemy.c $(SRC_DIR)/entities/powerup.c $(SRC_DIR)/entities/boss.c $(SRC_DIR)/ui/hud.c $(SRC_DIR)/ui/menu.c $(SRC_DIR)/graphics/particles.c $(SRC_DIR)/graphics/background.c $(SRC_DIR)/audio/audio.c

OBJECTS = $(BUILD_DIR)/main.o $(BUILD_DIR)/player.o $(BUILD_DIR)/bullet.o $(BUILD_DIR)/enemy.o $(BUILD_DIR)/powerup.o $(BUILD_DIR)/boss.o $(BUILD_DIR)/hud.o $(BUILD_DIR)/menu.o $(BUILD_DIR)/particles.o $(BUILD_DIR)/background.o $(BUILD_DIR)/audio.o

CFLAGS = -Wall -Wextra -I$(INCLUDE_DIR) -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(BUILD_DIR)/main.o: $(SRC_DIR)/core/main.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/player.o: $(SRC_DIR)/entities/player.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/bullet.o: $(SRC_DIR)/entities/bullet.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/enemy.o: $(SRC_DIR)/entities/enemy.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/powerup.o: $(SRC_DIR)/entities/powerup.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/boss.o: $(SRC_DIR)/entities/boss.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/hud.o: $(SRC_DIR)/ui/hud.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/menu.o: $(SRC_DIR)/ui/menu.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/particles.o: $(SRC_DIR)/graphics/particles.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/background.o: $(SRC_DIR)/graphics/background.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/audio.o: $(SRC_DIR)/audio/audio.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

run: all
	./$(TARGET)

.PHONY: all clean run
