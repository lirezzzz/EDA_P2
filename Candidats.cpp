#include "Candidats.h"

Candidats::Candidats(int n) {
    iCan = 0;
    mida = n;
}

int Candidats::actual() const {
    if (esFi())
        throw ("No hi ha més candidats");

    return iCan;
}

bool Candidats::esFi() const {
    return iCan >= mida;
}

void Candidats::seguent() {
    if (esFi())
        throw ("No hi ha més candidats");

    iCan++;
}
