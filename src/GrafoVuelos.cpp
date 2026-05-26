#include "GrafoVuelos.h"
#include "UtilesGeo.h"
#include <algorithm>

using namespace std;

int GrafoVuelos::agregarAeropuerto(Aeropuerto apt) {
    int idx = static_cast<int>(aeropuertos_.size());
    aeropuertos_.emplace_back(move(apt));
    return idx;
}

void GrafoVuelos::registrarIATA(const string& iata, int idx) {
    iataAIndice_[iata] = idx;
}

void GrafoVuelos::registrarICAO(const string& icao, int idx) {
    icaoAIndice_[icao] = idx;
}

void GrafoVuelos::registrarID(int openflightsId, int idx) {
    idAIndice_[openflightsId] = idx;
}

void GrafoVuelos::agregarAristaDirigida(int src, int dst, double dist) {
    adjDirigido_[src].emplace_back(dst, dist);
}

void GrafoVuelos::agregarAristaNoDirigida(int src, int dst, double dist) {
    adjNoDirigido_[src].emplace_back(dst, dist);
    if (src != dst) {
        adjNoDirigido_[dst].emplace_back(src, dist);
    }
}

void GrafoVuelos::agregarAristaAerolinea(const string& aerolinea, int src, int dst, double dist) {
    auto& lista = adjPorAerolinea_[aerolinea];
    if (lista.size() < aeropuertos_.size()) {
        lista.resize(aeropuertos_.size());
    }
    lista[src].emplace_back(dst, dist);
}

void GrafoVuelos::reservarListas() {
    int n = static_cast<int>(aeropuertos_.size());
    adjDirigido_.resize(n);
    adjNoDirigido_.resize(n);
}

int GrafoVuelos::cantidadAeropuertos() const {
    return static_cast<int>(aeropuertos_.size());
}

const Aeropuerto& GrafoVuelos::obtenerAeropuerto(int idx) const {
    return aeropuertos_[idx];
}

const vector<Arista>& GrafoVuelos::vecinosDirigidos(int idx) const {
    return adjDirigido_[idx];
}

const vector<Arista>& GrafoVuelos::vecinosNoDirigidos(int idx) const {
    return adjNoDirigido_[idx];
}

const ListaAdyacencia& GrafoVuelos::obtenerGrafoAerolinea(const string& aerolinea) const {
    auto it = adjPorAerolinea_.find(aerolinea);
    if (it != adjPorAerolinea_.end()) {
        return it->second;
    }
    static const ListaAdyacencia vacio;
    return vacio;
}

int GrafoVuelos::buscarPorID(int openflightsId) const {
    auto it = idAIndice_.find(openflightsId);
    return (it != idAIndice_.end()) ? it->second : -1;
}

int GrafoVuelos::buscarPorIATA(const string& code) const {
    auto it = iataAIndice_.find(code);
    return (it != iataAIndice_.end()) ? it->second : -1;
}

int GrafoVuelos::buscarPorICAO(const string& code) const {
    auto it = icaoAIndice_.find(code);
    return (it != icaoAIndice_.end()) ? it->second : -1;
}

int GrafoVuelos::buscarAeropuerto(const string& consulta) const {
    string upper = consulta;
    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    int idx = buscarPorIATA(upper);
    if (idx != -1) return idx;

    idx = buscarPorICAO(upper);
    if (idx != -1) return idx;

    for (int i = 0; i < cantidadAeropuertos(); ++i) {
        if (UtilesGeo::igualSinMayusculas(aeropuertos_[i].nombre, consulta)) return i;
    }

    string lower = consulta;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    for (int i = 0; i < cantidadAeropuertos(); ++i) {
        string nombre = aeropuertos_[i].nombre;
        transform(nombre.begin(), nombre.end(), nombre.begin(), ::tolower);
        if (nombre.find(lower) != string::npos) return i;
    }

    return -1;
}

int GrafoVuelos::contarActivos() const {
    int count = 0;
    for (int i = 0; i < cantidadAeropuertos(); ++i) {
        if (!adjDirigido_[i].empty()) count++;
    }
    return count;
}

int GrafoVuelos::contarAristas() const {
    int count = 0;
    for (int i = 0; i < cantidadAeropuertos(); ++i) {
        count += static_cast<int>(adjDirigido_[i].size());
    }
    return count;
}

vector<string> GrafoVuelos::listarAerolineas() const {
    vector<string> aerolineas;
    for (const auto& [cod, adj] : adjPorAerolinea_) {
        aerolineas.push_back(cod);
    }
    sort(aerolineas.begin(), aerolineas.end());
    return aerolineas;
}
