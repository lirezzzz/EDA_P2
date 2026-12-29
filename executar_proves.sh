#!/bin/bash
# Executa el joc de proves sobre ./p2, una prova darrere l'altra, sense preguntar res.
#
#   ./executar_proves.sh            compila, executa les proves i les compara amb proves/<nom>.out
#   ./executar_proves.sh --genera   (re)genera els fitxers proves/<nom>.out amb la sortida actual
#
# Cada línia de LLISTA és "nom|arguments". Se'n guarda la sortida estàndard i la d'errors.
# La línia "Temps: ..." canvia a cada execució, de manera que no es compara.

cd "$(dirname "$0")" || exit 1

LLISTA=(
    # --- paràmetres i errors
    "err_sense_args|"
    "ajuda|--help"
    "ajuda_curta|-h"
    "err_falta_valor_p|-p -t 0.1 dades/turismeCurt.csv"
    "err_falta_valor_t|-p 90 -t"
    "err_falta_fitxer|-p 90"
    "err_falta_fitxer_t|-t 0.1"
    "err_preu_zero|-p 0 dades/turismeCurt.csv"
    "err_tolerancia_negativa|-t -0.1 dades/turismeCurt.csv"
    "err_fitxer_inexistent|-p 90 noexisteix.csv"
    "err_v_i_m|-v -m dades/turismeCurt.csv"
    "err_opcio_desconeguda|-x dades/turismeCurt.csv"
    "err_valor_no_numeric|-p abc dades/turismeCurt.csv"
    "err_dos_fitxers|dades/turismeCurt.csv dades/establiments_llarg.csv"

    # --- fitxer curt (exemples de l'enunciat)
    "curt_vorac|-v -p 80 -t 0.05 dades/turismeCurt.csv"
    "curt_primera|-p 80 -t 0.05 dades/turismeCurt.csv"
    "curt_millor|-m -p 80 -t 0.05 dades/turismeCurt.csv"
    "curt_impossible|-m -p 500 -t 0.01 dades/turismeCurt.csv"
    "curt_impossible_primera|-p 500 -t 0.01 dades/turismeCurt.csv"
    "curt_impossible_vorac|-v -p 500 -t 0.01 dades/turismeCurt.csv"
    "curt_defecte|dades/turismeCurt.csv"
    "curt_millor_defecte|-m dades/turismeCurt.csv"
    "curt_vorac_defecte|-v dades/turismeCurt.csv"
    "curt_hotels_millor|-m --hotels -p 110 dades/turismeCurt.csv"
    "curt_hotels_primera|--hotels dades/turismeCurt.csv"
    "curt_hotels_vorac|-v --hotels -p 110 dades/turismeCurt.csv"
    "curt_tolerancia_gran|-m -p 90 -t 0.5 dades/turismeCurt.csv"
    "curt_ordre_opcions|dades/turismeCurt.csv -m -t 0.05 -p 80"

    # --- fitxer llarg (el backtracking de la millor solució no acaba en un temps raonable)
    "llarg_primera|dades/establiments_llarg.csv"
    "llarg_vorac|-v dades/establiments_llarg.csv"
    "llarg_primera_p95|-p 95 -t 0.05 dades/establiments_llarg.csv"
    "llarg_vorac_p95|-v -p 95 -t 0.05 dades/establiments_llarg.csv"
    "llarg_hotels|--hotels dades/establiments_llarg.csv"
    "llarg_hotels_vorac|-v --hotels dades/establiments_llarg.csv"

    # --- casos límit
    "una_comarca|-m dades/una_comarca.csv"
    "una_comarca_vorac|-v dades/una_comarca.csv"
    "sense_hotels_hotels|-m --hotels dades/sense_hotels.csv"
    "sense_hotels_normal|-m dades/sense_hotels.csv"
    "mateix_grup_millor|-m dades/mateix_grup.csv"
    "mateix_grup_primera|dades/mateix_grup.csv"
    "mateix_grup_vorac|-v dades/mateix_grup.csv"
    "format_estrany|-m dades/format_estrany.csv"
    "fitxer_buit|-m dades/buit.csv"
    "fitxer_buit_vorac|-v dades/buit.csv"
)

GENERA=0
[ "$1" = "--genera" ] && GENERA=1

make -s p2 || { echo "No s'ha pogut compilar"; exit 1; }
mkdir -p proves

total=0
fallades=0
for entrada in "${LLISTA[@]}"; do
    nom="${entrada%%|*}"
    args="${entrada#*|}"
    total=$((total + 1))

    # shellcheck disable=SC2086
    ./p2 $args 2>&1 | sed 's/^Temps: .*/Temps: <variable>/' > "proves/$nom.tmp"

    if [ $GENERA -eq 1 ]; then
        mv "proves/$nom.tmp" "proves/$nom.out"
        echo "generada: $nom"
    elif diff -q "proves/$nom.tmp" "proves/$nom.out" > /dev/null 2>&1; then
        echo "OK      $nom   (./p2 $args)"
        rm -f "proves/$nom.tmp"
    else
        echo "FALLA   $nom   (./p2 $args)"
        diff "proves/$nom.out" "proves/$nom.tmp" | head -10
        fallades=$((fallades + 1))
    fi
done

if [ $GENERA -eq 0 ]; then
    echo
    echo "$((total - fallades)) de $total proves correctes."
    [ $fallades -eq 0 ] || exit 1
fi
