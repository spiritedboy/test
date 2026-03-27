# Makefile for libevent C++11 echo server
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
LIBS = -levent -lpthread

# 假设你的源文件是 main.cpp，目标是 main
TARGET = main
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)

.PHONY: all clean debug release

all: release

release: CXXFLAGS += -DNDEBUG
release: $(TARGET)

debug: CXXFLAGS += -g -O0 -DDEBUG
debug: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)