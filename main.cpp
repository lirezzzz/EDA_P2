/*
   Pràctica 2 d'EDA: configuració d'una ruta turística.
   Entrada: paràmetres de la línia de comandes (vegeu --help) i un fitxer CSV d'establiments.
   Sortida: un establiment per comarca, nombre d'activitats diferents cobertes, variació,
            preu mitjà i temps de càlcul (o un missatge si no hi ha solució).
 */
#include <iostream>
#include <chrono>
#include <vector>
#include "Parametres.h"
#include "Dades.h"
#include "Solucio.h"
#include "SolucionadorUna.h"
#include "SolucionadorMillor.h"
#include "Vorac.h"
#include "Resultat.h"
using namespace std;

int main(int argc, char *argv[]) {
    try {
        Parametres par;
        string error;

        if (!par.analitzar(argc, argv, error)) {
            cerr << error << endl;
            return 1;
        }
        if (par.ajuda()) {
            cout << Parametres::textAjuda();
            return 0;
        }

        Dades dades;
        if (!dades.llegir(par.fitxer())) {
            cerr << "Error: El fitxer [" << par.fitxer()
                 << "] no es pot obrir. Repassa el nom i permisos." << endl;
            return 1;
        }
        cout << "==> " << dades.nLlegits() << " establiments llegits en "
             << dades.nComarques() << " comarques." << endl << endl;

        // El temps inclou el preprocessament de les dades i l'execució de l'algorisme.
        chrono::steady_clock::time_point inici = chrono::steady_clock::now();

        dades.preprocessar(par.nomesHotels(), par.preu());

        bool trobada = false;
        vector<int> seleccio;
        if (dades.nComarques() > 0) {
            if (par.algoritme() == VORAC) {
                Vorac vorac(dades, par.preu(), par.tolerancia());
                trobada = vorac.solucionar();
                if (trobada)
                    seleccio = vorac.obtSeleccio();
            } else {
                Solucio inicial(dades, par.preu(), par.tolerancia());
                if (par.algoritme() == MILLOR_SOLUCIO) {
                    SolucionadorMillor algBack;
                    Solucio optima = algBack.solucionar(inicial);
                    trobada = optima.completa();
                    if (trobada)
                        seleccio = optima.obtSeleccio();
                } else {
                    SolucionadorUna algBack;
                    trobada = algBack.solucionar(inicial);
                    if (trobada)
                        seleccio = algBack.obtenirSolucio().obtSeleccio();
                }
            }
        }

        chrono::duration<double> temps = chrono::steady_clock::now() - inici;

        if (trobada) {
            Resultat resultat(dades, seleccio);
            resultat.mostrar(cout);
        } else if (par.algoritme() == VORAC)
            cout << "No s'ha pogut trobar una solució" << endl;
        else
            cout << "No hi ha solució per la configuració indicada" << endl;
        cout << "Temps: " << temps.count() << " segons" << endl;
    } catch (const char *missatge) {
        cerr << "Error: " << missatge << endl;
        return 1;
    } catch (const exception &e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
