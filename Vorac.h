#ifndef VORAC_H
#define VORAC_H

#include <vector>
#include "Dades.h"
using namespace std;

/**
 * @brief Algorisme voraç per trobar ràpidament una selecció d'establiments.
 *
 * Segueix l'esquema voraç dels apunts:
 * @code
 * Solucio := buida
 * MENTRE NO Solucio.EsCompleta() AND NO Entrada.EsBuit() FER
 *     x := SeleccionarPrometedor(Entrada)
 *     Entrada.Treure(x)
 *     SI Solucio.EsCompletable(x) LLAVORS Solucio.Afegir(x)
 * @endcode
 * L'entrada és el conjunt de tots els establiments de totes les comarques. No garanteix
 * trobar una solució ni que sigui òptima: només intenta trobar-ne una de vàlida ràpidament.
 */
class Vorac {
public:
    /**
     * @brief Prepara l'algorisme per a unes dades preprocessades.
     * @pre  dades està preprocessat; preu > 0; tolerancia > 0.
     * @post La solució és buida i l'entrada conté tots els establiments.
     */
    Vorac(const Dades &dades, double preu, double tolerancia);

    /**
     * @brief Executa l'algorisme voraç.
     * @pre  no s'ha executat abans.
     * @post Retorna cert si ha aconseguit una solució completa i vàlida.
     */
    bool solucionar();

    /**
     * @brief Selecció trobada.
     * @post Per a cada comarca, la posició de l'establiment dins de Dades::establiments(c) (-1 si no n'hi ha).
     */
    vector<int> obtSeleccio() const;

private:
    /** Un establiment de l'entrada: comarca i posició dins la comarca. */
    struct Candidat {
        int comarca;
        int pos;
    };

    /**
     * @brief Posició a l'entrada del candidat més prometedor.
     * @pre  l'entrada no és buida
     * @post Es prefereix, per aquest ordre: el que aporta més activitats noves; el que repeteix
     *       activitats menys representades (menys variació); el preu més proper al preu objectiu;
     *       i, per desempatar de manera determinista, comarca i posició més petites.
     */
    int seleccionarPrometedor() const;

    /**
     * @brief Diu si afegir el candidat a la solució encara permet completar-la.
     * @post Cert si la seva comarca encara no té establiment, el seu grup no s'ha fet servir
     *       (excepte Independent) i el preu mitjà final encara pot quedar dins l'interval amb
     *       els preus mínim i màxim de les comarques que falten.
     */
    bool esCompletable(const Candidat &x) const;

    /** @brief Afegeix el candidat a la solució. @pre esCompletable(x) */
    void afegir(const Candidat &x);

    /** @brief Retorna cert si hi ha un establiment triat a cada comarca. */
    bool esCompleta() const;

    const Dades &dades;
    int nComarques;
    double preuObjectiu;
    double sumaMin, sumaMax;        // límits de la suma de preus

    vector<Candidat> entrada;       // candidats que encara no s'han considerat
    vector<int> seleccio;           // establiment triat a cada comarca (-1 si cap)
    int nTriats;
    double sumaPreu;
    vector<bool> grupUsat;
    vector<int> aparicions;
};

#endif // VORAC_H
