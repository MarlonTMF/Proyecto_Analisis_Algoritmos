#include "CargadorCsv.h"
#include "GrafoVuelos.h"
#include "UtilesGeo.h"
#include <fstream>
#include <iostream>
#include <unordered_set>
#include <cstdint>

using namespace std;

vector<string> CargadorCsv::parsearLineaCSV(const string& linea) {
    vector<string> resultado;
    string actual;
    bool enComillas = false;
    for (char c : linea) {
        if (c == '"') {
            enComillas = !enComillas;
        } else if (c == ',' && !enComillas) {
            resultado.push_back(move(actual));
            actual.clear();
        } else {
            actual.push_back(c);
        }
    }
    resultado.push_back(move(actual));
    return resultado;
}

bool CargadorCsv::cargarAeropuertos(GrafoVuelos& grafo, const string& rutaArchivo) {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        cerr << "Error al abrir archivo de aeropuertos: " << rutaArchivo << '\n';
        return false;
    }

    string linea;
    getline(archivo, linea); // saltar cabecera

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        auto campos = parsearLineaCSV(linea);
        if (static_cast<int>(campos.size()) < MIN_CAMPOS_AEROPUERTO) continue;

        Aeropuerto apt;
        try {
            apt.id        = stoi(campos[0]);
            apt.nombre    = campos[1];
            apt.ciudad    = campos[2];
            apt.pais      = campos[3];
            apt.iata      = campos[4];
            apt.icao      = campos[5];
            apt.latitud   = stod(campos[6]);
            apt.longitud  = stod(campos[7]);
            apt.altitud   = (campos[8] == "\\N") ? 0.0 : stod(campos[8]);
            apt.desfaseUtc = (campos[9] == "\\N") ? 0.0 : stod(campos[9]);
            apt.dst       = campos[10];
            apt.zonaHoraria = campos[11];
            apt.tipo      = campos[12];
            apt.fuente    = campos[13];
        } catch (...) {
            continue;
        }

        int openId = apt.id;
        string iata = apt.iata;
        string icao = apt.icao;

        int idx = grafo.agregarAeropuerto(move(apt));
        grafo.registrarID(openId, idx);
        if (!iata.empty() && iata != "\\N") grafo.registrarIATA(iata, idx);
        if (!icao.empty() && icao != "\\N") grafo.registrarICAO(icao, idx);
    }

    grafo.reservarListas();
    return true;
}

bool CargadorCsv::cargarRutas(GrafoVuelos& grafo, const string& rutaArchivo) {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        cerr << "Error al abrir archivo de rutas: " << rutaArchivo << '\n';
        return false;
    }

    string linea;
    getline(archivo, linea); // saltar cabecera

    unordered_set<uint64_t> noDirigidoVisto;

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        auto campos = parsearLineaCSV(linea);
        if (static_cast<int>(campos.size()) < MIN_CAMPOS_RUTA) continue;

        const string& aerolinea = campos[0];
        const string& srcIata  = campos[2];
        const string& srcIdStr = campos[3];
        const string& dstIata  = campos[4];
        const string& dstIdStr = campos[5];

        int srcIdx = -1;
        if (srcIdStr != "\\N" && !srcIdStr.empty()) {
            try { srcIdx = grafo.buscarPorID(stoi(srcIdStr)); } catch (...) {}
        }
        if (srcIdx == -1 && !srcIata.empty() && srcIata != "\\N") {
            srcIdx = grafo.buscarPorIATA(srcIata);
        }

        int dstIdx = -1;
        if (dstIdStr != "\\N" && !dstIdStr.empty()) {
            try { dstIdx = grafo.buscarPorID(stoi(dstIdStr)); } catch (...) {}
        }
        if (dstIdx == -1 && !dstIata.empty() && dstIata != "\\N") {
            dstIdx = grafo.buscarPorIATA(dstIata);
        }

        if (srcIdx == -1 || dstIdx == -1) continue;

        const Aeropuerto& srcApt = grafo.obtenerAeropuerto(srcIdx);
        const Aeropuerto& dstApt = grafo.obtenerAeropuerto(dstIdx);
        double dist = UtilesGeo::haversineKm(
            srcApt.latitud, srcApt.longitud,
            dstApt.latitud, dstApt.longitud
        );

        grafo.agregarAristaDirigida(srcIdx, dstIdx, dist);

        if (!aerolinea.empty() && aerolinea != "\\N") {
            grafo.agregarAristaAerolinea(aerolinea, srcIdx, dstIdx, dist);
        }

        uint64_t lo = static_cast<uint64_t>(min(srcIdx, dstIdx));
        uint64_t hi = static_cast<uint64_t>(max(srcIdx, dstIdx));
        uint64_t key = (lo << 32) | hi;
        if (noDirigidoVisto.insert(key).second) {
            grafo.agregarAristaNoDirigida(srcIdx, dstIdx, dist);
        }
    }

    return true;
}
