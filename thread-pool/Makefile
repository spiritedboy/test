# 编译器设置
CC = g++
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lpthread

# 目标程序名称
TARGET = threadpool_demo

# 源文件和对象文件
SRCS = main.cpp threadpool.cpp
OBJS = $(SRCS:.cpp=.o)

# 默认目标
all: $(TARGET)

# 链接目标程序
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# 编译源文件为对象文件
%.o: %.cpp threadpool.h
	$(CC) $(CFLAGS) -c $< -o $@

# 清理编译生成的文件
clean:
	rm -f $(OBJS) $(TARGET)

# 运行程序
run: all
	./$(TARGET)

.PHONY: all clean run
