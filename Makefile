CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
COMUN = src/grafo.cpp src/recorridos.cpp src/cestas.cpp
CABECERAS = src/grafo.h src/recorridos.h src/cestas.h

all: cestas

cestas: src/main.cpp $(COMUN) $(CABECERAS)
	$(CXX) $(CXXFLAGS) -o $@ src/main.cpp $(COMUN)

pruebas: src/pruebas.cpp $(COMUN) $(CABECERAS)
	$(CXX) $(CXXFLAGS) -o $@ src/pruebas.cpp $(COMUN)

test: pruebas
	./pruebas

datos:
	python3 scripts/descargar.py

experimentos: cestas
	mkdir -p resultados
	./cestas data/com-amazon.ungraph.txt data/com-amazon.all.dedup.cmty.txt | tee resultados/resumen.txt

graficas:
	python3 scripts/graficas.py

clean:
	rm -f cestas pruebas

.PHONY: all test datos experimentos graficas clean
