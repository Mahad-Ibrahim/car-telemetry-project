CFLAGS := -Wall -Wextra -g -fsanitize=address,undefined

.PHONY: all esp can clean

all: cantest fake_esp

esp: fake_esp

can: cantest

clean:
	rm -rf cantest fake_esp
