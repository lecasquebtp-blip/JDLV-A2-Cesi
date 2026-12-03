all: main

CXX = clang++
override CXXFLAGS += -std=c++17 -DWITH_SFML -pthread -g -Wmost -Werror
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

SRCS = $(shell find . \( -name '.ccls-cache' -o -name 'cmake-build-*' \) -type d -prune -o -type f -name '*.cpp' -print | sed -e 's/ /\\ /g')
HEADERS = $(shell find . \( -name '.ccls-cache' -o -name 'cmake-build-*' \) -type d -prune -o -type f -name '*.h' -print)

main: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o "$@" $(LDLIBS)

main-debug: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -U_FORTIFY_SOURCE -O0 $(SRCS) -o "$@" $(LDLIBS)

clean:
	rm -f main main-debug
