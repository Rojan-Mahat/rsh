CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Werror
CPPFLAGS = -Ishell-components/include

.PHONY: all
all: build/rsh build/mycat build/myhead


build:
	mkdir -p $@

build/rsh: build/rsh.o  build/lineReader.o build/tokenizer.o build/runner.o build/builtins.o build/path_resolver.o
	$(CC) $^ -o $@

build/rsh.o: myshell/rsh.c shell-components/include/shell.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/lineReader.o: shell-components/line-reader/lineReader.c shell-components/include/shell.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/tokenizer.o: shell-components/tokenizer/tokenize.c shell-components/include/shell.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/runner.o: shell-components/executor/runner.c shell-components/include/shell.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/builtins.o: shell-components/builtins/builtins.c shell-components/include/shell.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

build/path_resolver.o: shell-components/path-resolver/path_resolver.c shell-components/include/shell.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@





build/mycat: build/mycat.o
	$(CC) $^ -o $@

build/mycat.o: linux-utilities/mycat/mycat.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@




build/myhead: build/myhead.o
	$(CC) $^ -o $@

build/myhead.o: linux-utilities/myhead/myhead.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@


.PHONY: clean
clean: 
	rm -f build/*.o build/rsh build/mycat build/myhead

