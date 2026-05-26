#ifndef GRAFO_VUELOS_H
#define GRAFO_VUELOS_H

#include "Modelos.h"
#include <unordered_map>

using namespace std;

class GrafoVuelos {
public:
    GrafoVuelos() = default;

    int  agregarAeropuerto(Aeropuerto apt);
    void registrarIATA(const string& iata, int idx);
    void registrarICAO(const string& icao, int idx);
    void registrarID(int openflightsId, int idx);
    void agregarAristaDirigida(int src, int dst, double dist);
    void agregarAristaNoDirigida(int src, int dst, double dist);
    void agregarAristaAerolinea(const string& aerolinea, int src, int dst, double dist);
    void reservarListas();

    int cantidadAeropuertos() const;
    const Aeropuerto& obtenerAeropuerto(int idx) const;
    const vector<Arista>& vecinosDirigidos(int idx) const;
    const vector<Arista>& vecinosNoDirigidos(int idx) const;
    const ListaAdyacencia& obtenerGrafoAerolinea(const string& aerolinea) const;

    int buscarPorID(int openflightsId) const;
    int buscarPorIATA(const string& code) const;
    int buscarPorICAO(const string& code) const;
    int buscarAeropuerto(const string& consulta) const;

    int  contarActivos() const;
    int  contarAristas() const;
    vector<string> listarAerolineas() const;

private:
    vector<Aeropuerto> aeropuertos_;
    ListaAdyacencia adjDirigido_;
    ListaAdyacencia adjNoDirigido_;
    
    unordered_map<string, ListaAdyacencia> adjPorAerolinea_;

    unordered_map<int, int>    idAIndice_;
    unordered_map<string, int> iataAIndice_;
    unordered_map<string, int> icaoAIndice_;
};

#endif // GRAFO_VUELOS_H
