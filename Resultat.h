#ifndef RESULTAT_H
#define RESULTAT_H

#include <vector>
#include <ostream>
#include "Dades.h"
using namespace std;

/**
 * @brief Mostra una selecció d'establiments amb les seves estadístiques.
 *
 * Les estadístiques (activitats diferents, variació i preu mitjà) es calculen aquí
 * a partir de la selecció, de manera independent dels algorismes que l'han trobada.
 */
class Resultat {
public:
    /**
     * @brief Crea el resultat d'una selecció completa.
     * @pre  seleccio té una posició vàlida de Dades::establiments(c) per a cada comarca c.
     */
    Resultat(const Dades &dades, const vector<int> &seleccio);

    /** @brief Nombre d'activitats diferents cobertes. */
    int nActivitats() const;
    /** @brief Diferència entre el màxim i el mínim d'aparicions de les activitats cobertes. */
    int variacio() const;
    /** @brief Preu mitjà dels establiments seleccionats. */
    double preuMitja() const;

    /**
     * @brief Escriu la selecció i les estadístiques (sense el temps).
     * @post Una entrada per comarca (nom, grup, preu i activitats) i després activitats, variació i preu mitjà.
     */
    void mostrar(ostream &os) const;

private:
    const Dades &dades;
    vector<int> seleccio;
    int nDiferents;
    int var;
    double mitjana;
};

#endif // RESULTAT_H
