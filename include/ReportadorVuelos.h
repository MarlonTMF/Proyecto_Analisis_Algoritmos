#ifndef REPORTADOR_VUELOS_H
#define REPORTADOR_VUELOS_H

#include "Modelos.h"

using namespace std;

class GrafoVuelos; // forward declaration

class ReportadorVuelos {
public:
    explicit ReportadorVuelos(const GrafoVuelos& grafo);

    void imprimirEstadisticas() const;
    void imprimirAlcance(const ResultadoAlcance& r) const;
    void imprimirComponentes(const ResultadoComponentes& r) const;
    void imprimirDiametro(const ResultadoDiametro& r) const;
    void imprimirMST(const ResultadoMST& r) const;
    
    void imprimirPasajeroLeal(const ResultadoPasajeroLeal& r) const;

private:
    const GrafoVuelos& grafo_;
};

#endif // REPORTADOR_VUELOS_H
