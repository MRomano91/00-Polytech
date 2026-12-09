# Installer et utiliser CBMC + Frama-C avec Nix (sous Windows)

Ce guide explique comment utiliser le `flake.nix` fourni par le prof pour avoir **CBMC** et **Frama-C** sur une machine Windows.

> Nix ne tourne pas directement sous Windows. On passe donc par **WSL2** (un Linux intégré à Windows), puis on installe Nix dedans.

Le `flake.nix` installe automatiquement : `frama-c`, `cbmc`, `gcc`, `cmake`, `gnumake`, `gmp`, `pkg-config`, `python 3.14` (+ `pytest`, `hypothesis`) et `graphviz`.

---

## Sommaire

1. [Installer WSL2 + Ubuntu](#1-installer-wsl2--ubuntu)
2. [Ouvrir le terminal Ubuntu](#2-ouvrir-le-terminal-ubuntu)
3. [Installer Nix](#3-installer-nix)
4. [Préparer le projet](#4-préparer-le-projet)
5. [Lancer l'environnement](#5-lancer-lenvironnement)
6. [Utiliser CBMC](#6-utiliser-cbmc)
7. [Utiliser Frama-C](#7-utiliser-frama-c)
8. [Travailler confortablement (VS Code)](#8-travailler-confortablement-vs-code)
9. [Problèmes fréquents](#9-problèmes-fréquents)
10. [Aide-mémoire](#10-aide-mémoire)

---

## 1. Installer WSL2 + Ubuntu

Ouvrir **PowerShell en administrateur** (clic droit sur le menu Démarrer, puis « Terminal (admin) ») et taper :

```powershell
wsl --install -d Ubuntu
```

- Redémarrer le PC si Windows le demande.
- Au premier lancement d'Ubuntu, créer un **nom d'utilisateur** et un **mot de passe** (le mot de passe ne s'affiche pas quand on le tape, c'est normal).

Vérifier que WSL est bien en version 2 :

```powershell
wsl -l -v
```

La colonne `VERSION` doit afficher `2`.

---

## 2. Ouvrir le terminal Ubuntu

**Toutes les commandes suivantes se tapent dans ce terminal Ubuntu**, pas dans PowerShell ni dans l'invite de commandes Windows. Il y a plusieurs façons de l'ouvrir :

**Méthode 1 : menu Démarrer (la plus simple)**
1. Appuyer sur la touche **Windows**.
2. Taper `Ubuntu`.
3. Cliquer sur l'application **Ubuntu**.

**Méthode 2 : Windows Terminal**
1. Ouvrir **Terminal** (clic droit sur le menu Démarrer, puis « Terminal »).
2. Cliquer sur la petite flèche `v` à côté de l'onglet `+`.
3. Choisir **Ubuntu**.

**Méthode 3 : depuis PowerShell**
```powershell
wsl
```

**Méthode 4 : depuis l'explorateur de fichiers**
Se placer dans un dossier, taper `wsl` dans la barre d'adresse, puis Entrée.

### Comment savoir qu'on est dans Ubuntu ?

L'invite de commande ressemble à ceci :

```
ton_utilisateur@NOM-DU-PC:~$
```

Si tu vois plutôt `PS C:\Users\...>`, tu es dans PowerShell : tape `wsl` pour passer sous Ubuntu.

### Quitter le terminal Ubuntu

```bash
exit
```

ou fermer la fenêtre.

> **Astuce** : dans Windows Terminal, tu peux définir Ubuntu comme profil par défaut (Paramètres, puis « Démarrage », puis « Profil par défaut »). Il s'ouvrira alors directement dessus.

---

## 3. Installer Nix

Dans le terminal Ubuntu :

```bash
curl --proto '=https' --tlsv1.2 -sSf -L https://install.determinate.systems/nix | sh -s -- install
```

- Répondre `y` (ou `yes`) quand on demande confirmation.
- **Fermer puis rouvrir** le terminal Ubuntu à la fin.

Vérifier :

```bash
nix --version
```

Cet installeur active directement les **flakes** (nécessaires pour le `flake.nix`).

### Si les flakes ne sont pas activés

Si une commande se plaint de `experimental feature 'flakes'` ou `nix-command` :

```bash
mkdir -p ~/.config/nix
echo "experimental-features = nix-command flakes" >> ~/.config/nix/nix.conf
```

---

## 4. Préparer le projet

Créer un dossier de travail **dans le système de fichiers Linux** (pas dans `/mnt/c/...`, c'est beaucoup plus lent) :

```bash
mkdir -p ~/projet
cd ~/projet
```

Copier le `flake.nix` du prof dans ce dossier. Deux méthodes :

**Méthode A : depuis l'explorateur Windows.** Taper dans la barre d'adresse :

```
\\wsl$\Ubuntu\home\TON_UTILISATEUR\projet
```

puis glisser-déposer `flake.nix` dedans.

**Méthode B : en ligne de commande.** Si le fichier est dans les Téléchargements :

```bash
cp /mnt/c/Users/TON_NOM_WINDOWS/Downloads/flake.nix ~/projet/
```

Vérifier :

```bash
ls ~/projet
# doit afficher : flake.nix
```

---

## 5. Lancer l'environnement

```bash
cd ~/projet
nix develop
```

- **La première fois**, Nix télécharge et prépare tous les outils : ça peut prendre plusieurs minutes. Les fois suivantes, c'est quasi instantané.
- Une fois terminé, on est dans un shell où tous les outils sont disponibles.

Vérifier que tout fonctionne :

```bash
cbmc --version
frama-c -version
gcc --version
```

**Pour sortir** de l'environnement :

```bash
exit
```

**Pour y retourner** : refaire `cd ~/projet && nix develop`.

> Les outils ne sont disponibles **que dans ce shell** `nix develop`. En dehors, `cbmc` et `frama-c` ne seront pas trouvés : c'est normal.

---

## 6. Utiliser CBMC

CBMC vérifie un programme C par *model checking* (débordements, accès hors limites, assertions, etc.).

Exemple de fichier `test.c` :

```c
#include <assert.h>

int main() {
    int x;
    int y = x + 1;      // x non initialisé : valeur quelconque
    assert(y > x);      // faux si x == INT_MAX (débordement)
    return 0;
}
```

Commandes de base :

```bash
# Vérification simple (les assert)
cbmc test.c

# Avec les vérifications automatiques courantes
cbmc test.c --bounds-check --pointer-check --signed-overflow-check

# Vérifier une fonction précise (au lieu de main)
cbmc test.c --function ma_fonction

# Limiter le déroulage des boucles
cbmc test.c --unwind 10 --unwinding-assertions
```

Lecture du résultat :

- `VERIFICATION SUCCESSFUL` : aucune violation trouvée (dans les bornes données).
- `VERIFICATION FAILED` : CBMC a trouvé un contre-exemple, il affiche la trace qui y mène.

Options utiles :

| Option | Rôle |
|---|---|
| `--bounds-check` | Détecte les accès hors tableau |
| `--pointer-check` | Détecte les pointeurs invalides / NULL |
| `--signed-overflow-check` | Détecte les débordements d'entiers signés |
| `--unwind N` | Déroule les boucles N fois |
| `--unwinding-assertions` | Vérifie que N est suffisant |
| `--trace` | Affiche la trace du contre-exemple |
| `--function f` | Point d'entrée = fonction `f` |

---

## 7. Utiliser Frama-C

Frama-C analyse et prouve des programmes C, avec des plugins (EVA, WP, etc.).

Exemple de fichier `abs.c` avec un contrat ACSL :

```c
/*@ requires x > -2147483648;
    ensures \result >= 0;
    ensures \result == x || \result == -x;
*/
int abs(int x) {
    return x < 0 ? -x : x;
}
```

Commandes de base :

```bash
# Analyse de valeurs (EVA) : détecte les erreurs d'exécution possibles
frama-c -eva test.c

# Preuve de contrats ACSL (WP)
frama-c -wp abs.c

# WP avec les options de preuve habituelles
frama-c -wp -wp-rte abs.c

# Interface graphique
frama-c-gui -wp abs.c
```

Lecture du résultat avec WP : chaque propriété est marquée `Proved` (prouvée) ou `Unknown` / `Timeout` (non prouvée).

Options utiles :

| Option | Rôle |
|---|---|
| `-eva` | Analyse de valeurs |
| `-wp` | Preuve déductive (contrats ACSL) |
| `-wp-rte` | Ajoute les vérifications d'erreurs d'exécution |
| `-wp-timeout N` | Délai de preuve par propriété (secondes) |
| `-wp-prover alt-ergo,z3` | Choisit les prouveurs |
| `-main f` | Fonction d'entrée pour EVA |

### Interface graphique (`frama-c-gui`)

- **Windows 11** : ça marche normalement tout seul grâce à WSLg.
- **Windows 10** : il faut un serveur X (par exemple VcXsrv). Sinon, utiliser la ligne de commande, qui suffit pour la plupart des travaux.

---

## 8. Travailler confortablement (VS Code)

1. Installer [VS Code](https://code.visualstudio.com/) sous Windows.
2. Installer l'extension **WSL** (Microsoft).
3. Dans le terminal Ubuntu :

```bash
cd ~/projet
code .
```

VS Code s'ouvre connecté à WSL : on édite les fichiers sous Windows et on lance `nix develop`, `cbmc` et `frama-c` dans le terminal intégré (`Ctrl + ù` ou `Ctrl + \``).

---

## 9. Problèmes fréquents

**`nix: command not found`**
Fermer et rouvrir le terminal Ubuntu. Sinon : `. /nix/var/nix/profiles/default/etc/profile.d/nix-daemon.sh`

**`experimental feature 'flakes'` / `nix-command`**
Voir la section « Si les flakes ne sont pas activés » plus haut.

**`error: ... flake.nix ... does not exist` ou « path is not tracked »**
Être bien dans le dossier qui contient `flake.nix` (`ls` pour vérifier). Si le dossier est un dépôt git, Nix ignore les fichiers non ajoutés : faire `git add flake.nix`.

**Le premier `nix develop` est très long**
Normal : tout est téléchargé une seule fois. Les lancements suivants sont rapides.

**Erreur réseau / téléchargement qui échoue**
Relancer `nix develop`. Vérifier la connexion (certains réseaux de fac bloquent des domaines).

**Lenteur extrême**
Vérifier que le projet est dans `~/projet` (Linux) et pas dans `/mnt/c/...` (Windows).

**`WSL 2 requires an update to its kernel component`**
Dans PowerShell admin : `wsl --update`, puis relancer.

**La virtualisation n'est pas activée**
Activer la virtualisation (Intel VT-x / AMD-V / SVM) dans le BIOS.

---

## 10. Aide-mémoire

```bash
# Ouvrir Ubuntu (WSL) depuis PowerShell, ou chercher « Ubuntu » dans le menu Démarrer
wsl

# Entrer dans l'environnement du prof
cd ~/projet && nix develop

# CBMC
cbmc fichier.c --bounds-check --pointer-check --signed-overflow-check

# Frama-C
frama-c -eva fichier.c
frama-c -wp -wp-rte fichier.c
frama-c-gui -wp fichier.c

# Sortir de l'environnement
exit

# Mettre à jour les outils (met à jour flake.lock, à ne faire que si besoin)
nix flake update
```

> **Attention** : ne lance `nix flake update` que si ton prof te le demande. Il change les versions des outils par rapport à celles prévues pour le cours.
