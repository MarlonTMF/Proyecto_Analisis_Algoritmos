#ifndef UTILES_GEO_H
#define UTILES_GEO_H

#include <cmath>
#include <string>
#include <unordered_set>
#include <algorithm>
#include "Modelos.h"

using namespace std;

namespace UtilesGeo {

    inline double haversineKm(double lat1, double lon1, double lat2, double lon2) {
        constexpr double PI = 3.141592653589793;
        double phi1 = lat1 * PI / 180.0;
        double phi2 = lat2 * PI / 180.0;
        double dPhi = (lat2 - lat1) * PI / 180.0;
        double dLam = (lon2 - lon1) * PI / 180.0;
        double a = sin(dPhi / 2) * sin(dPhi / 2) +
                   cos(phi1) * cos(phi2) *
                   sin(dLam / 2) * sin(dLam / 2);
        return RADIO_TIERRA_KM * 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    }

    inline bool esSudamericano(const string& pais) {
        static const unordered_set<string> sa = {
            "Argentina", "Bolivia", "Brazil", "Chile", "Colombia", "Ecuador",
            "Guyana", "Paraguay", "Peru", "Suriname", "Uruguay", "Venezuela",
            "Falkland Islands", "French Guiana"
        };
        if (sa.count(pais)) return true;
        string lower = pais;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        for (const auto& s : sa) {
            string sl = s;
            transform(sl.begin(), sl.end(), sl.begin(), ::tolower);
            if (sl == lower) return true;
        }
        return false;
    }

    inline bool igualSinMayusculas(const string& a, const string& b) {
        if (a.size() != b.size()) return false;
        return equal(a.begin(), a.end(), b.begin(),
            [](char c1, char c2) { return tolower(c1) == tolower(c2); });
    }

} // namespace UtilesGeo

#endif // UTILES_GEO_H
