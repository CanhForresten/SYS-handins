# === Compiler and flags ===
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

# === Directories ===
SRC_DIRS := mulCars MulCarsWithLim OneCar
BIN_DIR := build/bin

# === Targets ===
TARGETS := $(BIN_DIR)/mulCars $(BIN_DIR)/MulCarsWithLim $(BIN_DIR)/OneCar

# === Default rule ===
all: $(TARGETS)

# === Build rules for each executable ===
$(BIN_DIR)/mulCars: $(wildcard mulCars/*.cpp) $(wildcard mulCars/*.h) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) mulCars/*.cpp -o $@

$(BIN_DIR)/MulCarsWithLim: $(wildcard MulCarsWithLim/*.cpp) $(wildcard MulCarsWithLim/*.h) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) MulCarsWithLim/*.cpp -o $@

$(BIN_DIR)/OneCar: $(wildcard OneCar/*.cpp) $(wildcard OneCar/*.h) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) OneCar/*.cpp -o $@