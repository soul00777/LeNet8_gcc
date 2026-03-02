CXX = g++
CXXFLAGS = -O3 -Wall

BUILD_DIR = build
TARGET = $(BUILD_DIR)/lenet8_app

SRCS = main.cpp fixed8.cpp global.cpp lenet8.cpp qLib8.cpp

all: clean $(TARGET)

$(TARGET): $(SRCS)
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean run