#ifndef CANDIDATS_H
#define CANDIDATS_H

/**
 * @brief Generador dels candidats d'un nivell del backtracking.
 *
 * Cada nivell correspon a una comarca i els candidats són les posicions dels
 * establiments d'aquella comarca. La classe no guarda els candidats: només
 * sap generar-los d'un en un (actual, esFi i seguent).
 */
class Candidats {
public:
    /**
     * @brief Inicialitza el generador per a n candidats (posicions 0..n-1).
     * @pre  n >= 0
     * @post El candidat actual és el primer; si n == 0 ja no en queden (esFi()).
     */
    Candidats(int n = 0);

    /**
     * @brief Candidat actual.
     * @pre  no esFi() (si no, llança una excepció).
     * @post Retorna la posició del candidat actual.
     */
    int actual() const;

    /** @brief Retorna cert si ja no queden candidats. */
    bool esFi() const;

    /**
     * @brief Passa al candidat següent.
     * @pre  no esFi() (si no, llança una excepció).
     */
    void seguent();

private:
    // inv: 0 <= iCan <= mida
    int iCan;
    int mida;
};

#endif // CANDIDATS_H
