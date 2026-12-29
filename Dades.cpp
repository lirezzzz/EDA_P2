#include "Dades.h"
#include "eines.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cmath>

Dades::Dades() {
}

bool Dades::llegir(const string &fitxer) {
    ifstream f(fitxer.c_str());
    if (!f.is_open())
        return false;

    string linia;
    bool capcalera = true;
    long numLinia = 0;

    while (getline(f, linia)) {
        numLinia++;
        if (!linia.empty() && linia[linia.size() - 1] == '\r')  // fitxers amb final de línia de Windows
            linia.erase(linia.size() - 1);
        if (linia.empty())
            continue;
        if (capcalera) {            // la primera línia és la capçalera
            capcalera = false;
            continue;
        }

        vector<string> camps = tokens(linia, ',');
        Registre r;
        bool correcte = (camps.size() == 6);
        if (correcte) {
            try {
                size_t pos = 0;
                r.preu = stod(camps[3], &pos);
                correcte = (pos == camps[3].size());
            } catch (...) {
                correcte = false;
            }
        }
        if (!correcte) {
            cerr << "Avís: línia " << numLinia << " ignorada (format incorrecte)." << endl;
            continue;
        }

        // comarca per ordre de primera aparició
        map<string, int>::iterator it = idComarca.find(camps[0]);
        if (it == idComarca.end()) {
            it = idComarca.insert(make_pair(camps[0], (int) comarques.size())).first;
            comarques.push_back(camps[0]);
        }
        r.comarca = it->second;
        r.nom = camps[1];
        r.tipus = camps[2];
        r.grup = camps[4];
        r.activitats = tokens(camps[5], '-');
        registres.push_back(r);
    }
    return true;
}

int Dades::nLlegits() const {
    return (int) registres.size();
}

int Dades::nComarques() const {
    return (int) comarques.size();
}

// Ordre de preferència dins d'una comarca: més activitats primer i, en empat, el preu més
// proper a l'objectiu. Així el backtracking troba aviat solucions amb moltes activitats i
// amb un preu mitjà que no s'allunya de l'interval (apunts de backtracking, 2.2.3).
class MesPrometedor {
public:
    MesPrometedor(double preu) : preuObjectiu(preu) {}
    bool operator()(const Establiment &a, const Establiment &b) const {
        if (a.obtActivitats().size() != b.obtActivitats().size())
            return a.obtActivitats().size() > b.obtActivitats().size();
        double da = fabs(a.obtPreu() - preuObjectiu), db = fabs(b.obtPreu() - preuObjectiu);
        if (da != db)
            return da < db;
        return a.obtNom() < b.obtNom();
    }
private:
    double preuObjectiu;
};

void Dades::preprocessar(bool nomesHotels, double preuObjectiu) {
    int n = nComarques();
    map<string, int> idActivitat, idGrup;

    activitats.clear();
    grups.clear();
    perComarca.assign(n, vector<Establiment>());

    for (size_t k = 0; k < registres.size(); k++) {
        const Registre &r = registres[k];
        if (nomesHotels && r.tipus != "hotel")
            continue;

        // identificadors de les activitats
        vector<int> acts;
        for (size_t i = 0; i < r.activitats.size(); i++) {
            map<string, int>::iterator it = idActivitat.find(r.activitats[i]);
            if (it == idActivitat.end()) {
                it = idActivitat.insert(make_pair(r.activitats[i], (int) activitats.size())).first;
                activitats.push_back(r.activitats[i]);
            }
            if (find(acts.begin(), acts.end(), it->second) == acts.end())
                acts.push_back(it->second);
        }

        // identificador del grup empresarial
        int g = GRUP_INDEPENDENT;
        if (r.grup != "Independent") {
            map<string, int>::iterator it = idGrup.find(r.grup);
            if (it == idGrup.end()) {
                it = idGrup.insert(make_pair(r.grup, (int) grups.size())).first;
                grups.push_back(r.grup);
            }
            g = it->second;
        }

        perComarca[r.comarca].push_back(Establiment(r.nom, r.tipus, r.preu, g, acts));
    }

    for (int c = 0; c < n; c++)
        stable_sort(perComarca[c].begin(), perComarca[c].end(), MesPrometedor(preuObjectiu));

    // cotes de preu per comarca i acumulades des de la comarca c fins al final
    int na = (int) activitats.size();
    minPreuC.assign(n, 0.0);
    maxPreuC.assign(n, 0.0);
    for (int c = 0; c < n; c++) {
        const vector<Establiment> &v = perComarca[c];
        if (v.empty())
            continue;
        minPreuC[c] = maxPreuC[c] = v[0].obtPreu();
        for (size_t i = 1; i < v.size(); i++) {
            minPreuC[c] = min(minPreuC[c], v[i].obtPreu());
            maxPreuC[c] = max(maxPreuC[c], v[i].obtPreu());
        }
    }

    minResta.assign(n + 1, 0.0);
    maxResta.assign(n + 1, 0.0);
    disponible.assign(n + 1, vector<bool>(na, false));
    for (int c = n - 1; c >= 0; c--) {
        minResta[c] = minResta[c + 1] + minPreuC[c];
        maxResta[c] = maxResta[c + 1] + maxPreuC[c];
        disponible[c] = disponible[c + 1];
        for (size_t i = 0; i < perComarca[c].size(); i++) {
            const vector<int> &acts = perComarca[c][i].obtActivitats();
            for (size_t j = 0; j < acts.size(); j++)
                disponible[c][acts[j]] = true;
        }
    }
}

const string &Dades::nomComarca(int c) const {
    return comarques[c];
}

const vector<Establiment> &Dades::establiments(int c) const {
    return perComarca[c];
}

int Dades::nActivitats() const {
    return (int) activitats.size();
}

const string &Dades::nomActivitat(int a) const {
    return activitats[a];
}

int Dades::nGrups() const {
    return (int) grups.size();
}

string Dades::nomGrup(int g) const {
    if (g == GRUP_INDEPENDENT)
        return "independent";
    return grups[g];
}

double Dades::minPreuResta(int c) const {
    return minResta[c];
}

double Dades::maxPreuResta(int c) const {
    return maxResta[c];
}

double Dades::minPreu(int c) const {
    return minPreuC[c];
}

double Dades::maxPreu(int c) const {
    return maxPreuC[c];
}

bool Dades::activitatDisponible(int c, int a) const {
    return disponible[c][a];
}
