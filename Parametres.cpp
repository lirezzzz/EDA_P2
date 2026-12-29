#include "Parametres.h"
#include <cstdlib>

Parametres::Parametres() {
    demanaAjuda = false;
    p = 100.0;
    t = 0.1;
    hotels = false;
    algo = PRIMERA_SOLUCIO;
    algoIndicat = false;
}

// Retorna cert si el text és una de les opcions del programa.
static bool esOpcio(const string &s) {
    return s == "-h" || s == "--help" || s == "-v" || s == "-m" || s == "-p" || s == "-t"
        || s == "--hotels";
}

// Converteix tot el text a un double. Retorna fals si no és un número.
static bool aNumero(const string &s, double &valor) {
    char *fi;
    valor = strtod(s.c_str(), &fi);
    return !s.empty() && *fi == '\0';
}

bool Parametres::analitzar(int argc, char *argv[], string &missatge) {
    if (argc < 2) {
        missatge = "Falten arguments (\"p2 --help\" per ajuda)";
        return false;
    }

    bool fitxerIndicat = false;
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            demanaAjuda = true;
            return true;
        } else if (arg == "-v" || arg == "-m") {
            Algoritme nou = (arg == "-v") ? VORAC : MILLOR_SOLUCIO;
            if (algoIndicat && algo != nou) {
                missatge = "Error: Les opcions -v i -m no es poden fer servir alhora.";
                return false;
            }
            algo = nou;
            algoIndicat = true;
        } else if (arg == "--hotels") {
            hotels = true;
        } else if (arg == "-p" || arg == "-t") {
            if (i + 1 >= argc || esOpcio(argv[i + 1])) {
                missatge = "Error: Falta el valor de l'opció '" + arg + "'.";
                return false;
            }
            i++;
            double valor;
            if (!aNumero(argv[i], valor)) {
                missatge = "Error: El valor [" + string(argv[i]) + "] de l'opció '" + arg
                         + "' no és un número.";
                return false;
            }
            if (arg == "-p")
                p = valor;
            else
                t = valor;
        } else if (arg.size() > 1 && arg[0] == '-') {
            missatge = "Error: L'opció [" + arg + "] no existeix (\"p2 --help\" per ajuda).";
            return false;
        } else {
            if (fitxerIndicat) {
                missatge = "Error: Només es pot indicar un fitxer.";
                return false;
            }
            nomFitxer = arg;
            fitxerIndicat = true;
        }
    }

    if (!fitxerIndicat) {
        missatge = "Error: Falta el nom del fitxer.";
        return false;
    }
    if (!(p > 0) || !(t > 0)) {
        missatge = "Error: El preu objectiu i la tolerància han de ser positius.";
        return false;
    }
    return true;
}

bool Parametres::ajuda() const {
    return demanaAjuda;
}

double Parametres::preu() const {
    return p;
}

double Parametres::tolerancia() const {
    return t;
}

bool Parametres::nomesHotels() const {
    return hotels;
}

Algoritme Parametres::algoritme() const {
    return algo;
}

const string &Parametres::fitxer() const {
    return nomFitxer;
}

string Parametres::textAjuda() {
    return
        "Ús: ./p2 [-h] | [-v|-m] [-p <double>] [-t <double>] [--hotels] fitxer\n"
        "\n"
        "opció pot ser:\n"
        "  -h, --help       mostra aquest missatge d'ajuda i surt\n"
        "\n"
        "  -v               cerca ràpida amb un algoritme voraç\n"
        "  -m               cerca la millor solució:\n"
        "                   maximitza el nombre d'activitats i\n"
        "                   minimitza la variació\n"
        "  -p <double>      indica el preu mitjà objectiu per establiment (100 per defecte)\n"
        "  -t <double>      indica el marge de tolerància relatiu admès (0.10 per defecte)\n"
        "  --hotels         permet seleccionar només establiments de tipus hotel\n"
        "\n"
        "fitxer            fitxer CSV d'establiments turístics\n";
}
