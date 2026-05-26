#ifndef CARGADOR_CSV_H
#define CARGADOR_CSV_H

#include <string>
#include <vector>

using namespace std;

class GrafoVuelos; // forward declaration

class CargadorCsv {
public:
    bool cargarAeropuertos(GrafoVuelos& grafo, const string& rutaArchivo);
    bool cargarRutas(GrafoVuelos& grafo, const string& rutaArchivo);

private:
    static vector<string> parsearLineaCSV(const string& linea);
};

#endif // CARGADOR_CSV_H
