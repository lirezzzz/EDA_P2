#ifndef SOLUCIO_H
#define SOLUCIO_H

#include <vector>
#include "Dades.h"
#include "Candidats.h"
using namespace std;

/**
 * @brief Solució parcial o completa del backtracking.
 *
 * Cada nivell correspon a una comarca (la comarca niv quan hi ha niv comarques ja triades)
 * i el candidat és la posició d'un establiment dins d'aquella comarca.
 * Guarda, a més de la selecció, les dades que permeten fer anotar/desanotar en O(activitats
 * de l'establiment): grups usats, aparicions de cada activitat, suma de preus i
 * nombre d'activitats diferents.
 */
class Solucio {
public:
    /** @brief Solució buida, que es fa servir com a valor per defecte. */
    Solucio();

    /**
     * @brief Solució inicial (sense cap establiment triat) per a unes dades preprocessades.
     * @pre  dades està preprocessat; preu > 0; tolerancia > 0.
     * @post El preu mitjà acceptat és l'interval [preu - tolerancia*preu, preu + tolerancia*preu].
     *       La referència a dades ha de continuar viva mentre es faci servir la solució.
     */
    Solucio(const Dades &dades, double preu, double tolerancia);

    /**
     * @brief Candidats del nivell actual.
     * @pre  no completa()
     * @post Retorna els establiments de la comarca del nivell actual.
     */
    Candidats inicialitzarCandidats() const;

    /**
     * @brief Diu si el candidat es pot afegir a la solució.
     * @pre  no completa() i no iCan.esFi()
     * @post Retorna cert si el grup empresarial de l'establiment no és ja a la solució
     *       (excepte Independent) i el preu mitjà final encara pot quedar dins de l'interval,
     *       tenint en compte els preus mínim i màxim de les comarques que falten.
     */
    bool acceptable(const Candidats &iCan) const;

    /**
     * @brief Afegeix el candidat a la solució.
     * @pre  iCan és acceptable
     */
    void anotar(const Candidats &iCan);

    /**
     * @brief Treu de la solució l'últim candidat anotat.
     * @pre  iCan és l'últim candidat anotat
     */
    void desanotar(const Candidats &iCan);

    /** @brief Retorna cert si ja s'ha triat un establiment de cada comarca. */
    bool completa() const;

    /**
     * @brief Diu si afegir el candidat encara pot donar una solució millor que l'òptima.
     * @pre  iCan és acceptable
     * @post Retorna fals si el nombre màxim d'activitats diferents que es poden arribar a cobrir
     *       (les ja cobertes, les del candidat i les disponibles a les comarques que falten)
     *       és inferior al de l'òptima. Si encara no hi ha òptima (no completa) retorna cert.
     */
    bool potSerMillor(const Solucio &optima, const Candidats &iCan) const;

    /**
     * @brief Diu si aquesta solució és millor que l'òptima.
     * @pre  completa()
     * @post Millor vol dir: més activitats diferents; en empat, menys variació;
     *       en empat, menys preu mitjà. Si optima no és completa, retorna cert.
     */
    bool esMillor(const Solucio &optima) const;

    /** @brief Establiment triat a cada comarca (posició dins de Dades::establiments(c)); -1 si encara no n'hi ha. */
    vector<int> obtSeleccio() const;

private:
    /**
     * Retorna cert si, havent triat un establiment del grup grupNou amb la suma de preus suma,
     * les comarques niv+1..nComarques-1 encara poden aconseguir una suma dins dels límits
     * fent servir només establiments de grups lliures (o Independent).
     */
    bool cotesCompatibles(double suma, int grupNou) const;

    /** Nombre d'activitats diferents cobertes. */
    int nActivitatsDiferents() const;
    /** Diferència entre el màxim i el mínim d'aparicions de les activitats cobertes. */
    int variacio() const;

    // inv: 0 <= niv <= nComarques ^ elegits[0..niv-1] són posicions vàlides
    //      ^ sumaPreu = suma dels preus triats ^ aparicions[a] = nombre de triats amb l'activitat a
    //      ^ nDiferents = nombre d'activitats amb aparicions > 0
    //      ^ grupUsat[g] <=> algun triat és del grup g
    const Dades *dades;
    int nComarques;
    double sumaMin, sumaMax;        // límits de la suma de preus (nComarques * preu mitjà permès)
    int niv;
    vector<int> elegits;
    vector<bool> grupUsat;
    vector<int> aparicions;
    int nDiferents;
    double sumaPreu;
};

#endif // SOLUCIO_H
