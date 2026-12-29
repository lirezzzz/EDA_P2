#ifndef ESTABLIMENT_H
#define ESTABLIMENT_H

#include <string>
#include <vector>
using namespace std;

/** Identificador de grup empresarial dels establiments que no pertanyen a cap grup. */
const int GRUP_INDEPENDENT = -1;

/**
 * @brief Un establiment turístic llegit del fitxer de dades.
 *
 * El grup empresarial i les activitats es guarden com a enters (identificadors
 * assignats per la classe Dades), de manera que les comparacions són O(1).
 */
class Establiment {
public:
    /**
     * @brief Crea un establiment.
     * @pre  grup és GRUP_INDEPENDENT o un identificador de grup vàlid; activitats no té repeticions.
     * @post L'establiment guarda totes les dades rebudes.
     */
    Establiment(const string &nom, const string &tipus, double preu, int grup,
                const vector<int> &activitats);

    /** @brief Nom de l'establiment. */
    const string &obtNom() const;
    /** @brief Tipus d'establiment (hotel, hostal, agroturisme, ...). */
    const string &obtTipus() const;
    /** @brief Preu de l'establiment. */
    double obtPreu() const;
    /** @brief Identificador del grup empresarial (GRUP_INDEPENDENT si no en té). */
    int obtGrup() const;
    /** @brief Identificadors de les activitats que ofereix. */
    const vector<int> &obtActivitats() const;

private:
    string nom;
    string tipus;
    double preu;
    int grup;
    vector<int> activitats;
};

#endif // ESTABLIMENT_H
