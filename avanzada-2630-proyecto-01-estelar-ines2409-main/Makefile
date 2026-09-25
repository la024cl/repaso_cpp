CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
FUENTES  := $(wildcard src/*.cpp)

ifeq ($(strip $(FUENTES)),)
estelar:
	@echo "No hay ningun .cpp en src/ todavia. Ahi va su codigo."
	@false
else
estelar: $(FUENTES)
	$(CXX) $(CXXFLAGS) -o $@ $^
endif

jugar: estelar
	./estelar

calificar:
	@python3 calificador/calificar.py

limpiar:
	rm -f estelar *.bin

.PHONY: jugar calificar limpiar
