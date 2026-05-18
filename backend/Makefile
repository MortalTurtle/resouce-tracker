CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -pthread -Isrc
LDFLAGS = -lpthread

TARGET = resource-tracker
SRC_DIR = src
BUILD_DIR = build

SOURCES = $(shell find $(SRC_DIR) -name "*.cpp")
OBJECTS = $(addprefix $(BUILD_DIR)/, $(SOURCES:$(SRC_DIR)/%.cpp=%.o))

DIRS = $(sort $(dir $(OBJECTS)))

.PHONY: all clean
all: $(TARGET)

$(DIRS):
	mkdir -p $@

$(TARGET): $(OBJECTS) | $(DIRS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(DIRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)
