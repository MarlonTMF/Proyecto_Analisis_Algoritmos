#include "AnalizadorVuelos.h"
#include "GrafoVuelos.h"
#include "UtilesGeo.h"
#include "DSU.h"
#include <queue>
#include <limits>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>

using namespace std;

AnalizadorVuelos::AnalizadorVuelos(const GrafoVuelos& grafo) : grafo_(grafo) {}

ResultadoAlcance AnalizadorVuelos::calcularAlcance(int startIdx, int maxDepth) const {
    ResultadoAlcance res;
    res.startIdx = startIdx;
    int n = grafo_.cantidadAeropuertos();

    vector<int> depth(n, -1);
    queue<int> q;
    depth[startIdx] = 0;
    q.push(startIdx);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        int d = depth[u];
        if (d >= maxDepth) continue;

        for (const auto& [v, w] : grafo_.vecinosDirigidos(u)) {
            if (depth[v] == -1) {
                depth[v] = d + 1;
                res.porNivel[d]++;
                res.total++;
                q.push(v);
            }
        }
    }
    return res;
}

ResultadoComponentes AnalizadorVuelos::calcularComponentes() const {
    ResultadoComponentes res;
    int n = grafo_.cantidadAeropuertos();
    vector<bool> visited(n, false);
    int maxSize = 0;

    for (int i = 0; i < n; ++i) {
        if (visited[i]) continue;
        res.totalComponentes++;
        int compSize = 0;

        queue<int> q;
        q.push(i);
        visited[i] = true;

        while (!q.empty()) {
            int u = q.front(); q.pop();
            compSize++;
            for (const auto& [v, w] : grafo_.vecinosNoDirigidos(u)) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        if (compSize == 1) res.conteoAislados++;
        else if (compSize <= 10) res.conteoGrupoPeq++;

        if (compSize > maxSize) {
            if (maxSize > 10) res.conteoGrupoMed++;
            maxSize = compSize;
        } else if (compSize > 10) {
            res.conteoGrupoMed++;
        }
    }
    res.tamañoMasGrande = maxSize;
    return res;
}

ResultadoDiametro AnalizadorVuelos::calcularDiametro() const {
    ResultadoDiametro res;
    int n = grafo_.cantidadAeropuertos();

    int maxDegNode = 0, maxDeg = 0;
    for (int i = 0; i < n; ++i) {
        int deg = static_cast<int>(grafo_.vecinosNoDirigidos(i).size());
        if (deg > maxDeg) { maxDeg = deg; maxDegNode = i; }
    }

    vector<bool> visited(n, false);
    vector<int> giant;
    queue<int> bfsQ;
    bfsQ.push(maxDegNode);
    visited[maxDegNode] = true;
    while (!bfsQ.empty()) {
        int u = bfsQ.front(); bfsQ.pop();
        giant.push_back(u);
        for (const auto& [v, w] : grafo_.vecinosNoDirigidos(u)) {
            if (!visited[v]) { visited[v] = true; bfsQ.push(v); }
        }
    }
    res.tamañoComponente = static_cast<int>(giant.size());

    vector<double> dist(n);
    vector<int> gen(n, -1);
    int currentGen = 0;

    using pdi = pair<double, int>;

    for (int src : giant) {
        currentGen++;
        dist[src] = 0.0;
        gen[src] = currentGen;

        priority_queue<pdi, vector<pdi>, greater<pdi>> pq;
        pq.push({0.0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (gen[u] != currentGen || d > dist[u]) continue;

            for (const auto& [v, w] : grafo_.vecinosDirigidos(u)) {
                double nd = dist[u] + w;
                if (gen[v] != currentGen || nd < dist[v]) {
                    dist[v] = nd;
                    gen[v] = currentGen;
                    pq.push({nd, v});
                }
            }
        }

        for (int dst : giant) {
            if (gen[dst] == currentGen && dist[dst] > res.maxDistancia) {
                res.maxDistancia = dist[dst];
                res.srcIdx = src;
                res.dstIdx = dst;
            }
        }
    }

    if (res.srcIdx != -1) {
        currentGen++;
        vector<int> parent(n, -1);
        dist[res.srcIdx] = 0.0;
        gen[res.srcIdx] = currentGen;

        priority_queue<pdi, vector<pdi>, greater<pdi>> pq;
        pq.push({0.0, res.srcIdx});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (gen[u] != currentGen || d > dist[u]) continue;

            for (const auto& [v, w] : grafo_.vecinosDirigidos(u)) {
                double nd = dist[u] + w;
                if (gen[v] != currentGen || nd < dist[v]) {
                    dist[v] = nd;
                    gen[v] = currentGen;
                    parent[v] = u;
                    pq.push({nd, v});
                }
            }
        }

        int curr = res.dstIdx;
        while (curr != -1) {
            res.camino.push_back(curr);
            curr = parent[curr];
        }
        reverse(res.camino.begin(), res.camino.end());
    }

    return res;
}

ResultadoMST AnalizadorVuelos::calcularMSTSudamerica() const {
    ResultadoMST res;
    int n = grafo_.cantidadAeropuertos();

    vector<int> saIdxs;
    unordered_map<int, int> globalToLocal;

    for (int i = 0; i < n; ++i) {
        if (UtilesGeo::esSudamericano(grafo_.obtenerAeropuerto(i).pais)) {
            globalToLocal[i] = static_cast<int>(saIdxs.size());
            saIdxs.push_back(i);
        }
    }
    res.totalAeropuertos = static_cast<int>(saIdxs.size());
    if (saIdxs.empty()) return res;

    vector<AristaMST> edges;
    unordered_set<uint64_t> seen;

    for (int gIdx : saIdxs) {
        int lu = globalToLocal[gIdx];
        for (const auto& [v, w] : grafo_.vecinosNoDirigidos(gIdx)) {
            auto it = globalToLocal.find(v);
            if (it == globalToLocal.end()) continue;
            int lv = it->second;
            uint64_t lo = static_cast<uint64_t>(min(lu, lv));
            uint64_t hi = static_cast<uint64_t>(max(lu, lv));
            uint64_t key = (lo << 32) | hi;
            if (seen.insert(key).second) {
                edges.push_back({lu, lv, w});
            }
        }
    }
    res.totalAristasConsideradas = static_cast<int>(edges.size());

    sort(edges.begin(), edges.end());
    DSU dsu(static_cast<int>(saIdxs.size()));

    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            res.arbol.push_back({saIdxs[e.u], saIdxs[e.v], e.peso});
            res.pesoTotal += e.peso;
        }
    }

    res.cantidadComponentes = dsu.countRoots(static_cast<int>(saIdxs.size()));
    return res;
}

ResultadoPasajeroLeal AnalizadorVuelos::calcularPasajeroLeal(int idxOrigen, int idxDestino, const string& aerolinea) const {
    ResultadoPasajeroLeal res;
    res.idxOrigen = idxOrigen;
    res.idxDestino = idxDestino;
    res.codigoAerolinea = aerolinea;

    int n = grafo_.cantidadAeropuertos();
    const ListaAdyacencia& adj = grafo_.obtenerGrafoAerolinea(aerolinea);
    if (adj.empty()) {
        res.encontrado = false;
        return res;
    }

    vector<double> dist(n, numeric_limits<double>::infinity());
    vector<int> parent(n, -1);
    
    using pdi = pair<double, int>;
    priority_queue<pdi, vector<pdi>, greater<pdi>> pq;

    dist[idxOrigen] = 0.0;
    pq.push({0.0, idxOrigen});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == idxDestino) break;

        if (u < static_cast<int>(adj.size())) {
            for (const auto& [v, w] : adj[u]) {
                double nd = dist[u] + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    parent[v] = u;
                    pq.push({nd, v});
                }
            }
        }
    }

    if (dist[idxDestino] == numeric_limits<double>::infinity()) {
        res.encontrado = false;
    } else {
        res.encontrado = true;
        res.distanciaTotal = dist[idxDestino];
        
        int curr = idxDestino;
        while (curr != -1) {
            res.camino.push_back(curr);
            curr = parent[curr];
        }
        reverse(res.camino.begin(), res.camino.end());
    }

    return res;
}
