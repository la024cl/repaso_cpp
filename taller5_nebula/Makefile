CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SRC = $(wildcard src/*.cpp)
HDR = $(wildcard src/*.h)

nebula: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -o nebula $(SRC)

correr: nebula
	rm -rf salida && mkdir salida && cp datos/* salida/
	cd salida && echo "== fase 1 ==" && ../nebula 1

limpiar:
	rm -rf nebula salida

.PHONY: correr limpiar
