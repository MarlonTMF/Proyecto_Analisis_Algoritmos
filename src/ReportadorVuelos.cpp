#include "ReportadorVuelos.h"
#include "GrafoVuelos.h"
#include "UtilesGeo.h"
#include <iostream>
#include <iomanip>

using namespace std;

static constexpr const char* SEP = "=========================================";

ReportadorVuelos::ReportadorVuelos(const GrafoVuelos& grafo) : grafo_(grafo) {}

void ReportadorVuelos::imprimirEstadisticas() const {
    cout << '\n' << SEP << '\n'
         << "Estadisticas de la Base de Datos:\n"
         << " - Total Aeropuertos Cargados: " << grafo_.cantidadAeropuertos() << '\n'
         << " - Aeropuertos con Rutas Activas: " << grafo_.contarActivos() << '\n'
         << " - Total Rutas Cargadas (Bordes): " << grafo_.contarAristas() << '\n'
         << SEP << '\n';
}

void ReportadorVuelos::imprimirAlcance(const ResultadoAlcance& r) const {
    const Aeropuerto& apt = grafo_.obtenerAeropuerto(r.startIdx);
    cout << '\n' << SEP << '\n'
         << "RETO 1: Alcance Personalizado\n"
         << SEP << '\n'
         << "Aeropuerto de origen: " << apt.nombre << " (" << apt.iata << "/" << apt.icao << ")\n"
         << "Ubicacion: " << apt.ciudad << ", " << apt.pais << "\n\n"
         << "Resultados:\n"
         << " - Directos (0 escalas, 1 vuelo): " << r.porNivel[0] << '\n'
         << " - Con 1 escala (2 vuelos):       " << r.porNivel[1] << '\n'
         << " - Con 2 escalas (3 vuelos):      " << r.porNivel[2] << '\n'
         << " - Con 3 escalas (4 vuelos):      " << r.porNivel[3] << '\n'
         << "\nTotal de aeropuertos alcanzables (max " << MAX_ESCALAS << " escalas): " << r.total << '\n'
         << SEP << '\n';
}

void ReportadorVuelos::imprimirComponentes(const ResultadoComponentes& r) const {
    cout << '\n' << SEP << '\n'
         << "RETO 2: Grupos y Aislamiento Aereo\n"
         << SEP << '\n'
         << "Analizando componentes conexas (grafo no dirigido)...\n\n"
         << "Resultados de la Red:\n"
         << " - Total de grupos cerrados (islas): " << r.totalComponentes << '\n'
         << " - Red Principal (grupo mas grande): " << r.tamañoMasGrande << " aeropuertos\n"
         << " - Aeropuertos aislados (tamanio 1): " << r.conteoAislados << '\n'
         << " - Grupos pequenios (tamanio 2-10):  " << r.conteoGrupoPeq << '\n'
         << " - Grupos medianos (tamanio > 10):   " << r.conteoGrupoMed << '\n'
         << SEP << '\n';
}

void ReportadorVuelos::imprimirDiametro(const ResultadoDiametro& r) const {
    cout << '\n' << SEP << '\n'
         << "RETO 3: La Maxima Eficiencia (Diametro)\n"
         << SEP << '\n'
         << "Componente principal: " << r.tamañoComponente << " aeropuertos.\n";

    if (r.srcIdx == -1 || r.dstIdx == -1) {
        cout << "\nError al calcular el diametro.\n" << SEP << '\n';
        return;
    }

    const Aeropuerto& src = grafo_.obtenerAeropuerto(r.srcIdx);
    const Aeropuerto& dst = grafo_.obtenerAeropuerto(r.dstIdx);

    cout << "\nDiametro de la red en km:\n"
         << " - Origen:  " << src.nombre << " (" << src.iata << ") en " << src.ciudad << ", " << src.pais << '\n'
         << " - Destino: " << dst.nombre << " (" << dst.iata << ") en " << dst.ciudad << ", " << dst.pais << '\n'
         << " - Distancia mas corta maxima: " << fixed << setprecision(2) << r.maxDistancia << " km\n"
         << " - Escalas: " << (r.camino.size() > 1 ? r.camino.size() - 2 : 0) << " (" << (r.camino.size() > 0 ? r.camino.size() - 1 : 0) << " vuelos)\n";

    cout << "\nItinerario Detallado:\n";
    for (size_t i = 0; i < r.camino.size(); ++i) {
        const Aeropuerto& apt = grafo_.obtenerAeropuerto(r.camino[i]);
        string iata = (apt.iata.empty() || apt.iata == "\\N") ? "---" : apt.iata;
        cout << "   [" << i + 1 << "] " << apt.nombre << " (" << iata << ") - " << apt.ciudad << ", " << apt.pais;
        if (i > 0) {
            const Aeropuerto& prev = grafo_.obtenerAeropuerto(r.camino[i - 1]);
            double tramo = UtilesGeo::haversineKm(prev.latitud, prev.longitud, apt.latitud, apt.longitud);
            cout << "  (Tramo: " << fixed << setprecision(2) << tramo << " km)";
        }
        cout << '\n';
    }
    cout << SEP << '\n';
}

void ReportadorVuelos::imprimirMST(const ResultadoMST& r) const {
    cout << '\n' << SEP << '\n'
         << "RETO 4: Red Minima de Sudamerica\n"
         << SEP << '\n'
         << "Aeropuertos en Sudamerica: " << r.totalAeropuertos << '\n'
         << "Rutas unicas internas: " << r.totalAristasConsideradas << '\n';

    if (r.totalAeropuertos == 0) return;

    cout << "\nResultados del MST:\n"
         << " - Rutas seleccionadas: " << r.arbol.size() << '\n'
         << " - Kilometraje minimo total: " << fixed << setprecision(2) << r.pesoTotal << " km\n"
         << " - Componentes disjuntas: " << r.cantidadComponentes << '\n';

    if (r.cantidadComponentes == 1)
        cout << " - Conectividad: Red completamente conectada.\n";
    else
        cout << " - Conectividad: Grafo disjunto. Bosque Generador Minimo.\n";

    cout << "\nTop " << LIMITE_MOSTRAR_MST << " rutas del MST:\n"
         << left << setw(35) << "Aeropuerto A" << setw(10) << "IATA A"
         << setw(35) << "Aeropuerto B" << setw(10) << "IATA B" << "Distancia\n"
         << string(98, '-') << '\n';

    int limit = min(LIMITE_MOSTRAR_MST, static_cast<int>(r.arbol.size()));
    for (int i = 0; i < limit; ++i) {
        const auto& e = r.arbol[i];
        const Aeropuerto& a = grafo_.obtenerAeropuerto(e.u);
        const Aeropuerto& b = grafo_.obtenerAeropuerto(e.v);
        cout << left
             << setw(35) << (a.nombre.size() > 33 ? a.nombre.substr(0, 30) + "..." : a.nombre)
             << setw(10) << a.iata
             << setw(35) << (b.nombre.size() > 33 ? b.nombre.substr(0, 30) + "..." : b.nombre)
             << setw(10) << b.iata
             << fixed << setprecision(2) << e.peso << " km\n";
    }
    if (r.arbol.size() > LIMITE_MOSTRAR_MST)
        cout << " ... y otras " << (r.arbol.size() - LIMITE_MOSTRAR_MST) << " rutas mas.\n";
    cout << SEP << '\n';
}

void ReportadorVuelos::imprimirPasajeroLeal(const ResultadoPasajeroLeal& r) const {
    cout << '\n' << SEP << '\n'
         << "RETO 5: El Pasajero Leal (Vuelos de una sola aerolinea)\n"
         << SEP << '\n'
         << "Filtro de Aerolinea: \"" << r.codigoAerolinea << "\"\n";

    if (!r.encontrado) {
        const Aeropuerto& src = grafo_.obtenerAeropuerto(r.idxOrigen);
        const Aeropuerto& dst = grafo_.obtenerAeropuerto(r.idxDestino);
        cout << "\nNo existe ninguna ruta de conexion directa o indirecta entre:\n"
             << " - Origen:  " << src.nombre << " (" << src.iata << ")\n"
             << " - Destino: " << dst.nombre << " (" << dst.iata << ")\n"
             << "usando exclusivamente la aerolinea \"" << r.codigoAerolinea << "\".\n"
             << SEP << '\n';
        return;
    }

    const Aeropuerto& src = grafo_.obtenerAeropuerto(r.idxOrigen);
    const Aeropuerto& dst = grafo_.obtenerAeropuerto(r.idxDestino);

    cout << "\nCamino mas corto encontrado:\n"
         << " - Origen:  " << src.nombre << " (" << src.iata << ") en " << src.ciudad << ", " << src.pais << '\n'
         << " - Destino: " << dst.nombre << " (" << dst.iata << ") en " << dst.ciudad << ", " << dst.pais << '\n'
         << " - Distancia Total: " << fixed << setprecision(2) << r.distanciaTotal << " km\n"
         << " - Escalas: " << (r.camino.size() > 1 ? r.camino.size() - 2 : 0) << " (" << (r.camino.size() > 0 ? r.camino.size() - 1 : 0) << " vuelos)\n";

    cout << "\nItinerario con \"" << r.codigoAerolinea << "\":\n";
    for (size_t i = 0; i < r.camino.size(); ++i) {
        const Aeropuerto& apt = grafo_.obtenerAeropuerto(r.camino[i]);
        string iata = (apt.iata.empty() || apt.iata == "\\N") ? "---" : apt.iata;
        cout << "   [" << i + 1 << "] " << apt.nombre << " (" << iata << ") - " << apt.ciudad << ", " << apt.pais;
        if (i > 0) {
            const Aeropuerto& prev = grafo_.obtenerAeropuerto(r.camino[i - 1]);
            double tramo = UtilesGeo::haversineKm(prev.latitud, prev.longitud, apt.latitud, apt.longitud);
            cout << "  (Tramo: " << fixed << setprecision(2) << tramo << " km)";
        }
        cout << '\n';
    }
    cout << SEP << '\n';
}
