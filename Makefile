CLANG ?= clang
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic

.PHONY: test ir
test: build/test-O0 build/test-O2
	./build/test-O0
	./build/test-O2

ir: build/clip-O0.ll build/clip-O2.ll

build/test-%: clipping/clip.c clipping/clip.h clipping/test_clip.c | build
	$(CLANG) $(CFLAGS) -$* clipping/clip.c clipping/test_clip.c -o $@

build/clip-%.ll: clipping/clip.c clipping/clip.h | build
	$(CLANG) $(CFLAGS) -$* -S -emit-llvm $< -o $@

build:
	mkdir -p build
