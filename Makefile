.PHONY: all run clean debug
.SILENT: run 

CC:=gcc
CFLAGS+=-Wall -Wextra -pedantic -g

SRCS:=$(wildcard *.c)
HDRS:=$(wildcard *.h)
OBJS:=$(SRCS:.c=.o)

BIN:=rand_img_gen
IMG:=test.bmp
ARGS?=$(IMG) 2 2

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJS): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -c $^ -o $@

r run: $(BIN)
	./$(BIN) $(ARGS)

cl clean:
	rm -rf $(OBJS) $(BIN) $(IMG)

d debug:
	$(info --- DEBUGGING ---)
	$(info SRCS is "$(SRCS)")
	$(info HDRS is "$(HDRS)")
	$(info OBJS is "$(OBJS)")
	$(info BIN is "$(BIN)")
