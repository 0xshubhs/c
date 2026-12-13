CC = clang
CFLAGS = -Wall -Wextra -g

SOURCES = $(wildcard basics/*.c shell/*.c editor/*.c http/*.c)
PROGRAMS = $(patsubst %.c,out/%,$(SOURCES))

all: $(PROGRAMS)

out/%: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf out/basics out/shell out/editor out/http

.PHONY: all clean
