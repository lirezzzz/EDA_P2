#include "Establiment.h"

Establiment::Establiment(const string &nom, const string &tipus, double preu, int grup,
                         const vector<int> &activitats)
    : nom(nom), tipus(tipus), preu(preu), grup(grup), activitats(activitats) {
}

const string &Establiment::obtNom() const {
    return nom;
}

const string &Establiment::obtTipus() const {
    return tipus;
}

double Establiment::obtPreu() const {
    return preu;
}

int Establiment::obtGrup() const {
    return grup;
}

const vector<int> &Establiment::obtActivitats() const {
    return activitats;
}
