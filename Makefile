# Compile le jeu sous Linux ou Mac : tapez "make", puis lancez build/TextAdventure
# (Sous Windows, utilisez .vscode\build.bat ou F5 dans VS Code.)

CXX ?= c++
CXXFLAGS ?= -std=c++20 -O2 -Wall

build/TextAdventure: $(wildcard *.cpp) $(wildcard *.h)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ $(wildcard *.cpp)

clean:
	rm -rf build

.PHONY: clean
