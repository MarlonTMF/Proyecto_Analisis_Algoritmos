#include "GrafoVuelos.h"
#include "CargadorCsv.h"
#include "AnalizadorVuelos.h"
#include "ReportadorVuelos.h"
#include <iostream>
#include <limits>
#include <string>
#include <algorithm>

using namespace std;

static void printMenu() {
    cout << "\n===================================================\n";
    cout << "               MENU PRINCIPAL - RETOS (SOLID)\n";
    cout << "===================================================\n";
    cout << "1. Reto 1: Alcance Personalizado (Max 3 Escalas)\n";
    cout << "2. Reto 2: Grupos y Aislamiento Aereo\n";
    cout << "3. Reto 3: La Maxima Eficiencia (Diametro de la Red)\n";
    cout << "4. Reto 4: Red Minima de Sudamerica (MST)\n";
    cout << "5. Reto 5: El Pasajero Leal (Vuelos por Aerolinea)\n";
    cout << "6. Salir\n";
    cout << "===================================================\n";
    cout << "Ingrese su opcion: ";
}

int main() {
    cout << "===================================================\n";
    cout << "  Proyecto Final: Analisis de la Red Mundial de Vuelos\n";
    cout << "===================================================\n";
    
    GrafoVuelos grafo;
    
    CargadorCsv cargador;
    
    const string archivoAeropuertos = "data/airports_clean.csv";
    const string archivoRutas = "data/routes_clean.csv";
    
    cout << "Cargando aeropuertos desde '" << archivoAeropuertos << "'...\n";
    if (!cargador.cargarAeropuertos(grafo, archivoAeropuertos)) {
        cerr << "Fallo critico: No se pudo cargar la base de datos de aeropuertos.\n";
        return EXIT_FAILURE;
    }
    
    cout << "Cargando rutas de vuelo desde '" << archivoRutas << "'...\n";
    if (!cargador.cargarRutas(grafo, archivoRutas)) {
        cerr << "Fallo critico: No se pudo cargar la base de datos de rutas.\n";
        return EXIT_FAILURE;
    }
    
    AnalizadorVuelos analizador(grafo);
    ReportadorVuelos reportador(grafo);
    
    reportador.imprimirEstadisticas();
    
    int opcion = 0;
    while (true) {
        printMenu();
        
        if (!(cin >> opcion)) {
            if (cin.eof()) {
                cout << "\nSaliendo del sistema (EOF detectado).\n";
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcion no valida. Por favor, introduzca un numero.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpiar buffer
        
        switch (opcion) {
            case 1: {
                string consulta;
                cout << "\nIngrese el nombre, codigo IATA o ICAO del aeropuerto: ";
                if (getline(cin, consulta)) {
                    int startIdx = grafo.buscarAeropuerto(consulta);
                    if (startIdx == -1) {
                        cout << "\n[Error] Aeropuerto no encontrado para la busqueda: '" << consulta << "'\n";
                    } else {
                        auto resultado = analizador.calcularAlcance(startIdx, MAX_PROFUNDIDAD_BFS);
                        reportador.imprimirAlcance(resultado);
                    }
                }
                break;
            }
            case 2: {
                auto resultado = analizador.calcularComponentes();
                reportador.imprimirComponentes(resultado);
                break;
            }
            case 3: {
                cout << "\nIdentificando la componente conexa gigante de la red...\n";
                auto resultado = analizador.calcularDiametro();
                reportador.imprimirDiametro(resultado);
                break;
            }
            case 4: {
                cout << "\nProcesando red minima de Sudamerica (MST)...\n";
                auto resultado = analizador.calcularMSTSudamerica();
                reportador.imprimirMST(resultado);
                break;
            }
            case 5: {
                string origQuery, destQuery, aerolinea;
                cout << "\nIngrese codigo o nombre del aeropuerto ORIGEN: ";
                if (getline(cin, origQuery)) {
                    int origIdx = grafo.buscarAeropuerto(origQuery);
                    if (origIdx == -1) {
                        cout << "\n[Error] Aeropuerto de origen no encontrado.\n";
                        break;
                    }
                    cout << "Ingrese codigo o nombre del aeropuerto DESTINO: ";
                    if (getline(cin, destQuery)) {
                        int destIdx = grafo.buscarAeropuerto(destQuery);
                        if (destIdx == -1) {
                            cout << "\n[Error] Aeropuerto de destino no encontrado.\n";
                            break;
                        }
                        cout << "Ingrese codigo de la aerolinea (ej. AA, G3, LA, AV): ";
                        if (getline(cin, aerolinea)) {
                            transform(aerolinea.begin(), aerolinea.end(), aerolinea.begin(), ::toupper);
                            cout << "\nCalculando ruta mas corta con \"" << aerolinea << "\"...\n";
                            auto resultado = analizador.calcularPasajeroLeal(origIdx, destIdx, aerolinea);
                            reportador.imprimirPasajeroLeal(resultado);
                        }
                    }
                }
                break;
            }
            case 6:
                cout << "\nSaliendo del sistema de analisis de vuelos. Gracias.\n";
                return EXIT_SUCCESS;
            default:
                cout << "Opcion no valida. Seleccione un numero entre 1 y 6.\n";
                break;
        }
    }
    
    return EXIT_SUCCESS;
}
