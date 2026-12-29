#include "Resultat.h"
#include <algorithm>
#include <iomanip>

// Nombre de caràcters visibles d'un text UTF-8 (per alinear els noms amb accents).
static int caractersVisibles(const string &s) {
    int n = 0;
    for (size_t i = 0; i < s.size(); i++)
        if ((s[i] & 0xC0) != 0x80)
            n++;
    return n;
}

Resultat::Resultat(const Dades &d, const vector<int> &sel) : dades(d), seleccio(sel) {
    vector<int> aparicions(d.nActivitats(), 0);
    double suma = 0.0;

    for (int c = 0; c < d.nComarques(); c++) {
        const Establiment &e = d.establiments(c)[seleccio[c]];
        suma += e.obtPreu();
        for (size_t i = 0; i < e.obtActivitats().size(); i++)
            aparicions[e.obtActivitats()[i]]++;
    }

    nDiferents = 0;
    int maxim = 0, minim = 0;
    for (size_t a = 0; a < aparicions.size(); a++) {
        if (aparicions[a] == 0)
            continue;
        if (nDiferents == 0)
            maxim = minim = aparicions[a];
        else {
            maxim = max(maxim, aparicions[a]);
            minim = min(minim, aparicions[a]);
        }
        nDiferents++;
    }
    var = maxim - minim;
    mitjana = d.nComarques() > 0 ? suma / d.nComarques() : 0.0;
}

int Resultat::nActivitats() const {
    return nDiferents;
}

int Resultat::variacio() const {
    return var;
}

double Resultat::preuMitja() const {
    return mitjana;
}

void Resultat::mostrar(ostream &os) const {
    const int AMPLADA = 20;

    for (int c = 0; c < dades.nComarques(); c++) {
        const Establiment &e = dades.establiments(c)[seleccio[c]];
        const string &comarca = dades.nomComarca(c);

        os << comarca << string(max(0, AMPLADA - caractersVisibles(comarca)), ' ') << ": "
           << e.obtNom() << " (" << dades.nomGrup(e.obtGrup()) << ")" << endl;
        os << "   Preu: " << e.obtPreu() << " euros. Activitats: ";
        for (size_t i = 0; i < e.obtActivitats().size(); i++) {
            if (i > 0)
                os << ", ";
            os << dades.nomActivitat(e.obtActivitats()[i]);
        }
        os << endl;
    }
    os << endl;
    os << "Num. activitats: " << nDiferents << "; variació: " << var << endl;
    os << "Preu mitjà: " << mitjana << endl;
}
