# Makefile for RPG Lab
# 
# This Makefile automates compilation of the RPG game.
# 
# Usage:
#   make           - Compile the entire project
#   make clean     - Remove all compiled files
#   make rebuild   - Clean and rebuild from scratch

# Compiler and compiler flags
CXX = g++
CXXFLAGS = -std=c++98 -Wall -g
SRC_DIR = src
INC_DIR = include
OUT_DIR = bin
OBJ_DIR = obj

# Executable name
EXECUTABLE = rpg_game
TEST_EXECUTABLE = test_inventory

# Source files (all .cpp files)
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/Character.cpp \
          $(SRC_DIR)/Player.cpp \
          $(SRC_DIR)/Monster.cpp \
          $(SRC_DIR)/Item.cpp \
          $(SRC_DIR)/Room.cpp \
          $(SRC_DIR)/Game.cpp

# Object files (in obj folder)
OBJECTS = $(addprefix $(OBJ_DIR)/,$(notdir $(SOURCES:.cpp=.o)))

# Header files (for dependency tracking)
HEADERS = $(INC_DIR)/Character.h \
          $(INC_DIR)/Player.h \
          $(INC_DIR)/Monster.h \
          $(INC_DIR)/Item.h \
          $(INC_DIR)/Room.h \
          $(INC_DIR)/Game.h

# Default target - builds the executable
all: $(EXECUTABLE)

# Build test executable
test: $(TEST_EXECUTABLE)

# Link object files into executable
$(EXECUTABLE): $(OBJECTS)
	@mkdir -p $(OUT_DIR)
	@echo "Linking..."
	$(CXX) -o $(OUT_DIR)/$@ $^
	@echo "Build complete! Run with: ./$(OUT_DIR)/$(EXECUTABLE)"

# Build test executable
$(TEST_EXECUTABLE): $(OBJ_DIR)/test_inventory.o $(OBJ_DIR)/Item.o $(OBJ_DIR)/Character.o
	@mkdir -p $(OUT_DIR)
	@echo "Compiling test executable..."
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -o $(OUT_DIR)/$@ $^
	@echo "Test build complete! Run with: ./$(OUT_DIR)/$(TEST_EXECUTABLE)"

# Compile .cpp files into .o object files in obj folder
# Pattern rule: %.o matches any .o file, %.cpp matches corresponding .cpp file
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS)
	@mkdir -p $(OBJ_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

# Clean up compiled files
clean:
	@echo "Cleaning build files..."
	rm -rf $(OBJ_DIR) $(OUT_DIR) $(SRC_DIR)/*.o
	@echo "Clean complete!"

# Rebuild from scratch
rebuild: clean all

# Help target - show available commands
help:
	@echo "Available targets:"
	@echo "  make          - Build the project (default)"
	@echo "  make clean    - Remove compiled files"
	@echo "  make rebuild  - Clean and rebuild"
	@echo "  make help     - Show this help message"

# Phony targets (not real files)
.PHONY: all clean rebuild help run test

run: $(EXECUTABLE)
	./$(OUT_DIR)/$(EXECUTABLE)





# Dependencies (which .cpp files include which .h files)
# These are handled by the pattern rule above