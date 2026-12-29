#include "SolucionadorUna.h"

bool SolucionadorUna::solucionar(const Solucio &inicial) {
    encertat = false;
    sol = inicial;
    trobarUnaSolucio();

    return encertat;
}

Solucio SolucionadorUna::obtenirSolucio() const {
    if (!encertat)
        throw ("No s'ha trobat la solució");

    return sol;
}

void SolucionadorUna::trobarUnaSolucio() {
    Candidats iCan = sol.inicialitzarCandidats();

    while (!iCan.esFi() && !encertat) {
        if (sol.acceptable(iCan)) {
            sol.anotar(iCan);
            if (!sol.completa()) {
                trobarUnaSolucio();
                if (!encertat)
                    sol.desanotar(iCan);
            } else
                encertat = true;
        }
        iCan.seguent();
    }
}
