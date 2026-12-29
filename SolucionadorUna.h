#ifndef SOLUCIONADORUNA_H
#define SOLUCIONADORUNA_H

#include "Solucio.h"

/**
 * @brief Backtracking que busca una solució (la primera que troba).
 *
 * Segueix l'esquema "Backtracking Recursiu Una Solució" dels apunts: la variable
 * encertat s'inicialitza a fals i, quan se'n troba una solució completa, s'atura la cerca.
 */
class SolucionadorUna {
public:
    /**
     * @brief Cerca la primera solució a partir de la solució inicial.
     * @pre  inicial és una solució sense cap establiment triat.
     * @post Retorna cert si n'ha trobat una (i la guarda), fals si no n'hi ha cap.
     */
    bool solucionar(const Solucio &inicial);

    /**
     * @brief Retorna una còpia de la solució trobada.
     * @pre  s'ha executat solucionar i ha retornat cert (si no, llança una excepció).
     */
    Solucio obtenirSolucio() const;

private:
    /**
     * @pre  no encertat ^ sol és parcial
     * @post no encertat o (encertat ^ sol és completa)
     */
    void trobarUnaSolucio();

    // inv: no encertat o (encertat ^ sol completada)
    bool encertat;
    Solucio sol;
};

#endif // SOLUCIONADORUNA_H
