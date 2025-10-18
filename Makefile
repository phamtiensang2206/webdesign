CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Wpedantic
LDFLAGS := 

SRC_DIR := src
INC_DIR := include
BIN_DIR := bin
TARGET := $(BIN_DIR)/temp_app

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BIN_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -I$(INC_DIR) -MMD -MP -c $< -o $@

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

.PHONY: all clean run

all: $(TARGET)

run: $(TARGET)
	$(TARGET) data/sample_temps.csv --sort asc --window 3

clean:
	rm -rf $(BIN_DIR)/*.o $(BIN_DIR)/*.d $(TARGET)

-include $(DEPS)
