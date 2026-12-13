CC = clang
CFLAGS = -Wall -Wextra -g

all: out/main out/starter

out/%: %.c
	@mkdir -p out
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f out/

.PHONY: all clean
