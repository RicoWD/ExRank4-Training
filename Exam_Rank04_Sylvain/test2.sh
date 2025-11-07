#!/usr/bin/env bash
###############################################################################
#  test_fds.sh : torture FD + visu live                                        #
#  -------------------------------------------------------------------------  #
#  • fixe RLIMIT_NOFILE à 30                                                  #
#  • lance microshell sous strace (-ff : 1 log / processus)                   #
#  • affiche en temps-réel le nb de FD du      processus racine (barre ASCII) #
#  • vérifie qu’aucun pipe() n’a échoué                                       #
###############################################################################

set -euo pipefail

# ── compilation ────────────────────────────────────────────────────────────────
cc microshell_lapinou.c -o microshell

# ── limite « 30 fichiers » ─────────────────────────────────────────────────────
ulimit -n 30

# ── fabrique une ligne de 200 pipes ────────────────────────────────────────────
args=( /bin/echo x )
for ((i=0;i<200;i++)); do args+=( "|" /bin/cat ); done
args+=( "|" /usr/bin/wc -l )

# ── lance microshell sous strace ───────────────────────────────────────────────
echo -e "\e[1;34m[ strace launched – FD ops only ]\e[0m"

strace -q -ff -e trace=pipe,dup2,close \
       -o /tmp/ms_trace \
       ./microshell "${args[@]}" \
       > /tmp/ms_out &
pid=$!

# ── visu live du nb de FD ──────────────────────────────────────────────────────
(
    trap 'exit 0' INT
    echo
    while kill -0 "$pid" 2>/dev/null; do
        n=$(ls /proc/$pid/fd | wc -l)
        printf "\rFD ouverts %2d | %-30s" "$n" "$(printf '%*s' "$n" '' | tr ' ' '#')"
        sleep 0.05
    done
    echo
) &

wait $pid
echo -e "\e[1;34m[ microshell terminé ]\e[0m"

# ── validation ────────────────────────────────────────────────────────────────
if grep -q "EMFILE" /tmp/ms_trace*; then
    echo -e "\e[1;31m❌  pipe() a échoué : fuite de FD\e[0m"
    exit 1
fi

echo -e "\e[1;32m✅  aucun dépassement de la limite, gestion des FD OK\e[0m"
echo -e "\n--- sortie microshell ---"
cat /tmp/ms_out
