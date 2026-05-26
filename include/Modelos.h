#ifndef MODELOS_H
#define MODELOS_H

#include <string>
#include <vector>
#include <utility>

using namespace std;

constexpr int    MAX_ESCALAS         = 3;
constexpr int    MAX_PROFUNDIDAD_BFS = MAX_ESCALAS + 1;
constexpr int    MIN_CAMPOS_AEROPUERTO = 14;
constexpr int    MIN_CAMPOS_RUTA     = 9;
constexpr int    LIMITE_MOSTRAR_MST  = 15;
constexpr double RADIO_TIERRA_KM     = 6371.0;

using Arista    = pair<int, double>;            // {indice_destino, distancia_km}
using ListaAdyacencia = vector<vector<Arista>>;

struct Aeropuerto {
    int id = 0;
    string nombre;
    string ciudad;
    string pais;
    string iata;
    string icao;
    double latitud  = 0.0;
    double longitud = 0.0;
    double altitud  = 0.0;
    double desfaseUtc = 0.0;
    string dst;
    string zonaHoraria;
    string tipo;
    string fuente;
};

struct ResultadoAlcance {
    int startIdx = -1;
    int porNivel[4] = {0, 0, 0, 0};
    int total = 0;
};

struct ResultadoComponentes {
    int totalComponentes = 0;
    int tamañoMasGrande  = 0;
    int conteoAislados   = 0;
    int conteoGrupoPeq   = 0;
    int conteoGrupoMed   = 0;
};

struct ResultadoDiametro {
    int srcIdx = -1;
    int dstIdx = -1;
    double maxDistancia = 0.0;
    vector<int> camino;
    int tamañoComponente = 0;
};

struct AristaMST {
    int u, v;
    double peso;
    bool operator<(const AristaMST& o) const { return peso < o.peso; }
};

struct ResultadoMST {
    vector<AristaMST> arbol;
    double pesoTotal           = 0.0;
    int cantidadComponentes    = 0;
    int totalAeropuertos       = 0;
    int totalAristasConsideradas = 0;
};

struct ResultadoPasajeroLeal {
    int idxOrigen = -1;
    int idxDestino = -1;
    string codigoAerolinea;
    double distanciaTotal = 0.0;
    vector<int> camino;
    bool encontrado = false;
};

#endif // MODELOS_H
