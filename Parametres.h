#ifndef PARAMETRES_H
#define PARAMETRES_H

#include <string>
using namespace std;

/** Algorisme que s'ha demanat executar. */
enum Algoritme {
    PRIMERA_SOLUCIO,    ///< backtracking que retorna la primera solució vàlida (per defecte)
    MILLOR_SOLUCIO,     ///< backtracking que retorna la millor solució (-m)
    VORAC               ///< algorisme voraç (-v)
};

/**
 * @brief Paràmetres de la línia de comandes.
 */
class Parametres {
public:
    /** @brief Paràmetres amb els valors per defecte: preu 100, tolerància 0.1, primera solució. */
    Parametres();

    /**
     * @brief Analitza els arguments del programa.
     * @pre  argc >= 1
     * @post Retorna cert si són correctes (o si s'ha demanat l'ajuda: aleshores ajuda() és cert).
     *       Si no, retorna fals i missatge conté l'error que s'ha de mostrar.
     */
    bool analitzar(int argc, char *argv[], string &missatge);

    /** @brief Retorna cert si s'ha demanat l'ajuda (-h, --help). */
    bool ajuda() const;
    /** @brief Preu mitjà objectiu. */
    double preu() const;
    /** @brief Marge de tolerància relatiu. */
    double tolerancia() const;
    /** @brief Retorna cert si només es poden seleccionar hotels. */
    bool nomesHotels() const;
    /** @brief Algorisme que s'ha de fer servir. */
    Algoritme algoritme() const;
    /** @brief Nom del fitxer de dades. */
    const string &fitxer() const;

    /** @brief Text d'ajuda del programa. */
    static string textAjuda();

private:
    bool demanaAjuda;
    double p;
    double t;
    bool hotels;
    Algoritme algo;
    bool algoIndicat;
    string nomFitxer;
};

#endif // PARAMETRES_H
