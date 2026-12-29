#ifndef DADES_H
#define DADES_H

#include <string>
#include <vector>
#include <map>
#include "Establiment.h"
using namespace std;

/**
 * @brief Dades dels establiments turístics i estructures auxiliars per als algoritmes.
 *
 * Funcionament en dues fases:
 *  - llegir(): llegeix el fitxer CSV i guarda els registres tal com apareixen.
 *  - preprocessar(): construeix les estructures que fan servir els algoritmes
 *    (identificadors d'activitats i grups, establiments per comarca ordenats i
 *    taules de cotes per al backtracking). El seu cost s'inclou en el temps de càlcul.
 *
 * Les comarques es numeren 0..nComarques()-1 per ordre de primera aparició al fitxer.
 */
class Dades {
public:
    /** @brief Crea unes dades buides. */
    Dades();

    /**
     * @brief Llegeix un fitxer CSV d'establiments (amb capçalera).
     * @pre  cert
     * @post Si el fitxer es pot obrir, guarda els registres llegits i retorna cert.
     *       Les línies buides s'ignoren i les línies mal formades s'ignoren amb un avís per cerr.
     *       Si no es pot obrir, retorna fals.
     */
    bool llegir(const string &fitxer);

    /** @brief Nombre d'establiments llegits del fitxer. */
    int nLlegits() const;

    /** @brief Nombre de comarques diferents del fitxer. */
    int nComarques() const;

    /**
     * @brief Construeix les estructures auxiliars dels algoritmes.
     * @pre  llegir() ha retornat cert.
     * @post Si nomesHotels, només es conserven els establiments de tipus "hotel".
     *       Dins de cada comarca els establiments queden ordenats per nombre d'activitats
     *       (de més a menys) i, en cas d'empat, per proximitat al preu objectiu (de més a menys).
     */
    void preprocessar(bool nomesHotels, double preuObjectiu);

    /** @brief Nom de la comarca c. @pre 0 <= c < nComarques() */
    const string &nomComarca(int c) const;

    /** @brief Establiments seleccionables de la comarca c (després de preprocessar). @pre 0 <= c < nComarques() */
    const vector<Establiment> &establiments(int c) const;

    /** @brief Nombre d'activitats diferents del fitxer. */
    int nActivitats() const;

    /** @brief Nom de l'activitat a. @pre 0 <= a < nActivitats() */
    const string &nomActivitat(int a) const;

    /** @brief Nombre de grups empresarials (sense comptar Independent). */
    int nGrups() const;

    /** @brief Nom del grup g. @pre g == GRUP_INDEPENDENT o 0 <= g < nGrups() */
    string nomGrup(int g) const;

    /**
     * @brief Suma dels preus mínims de les comarques c..nComarques()-1.
     * @pre  0 <= c <= nComarques() (si c == nComarques() val 0).
     */
    double minPreuResta(int c) const;

    /** @brief Suma dels preus màxims de les comarques c..nComarques()-1. @pre 0 <= c <= nComarques() */
    double maxPreuResta(int c) const;

    /** @brief Preu mínim dels establiments de la comarca c (0 si no en té). @pre 0 <= c < nComarques() */
    double minPreu(int c) const;

    /** @brief Preu màxim dels establiments de la comarca c (0 si no en té). @pre 0 <= c < nComarques() */
    double maxPreu(int c) const;

    /**
     * @brief Diu si l'activitat a és oferta per algun establiment de les comarques c..nComarques()-1.
     * @pre  0 <= c <= nComarques() i 0 <= a < nActivitats()
     */
    bool activitatDisponible(int c, int a) const;

private:
    /** Registre tal com surt del fitxer, abans del preprocessament. */
    struct Registre {
        int comarca;
        string nom;
        string tipus;
        double preu;
        string grup;
        vector<string> activitats;
    };

    // Fase de lectura
    vector<Registre> registres;
    vector<string> comarques;       // nom de cada comarca (per ordre de primera aparició)
    map<string, int> idComarca;

    // Fase de preprocessament
    vector<string> activitats;      // nom de cada activitat
    vector<string> grups;           // nom de cada grup (sense Independent)
    vector<vector<Establiment> > perComarca;
    vector<double> minPreuC, maxPreuC;
    vector<double> minResta, maxResta;          // sumes de cotes: posició c = comarques c..n-1
    vector<vector<bool> > disponible;           // disponible[c][a]: activitat a a les comarques c..n-1
};

#endif // DADES_H
