#ifndef ANALIZADOR_VUELOS_H
#define ANALIZADOR_VUELOS_H

#include "Modelos.h"

using namespace std;

class GrafoVuelos; // forward declaration

class AnalizadorVuelos {
public:
    explicit AnalizadorVuelos(const GrafoVuelos& grafo);

    ResultadoAlcance     calcularAlcance(int startIdx, int maxDepth) const;
    ResultadoComponentes calcularComponentes() const;
    ResultadoDiametro    calcularDiametro() const;
    ResultadoMST         calcularMSTSudamerica() const;
    
    ResultadoPasajeroLeal calcularPasajeroLeal(int idxOrigen, int idxDestino, const string& aerolinea) const;

private:
    const GrafoVuelos& grafo_;
};

#endif // ANALIZADOR_VUELOS_H
