#ifndef SOLUCIONADORMILLOR_H
#define SOLUCIONADORMILLOR_H

#include "Solucio.h"

/**
 * @brief Backtracking que busca la millor solució.
 *
 * Segueix l'esquema "Backtracking Recursiu Solució Òptima" dels apunts: es
 * recorre l'arbre de possibilitats podant les branques que no poden millorar
 * l'òptima guardada fins al moment.
 */
class SolucionadorMillor {
public:
    /**
     * @brief Cerca la millor solució a partir de la solució inicial.
     * @pre  inicial és una solució sense cap establiment triat.
     * @post Retorna la millor solució trobada. Si no n'hi ha cap, retorna una solució
     *       que no és completa (inicial).
     */
    Solucio solucionar(const Solucio &inicial);

private:
    /**
     * @pre  actual conté la solució parcial que s'està construint.
     * @post S'han explorat totes les branques que podien millorar l'òptima i s'ha guardat la millor.
     */
    void trobarMillor(Solucio &actual);

    // inv: optima conté la millor solució completa trobada (o no és completa si encara no n'hi ha cap)
    Solucio optima;
};

#endif // SOLUCIONADORMILLOR_H
