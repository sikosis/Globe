INSTALL_DIR ?= /boot/home/config/non-packaged/bin
CXX ?= c++

.PHONY: all install hpkg test clean

all:
	$(MAKE) -C src

install: all
	$(MAKE) -C src install INSTALL_DIR="$(INSTALL_DIR)"

hpkg:
	@command -v package >/dev/null 2>&1 || { \
		echo "Run make hpkg on Haiku with the package tool installed." >&2; \
		exit 1; \
	}
	$(MAKE) -C src hpkg

test:
	$(CXX) -std=c++17 -Wall -Wextra -Isrc \
		tests/SyntaxHighlighterTest.cpp src/SyntaxHighlighter.cpp \
		-o tests/syntax_highlighter_test
	./tests/syntax_highlighter_test
	$(CXX) -std=c++17 -Wall -Wextra -Isrc \
		tests/TagToolsTest.cpp src/TagTools.cpp \
		-o tests/tag_tools_test
	./tests/tag_tools_test
	$(CXX) -std=c++17 -Wall -Wextra -Isrc \
		tests/RemoteTransferTest.cpp src/RemoteTransfer.cpp \
		-o tests/remote_transfer_test
	./tests/remote_transfer_test

clean:
	$(MAKE) -C src clean
	rm -f tests/syntax_highlighter_test tests/tag_tools_test \
		tests/remote_transfer_test
