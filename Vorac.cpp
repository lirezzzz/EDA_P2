#include "Vorac.h"
#include <cmath>
#include <algorithm>

static const double EPSILON = 1e-9;

Vorac::Vorac(const Dades &d, double preu, double tolerancia) : dades(d) {
    nComarques = d.nComarques();
    preuObjectiu = preu;
    sumaMin = nComarques * (preu - tolerancia * preu);
    sumaMax = nComarques * (preu + tolerancia * preu);

    for (int c = 0; c < nComarques; c++)
        for (size_t i = 0; i < d.establiments(c).size(); i++) {
            Candidat x;
            x.comarca = c;
            x.pos = (int) i;
            entrada.push_back(x);
        }

    seleccio.assign(nComarques, -1);
    nTriats = 0;
    sumaPreu = 0.0;
    grupUsat.assign(d.nGrups(), false);
    aparicions.assign(d.nActivitats(), 0);
}

bool Vorac::solucionar() {
    while (!esCompleta() && !entrada.empty()) {
        int p = seleccionarPrometedor();
        Candidat x = entrada[p];

        entrada[p] = entrada.back();        // treure de l'entrada
        entrada.pop_back();

        if (esCompletable(x))
            afegir(x);
    }
    return esCompleta();
}

vector<int> Vorac::obtSeleccio() const {
    return seleccio;
}

int Vorac::seleccionarPrometedor() const {
    int millor = -1;
    int millorNoves = 0, millorRepetides = 0;
    double millorDistancia = 0.0;

    for (size_t k = 0; k < entrada.size(); k++) {
        const Candidat &x = entrada[k];
        const Establiment &e = dades.establiments(x.comarca)[x.pos];

        int noves = 0, repetides = 0;
        for (size_t i = 0; i < e.obtActivitats().size(); i++) {
            int a = e.obtActivitats()[i];
            if (aparicions[a] == 0)
                noves++;
            else
                repetides += aparicions[a];
        }
        double distancia = fabs(e.obtPreu() - preuObjectiu);

        bool millora = false;
        if (millor == -1)
            millora = true;
        else if (noves != millorNoves)
            millora = noves > millorNoves;
        else if (repetides != millorRepetides)
            millora = repetides < millorRepetides;
        else if (distancia != millorDistancia)
            millora = distancia < millorDistancia;
        else if (x.comarca != entrada[millor].comarca)
            millora = x.comarca < entrada[millor].comarca;
        else
            millora = x.pos < entrada[millor].pos;

        if (millora) {
            millor = (int) k;
            millorNoves = noves;
            millorRepetides = repetides;
            millorDistancia = distancia;
        }
    }
    return millor;
}

bool Vorac::esCompletable(const Candidat &x) const {
    if (seleccio[x.comarca] != -1)
        return false;

    const Establiment &e = dades.establiments(x.comarca)[x.pos];
    if (e.obtGrup() != GRUP_INDEPENDENT && grupUsat[e.obtGrup()])
        return false;

    // cotes de preu de les comarques que encara no tenen establiment (sense comptar la de x),
    // tenint en compte només els establiments amb grup lliure després d'afegir x
    double minResta = 0.0, maxResta = 0.0;
    for (int c = 0; c < nComarques; c++) {
        if (c == x.comarca || seleccio[c] != -1)
            continue;

        const vector<Establiment> &v = dades.establiments(c);
        bool hiHaCandidat = false;
        double mn = 0.0, mx = 0.0;
        for (size_t i = 0; i < v.size(); i++) {
            int g = v[i].obtGrup();
            if (g != GRUP_INDEPENDENT && (g == e.obtGrup() || grupUsat[g]))
                continue;
            if (!hiHaCandidat) {
                mn = mx = v[i].obtPreu();
                hiHaCandidat = true;
            } else {
                mn = min(mn, v[i].obtPreu());
                mx = max(mx, v[i].obtPreu());
            }
        }
        if (!hiHaCandidat)
            return false;
        minResta += mn;
        maxResta += mx;
    }

    double suma = sumaPreu + e.obtPreu();
    return suma + minResta <= sumaMax + EPSILON && suma + maxResta >= sumaMin - EPSILON;
}

void Vorac::afegir(const Candidat &x) {
    const Establiment &e = dades.establiments(x.comarca)[x.pos];

    seleccio[x.comarca] = x.pos;
    nTriats++;
    sumaPreu += e.obtPreu();
    if (e.obtGrup() != GRUP_INDEPENDENT)
        grupUsat[e.obtGrup()] = true;
    for (size_t i = 0; i < e.obtActivitats().size(); i++)
        aparicions[e.obtActivitats()[i]]++;
}

bool Vorac::esCompleta() const {
    return nTriats == nComarques;
}
