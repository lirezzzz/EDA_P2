#include "SolucionadorMillor.h"

Solucio SolucionadorMillor::solucionar(const Solucio &inicial) {
    Solucio actual = inicial;

    optima = inicial;
    trobarMillor(actual);

    return optima;
}

void SolucionadorMillor::trobarMillor(Solucio &actual) {
    Candidats iCan = actual.inicialitzarCandidats();

    while (!iCan.esFi()) {
        if (actual.acceptable(iCan) && actual.potSerMillor(optima, iCan)) {
            actual.anotar(iCan);
            if (!actual.completa())
                trobarMillor(actual);
            else if (actual.esMillor(optima))
                optima = actual;    // operador d'assignació
            actual.desanotar(iCan);
        }
        iCan.seguent();
    }
}
