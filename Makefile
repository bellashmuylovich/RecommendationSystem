CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2

TARGET := rs_demo
SRC_DIR := src

SRCS := $(SRC_DIR)/main.cpp \
        $(SRC_DIR)/Movie.cpp \
        $(SRC_DIR)/RSUser.cpp \
        $(SRC_DIR)/RecommenderSystem.cpp \
        $(SRC_DIR)/RecommenderSystemLoader.cpp \
        $(SRC_DIR)/RSUsersLoader.cpp

OBJS := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Compile any .cpp in src/ into a corresponding .o in src/
$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
