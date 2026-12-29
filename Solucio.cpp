#include "Solucio.h"
#include <algorithm>

// Marge per evitar errors d'arrodoniment amb els extrems de l'interval de preu.
static const double EPSILON = 1e-9;

Solucio::Solucio() {
    dades = NULL;
    nComarques = 0;
    sumaMin = sumaMax = 0.0;
    niv = 0;
    nDiferents = 0;
    sumaPreu = 0.0;
}

Solucio::Solucio(const Dades &d, double preu, double tolerancia) {
    dades = &d;
    nComarques = d.nComarques();
    sumaMin = nComarques * (preu - tolerancia * preu);
    sumaMax = nComarques * (preu + tolerancia * preu);
    niv = 0;
    elegits.assign(nComarques, -1);
    grupUsat.assign(d.nGrups(), false);
    aparicions.assign(d.nActivitats(), 0);
    nDiferents = 0;
    sumaPreu = 0.0;
}

Candidats Solucio::inicialitzarCandidats() const {
    return Candidats((int) dades->establiments(niv).size());
}

bool Solucio::acceptable(const Candidats &iCan) const {
    const Establiment &e = dades->establiments(niv)[iCan.actual()];

    if (e.obtGrup() != GRUP_INDEPENDENT && grupUsat[e.obtGrup()])
        return false;

    double suma = sumaPreu + e.obtPreu();
    // primer una comprovació barata amb les cotes precalculades i, si passa, la ajustada als grups
    return suma + dades->minPreuResta(niv + 1) <= sumaMax + EPSILON
        && suma + dades->maxPreuResta(niv + 1) >= sumaMin - EPSILON
        && cotesCompatibles(suma, e.obtGrup());
}

bool Solucio::cotesCompatibles(double suma, int grupNou) const {
    double minim = 0.0, maxim = 0.0;

    for (int c = niv + 1; c < nComarques; c++) {
        const vector<Establiment> &v = dades->establiments(c);
        bool hiHaCandidat = false;
        double mn = 0.0, mx = 0.0;

        for (size_t i = 0; i < v.size(); i++) {
            int g = v[i].obtGrup();
            if (g != GRUP_INDEPENDENT && (g == grupNou || grupUsat[g]))
                continue;
            if (!hiHaCandidat) {
                mn = mx = v[i].obtPreu();
                hiHaCandidat = true;
            } else {
                mn = min(mn, v[i].obtPreu());
                mx = max(mx, v[i].obtPreu());
            }
        }
        if (!hiHaCandidat)      // una comarca que falta es queda sense cap establiment possible
            return false;
        minim += mn;
        maxim += mx;
    }
    return suma + minim <= sumaMax + EPSILON && suma + maxim >= sumaMin - EPSILON;
}

void Solucio::anotar(const Candidats &iCan) {
    const Establiment &e = dades->establiments(niv)[iCan.actual()];

    elegits[niv] = iCan.actual();
    niv++;
    sumaPreu += e.obtPreu();
    if (e.obtGrup() != GRUP_INDEPENDENT)
        grupUsat[e.obtGrup()] = true;
    const vector<int> &acts = e.obtActivitats();
    for (size_t i = 0; i < acts.size(); i++) {
        if (aparicions[acts[i]] == 0)
            nDiferents++;
        aparicions[acts[i]]++;
    }
}

void Solucio::desanotar(const Candidats &iCan) {
    niv--;
    const Establiment &e = dades->establiments(niv)[iCan.actual()];

    elegits[niv] = -1;
    sumaPreu -= e.obtPreu();
    if (e.obtGrup() != GRUP_INDEPENDENT)
        grupUsat[e.obtGrup()] = false;
    const vector<int> &acts = e.obtActivitats();
    for (size_t i = 0; i < acts.size(); i++) {
        aparicions[acts[i]]--;
        if (aparicions[acts[i]] == 0)
            nDiferents--;
    }
}

bool Solucio::completa() const {
    return dades != NULL && niv == nComarques;
}

bool Solucio::potSerMillor(const Solucio &optima, const Candidats &iCan) const {
    if (!optima.completa())
        return true;

    const Establiment &e = dades->establiments(niv)[iCan.actual()];
    const vector<int> &propies = e.obtActivitats();

    // activitats que podrem tenir al final: les cobertes, les del candidat
    // i les que ofereix algun establiment de les comarques que queden
    int maxim = 0;
    for (int a = 0; a < dades->nActivitats(); a++) {
        bool cobertaPelCandidat = find(propies.begin(), propies.end(), a) != propies.end();
        if (aparicions[a] > 0 || cobertaPelCandidat || dades->activitatDisponible(niv + 1, a))
            maxim++;
    }
    // Només es poda si no pot arribar ni a empatar: amb empat encara podria millorar variació o preu.
    return maxim >= optima.nDiferents;
}

bool Solucio::esMillor(const Solucio &optima) const {
    if (!optima.completa())
        return true;

    if (nDiferents != optima.nDiferents)
        return nDiferents > optima.nDiferents;

    int v = variacio(), vo = optima.variacio();
    if (v != vo)
        return v < vo;

    return sumaPreu < optima.sumaPreu - EPSILON;
}

vector<int> Solucio::obtSeleccio() const {
    return elegits;
}

int Solucio::nActivitatsDiferents() const {
    return nDiferents;
}

int Solucio::variacio() const {
    int maxim = 0, minim = 0;
    bool primera = true;
    for (size_t a = 0; a < aparicions.size(); a++) {
        if (aparicions[a] == 0)
            continue;
        if (primera) {
            maxim = minim = aparicions[a];
            primera = false;
        } else {
            maxim = max(maxim, aparicions[a]);
            minim = min(minim, aparicions[a]);
        }
    }
    return maxim - minim;
}
