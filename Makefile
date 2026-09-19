# C Primer Plus 全语法演示项目 —— Makefile
#
# 目标：
#   make        编译生成 cpp_demo.exe
#   make run    编译并运行
#   make clean  清理编译产物

CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude
LDLIBS  = -lm

SRCS    = $(wildcard src/*.c)
OBJS    = $(SRCS:.c=.o)
TARGET  = cpp_demo.exe

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

%.o: %.c include/demo.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

# clean 兼容 Windows（cmd）与 Unix（sh）两种环境
clean:
	del /q src\*.o $(TARGET) 2>nul || rm -f src/*.o $(TARGET)

.PHONY: run clean
