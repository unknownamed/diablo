# 컴파일러 설정
CC = gcc
CFLAGS = -Wall -g
LDFLAGS = -lm

# 파일 설정
TARGET = build/diablo
SRC = Diablo-m-test.c

# 기본 타겟: 컴파일
all: $(TARGET)

# 컴파일 규칙
$(TARGET): $(SRC)
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

# 실행
run: $(TARGET)
	./$(TARGET)

# 정리
clean:
	rm -f $(TARGET) *.o

# .PHONY (실제 파일이 아닌 명령어들)
.PHONY: all run clean
