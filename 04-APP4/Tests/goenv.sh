wsl
cd ~/projet
nix develop


# CBMC

#       # Vérification simple (les assert)
#       cbmc test.c

#       # Avec les vérifications automatiques courantes
#       cbmc test.c --bounds-check --pointer-check --signed-overflow-check

#       # Vérifier une fonction précise (au lieu de main)
#       cbmc test.c --function ma_fonction

#       # Limiter le déroulage des boucles
#       cbmc test.c --unwind 10 --unwinding-assertions



# Frama-c

#        ```c
#        /* @ assert (Test); */
#        ```

#        ```sh
#        e-acsl-gcc fichier-a-terster.c --rte='all'
#        ```

#        # Analyse de valeurs (EVA) : détecte les erreurs d'exécution possibles
#        frama-c -eva test.c

#        # Preuve de contrats ACSL (WP)
#        frama-c -wp abs.c

#        # WP avec les options de preuve habituelles
#        frama-c -wp -wp-rte abs.c

#        # Interface graphique
#        frama-c-gui -wp abs.c

