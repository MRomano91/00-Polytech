# Fiche algorithmique des graphes — APP3 (Polytech Paris-Saclay, J. Gay)

> Synthèse du cours **« Algorithmique des graphes »** (APP3, 2026-2027, Joël Gay) : 228 slides lues une par une.
> Contenu : (1) boîte à outils Python, (2) toutes les notions mathématiques du cours, (3) fiche technique des méthodes SageMath, (4) une fiche de révision + une fonction Python pour chaque algorithme.

## Comment lire ce document

| Signe | Signification |
|---|---|
| **slide N** | numéro de la slide du cours (1 à 228, numérotation du pied de page, pas celle des pages du PDF) |
| *(complément)* | résultat classique **absent des slides**, ajouté car utile pour comprendre ou coder |
| ⚠️ | détail d'API ou de signature Sage dont je ne suis pas certain à 100 % : le confirmer dans Sage avec `méthode?` (ex. `G.min_spanning_tree?`), c'est exactement le réflexe demandé par le cours (slide 63 : « rien à connaître par cœur, mais savoir chercher ») |
| 🧪 | exemple exécuté, la sortie affichée est la sortie réelle |

## Sommaire

1. [Fiche technique Python](#partie-1--fiche-technique-python)
2. [Théorie des graphes : Partie mathématique](#partie-2--théorie-des-graphes--partie-mathématique)
3. [Python : Méthodes SageMath](#partie-3--python--méthodes-sagemath)
4. [Fiches de révisions : Les algo utiles](#partie-4--fiches-de-révisions--les-algo-utiles)

## Ce qui a été vérifié (et ce qui ne l'a pas été)

- **Les 52 fonctions Python** de ce document (algorithmes + utilitaires) sont écrites avec l'API Sage (`Graph`, `DiGraph`, `DisjointSet`, `neighbors_out`, `edge_label`…). Elles ont passé **3 848 vérifications automatiques** : comparaison avec NetworkX sur des graphes aléatoires (distances, flots, couplages, ACM, cliques, etc.), cas limites (cycle absorbant, graphe non connexe, graphe non biparti…) et reproduction des exemples des slides (arbre des plus courts chemins de la slide 122, flot de 19 de la slide 176, ACM de poids 40 de la slide 152…).
- **Limite honnête** : SageMath lui-même n'était pas installable dans mon environnement. J'ai donc testé le code contre une **émulation minimale de l'API Sage** (mêmes noms de méthodes, mêmes valeurs de retour) et contre NetworkX. La logique est validée ; en revanche, **lancez les exemples une fois dans votre JupyterLab (MyDocker)** pour confirmer que tout se comporte pareil. Les noms de méthodes Sage ont été vérifiés dans la documentation officielle quand c'était possible ; ceux marqués ⚠️ sont à confirmer.
- **Algorithmes seulement expliqués (pas codés)** : le *postier chinois*, le *branch & bound*, le *recuit simulé* et les *algorithmes génétiques* sont cités par le cours sans être détaillés (slides 17, 207, 228) ; l'algorithme d'*Edmonds (fleurs et pétales)* est appelé via la méthode Sage `G.matching()` plutôt que recodé.
- **Coquilles repérées dans les slides** (listées en fin de partie 4, §4.9) : à connaître pour ne pas se tromper en révisant.

---

# Partie 1 — Fiche technique Python

Le cours (slides 53-57) ne demande que quelques outils Python, mais ils reviennent dans **tous** les algorithmes : dictionnaires pour les marquages et les labels, ensembles pour les « déjà vus », piles, files et tas pour piloter les parcours.

## 1.1 Les types à maîtriser (slides 54-57)

| Type | À quoi il sert dans les algos de graphes | Coût |
|---|---|---|
| `dict` | liste d'adjacence, marquage, labels `L[v]` (distance), `Pred[v]` (prédécesseur), couleurs `c[v]`, flot `f[(u, v)]` | accès / ajout / test `in` : **O(1)** |
| `set` | ensemble des sommets déjà visités, `V1`, `V2` du calcul de CFC, composante en cours | appartenance **O(1)** (table de hachage) |
| `list` | file/pile simples, chemins, résultats | `append`/`pop()` en fin **O(1)** ; `x in liste` **O(n)** ; `pop(0)` **O(n)** |
| `tuple` | clé de dictionnaire (immuable) : une arête `(u, v)`, un état `(a, b)` | hachable, contrairement à `list` |

Rappels de la slide 54 : une **clé de dictionnaire doit être immuable** (tuple plutôt que liste) ; pour les matrices, une liste de listes suffit « a priori ».

### Opérations sur les ensembles (slides 55-56)

```python
s1, s2 = {1, 2, 3}, {3, 4, 5}
s1 | s2            # union                  {1, 2, 3, 4, 5}   (aussi s1.union(s2))
s1 & s2            # intersection           {3}               (V1 & V2 pour une CFC !)
s1 - s2            # différence             {1, 2}
s1 ^ s2            # différence symétrique  {1, 2, 4, 5}
s1 <= s2           # sous-ensemble ; s1.issubset(s2) ; s1.isdisjoint(s2)
s = set(); s.add(4); s.discard(9)   # discard : pas d'erreur si absent ; remove : KeyError
```

### Opérations sur les dictionnaires (slide 57)

```python
d = {}                          # dictionnaire vide
d = dict.fromkeys(sommets, inf) # tous les labels à l'infini : L = dict.fromkeys(V, inf)
d["a"] = 3                      # ajout / modification
d.get("z", 0)                   # valeur par défaut si la clé est absente (pas d'erreur)
"a" in d                        # test de présence, O(1)
d.items(); d.keys(); d.values() # parcours
d.pop("a")                      # supprime et renvoie la valeur
d1 | d2                         # fusion (Python ≥ 3.9)
```

## 1.2 Pile, file, tas, union-find : les 4 structures des algorithmes

| Structure | Règle | En Python | Utilisée par |
|---|---|---|---|
| **Pile** (slide 79) | dernier arrivé, premier parti | `list` : `p.append(x)` / `p.pop()` | DFS itératif (slide 85), reconstruction de chemin (slide 115), pile de Hierholzer |
| **File** (slide 80) | premier arrivé, premier parti | `collections.deque` : `f.append(x)` / `f.popleft()` | BFS (slide 88), PCM-BFS, Edmonds-Karp, Hopcroft-Karp |
| **Tas binaire** (slide 126) | extraction du minimum en O(log n) | module `heapq` : `heappush(h, (prio, x))` / `heappop(h)` | Dijkstra, Prim, A* |
| **Union-Find** (slide 161) | « x et y sont-ils dans la même composante ? » en quasi O(1) | `DisjointSet` de Sage (`.find(x)`, `.union(x, y)`) | Kruskal |

À retenir :

- **Ne jamais utiliser `list.pop(0)` comme file** : c'est O(n). Utiliser `deque.popleft()`.
- `heapq` est un **tas-min**, **sans `decrease-key`**. Astuce standard : on réinsère `(nouvelle_distance, sommet)` et, à l'extraction, on **ignore** les entrées périmées (ici : `if y in traites: continue`). C'est ce que fait ma fonction `dijkstra`.
- Si deux éléments du tas ont la même priorité, Python compare le 2ᵉ champ du tuple : si ce sont des sommets non comparables (`str` contre `int`), ça plante. On intercale donc un **compteur** `itertools.count()` : `(prio, next(cpt), sommet)`.
- Récursivité : `sys.setrecursionlimit(10000)` si on utilise le DFS récursif sur un grand graphe (Python limite à ~1000 appels).

## 1.3 Les motifs de code qui reviennent

| Motif | Squelette | Algorithmes |
|---|---|---|
| **Marquage** | `marques = {s}` ; on ajoute chaque sommet vu ; on ne revisite pas | BFS, DFS, CC, CFC, chaîne augmentante |
| **Labels L / Pred** | `L = {v: inf}`, `Pred = {v: None}`, `L[s] = 0` ; remonter `Pred` donne le chemin | PCM-BFS, Dijkstra, Bellman-Ford |
| **Relaxation** | `if L[z] > L[y] + p(y,z): L[z], Pred[z] = L[y] + p(y,z), y` | Dijkstra, Bellman-Ford, Prim (variante) |
| **Glouton trié** | trier puis parcourir en gardant ce qui reste valide | Kruskal, Welsh-Powell, Gale-Shapley |
| **Boucle jusqu'à stabilité** | `while il existe une chaîne augmentante:` | Ford-Fulkerson |
| **Backtracking** | essayer une valeur, recurser, défaire si impasse | coloriage exact |
| **Génération de l'espace d'états** | file des « derniers sommets créés », on applique les coups | Nim, cruches (slides 66-69) |

## 1.4 Représenter un graphe en Python pur (slides 48-51, 61)

```python
# Liste d'adjacence : dict sommet -> liste (ou ensemble) de voisins
adj = {"a": ["d"], "b": ["c", "d"], "c": ["b", "e"], "d": ["a", "b", "e", "g", "h"],
       "e": ["c", "d", "h"], "f": ["g"], "g": ["d", "f", "h"], "h": ["d", "e", "g"]}
# Graphe orienté : un dict des successeurs, éventuellement un dict des prédécesseurs
succ = {"a": ["d"], "d": ["e"], "e": []}
# Graphe valué : dict de dict   adj[u][v] = poids
adjw = {"A": {"B": 7, "C": 9}, "B": {"A": 7}, "C": {"A": 9}}
# Matrice d'adjacence : liste de listes (numéroter les sommets 0..n-1)
A = [[0, 1], [1, 0]]
```

| Représentation | Quand | Mémoire | Test « u–v adjacents ? » |
|---|---|---|---|
| liste d'adjacence | graphe **creux** (peu d'arêtes) | O(\|V\|+\|E\|) | O(\|V\|) (slide 51), O(1) si on stocke des `set` |
| matrice d'adjacence | graphe **dense** | O(\|V\|²) | O(1) |

Dans Sage on ne choisit rien de tout ça à la main : `Graph({...})` accepte directement le dict d'adjacence ou la matrice (voir partie 3 §3.2).

## 1.5 Complexité des opérations Python utiles

| Opération | Coût |
|---|---|
| `d[k]`, `k in d`, `s.add`, `x in s` | O(1) |
| `l.append(x)`, `l.pop()`, `deque.append/popleft` | O(1) |
| `x in l`, `l.index(x)`, `l.pop(0)`, `l.insert(0, x)` | O(n) |
| `sorted(l)`, `l.sort()` | O(n log n) |
| `heappush`, `heappop` | O(log n) |
| `min(S, key=L.get)` sur n éléments | O(n) (c'est la sélection de Dijkstra « naïf ») |
| `s1 \| s2`, `s1 & s2` | O(\|s1\| + \|s2\|) |

## 1.6 L'en-tête commun à toutes mes fonctions

Toutes les fonctions de la partie 4 supposent ce bloc au début du notebook / du fichier. Dans un notebook Sage (JupyterLab de MyDocker, slide 59), les noms `Graph`, `DiGraph`, `DisjointSet` sont déjà chargés : la ligne `from sage.all import …` ne sert que pour un script lancé hors notebook.

**Conventions :**

- un **poids** ou une **capacité** est l'**étiquette (label)** de l'arête : `G.add_edge(u, v, 5)` ;
- une arête sans étiquette compte pour **1** (graphe non valué) ;
- les algorithmes de plus courts chemins renvoient `(L, Pred)` : `L[v]` = distance depuis la source (`inf` si inaccessible), `Pred[v]` = prédécesseur sur un plus court chemin ;
- `_succ` / `_pred` utilisent `neighbors_out` / `neighbors_in` pour un `DiGraph` et `neighbors` pour un `Graph`, afin que le même code serve aux deux cas.

```python
# -*- coding: utf-8 -*-
"""Algorithmique des graphes (APP3, J. Gay) -- un algorithme du cours = une fonction.

Les graphes sont des objets SageMath Graph / DiGraph.
 - poids d'une arête/arc  = son étiquette :  G.add_edge(u, v, poids)
 - capacité d'un arc      = son étiquette :  G.add_edge(u, v, capacité)
"""
from collections import deque, defaultdict
from heapq import heappush, heappop
from itertools import count, combinations
from math import inf

# Dans un notebook Sage (JupyterLab de MyDocker) ces noms sont déjà chargés ;
# la ligne suivante sert pour un script lancé avec `sage -python`.
from sage.all import Graph, DiGraph, DisjointSet


def _succ(G, v):
    """Voisins sortants de v (= voisins de v si G est non orienté)."""
    return G.neighbors_out(v) if G.is_directed() else G.neighbors(v)


def _pred(G, v):
    """Voisins entrants de v (= voisins de v si G est non orienté)."""
    return G.neighbors_in(v) if G.is_directed() else G.neighbors(v)


def poids(G, u, v):
    """Poids de (u, v) = étiquette de l'arête (1 si elle n'a pas d'étiquette)."""
    w = G.edge_label(u, v)
    return 1 if w is None else w


def reconstruire_chemin(pred, s, t):
    """Remonte les prédécesseurs de t jusqu'à s (la « pile » du cours, slide 115).
    Renvoie la liste [s, ..., t], ou None si t n'est pas atteignable."""
    if t != s and pred.get(t) is None:
        return None
    chemin = [t]
    while chemin[-1] != s:
        chemin.append(pred[chemin[-1]])
    return chemin[::-1]
```

## 1.7 Pièges Python / Sage les plus fréquents

1. **`G.edges()` renvoie des triplets `(u, v, étiquette)`**, pas des paires. Pour avoir des paires : `G.edges(labels=False)`.
2. **Un `set` n'a pas d'ordre** : un parcours qui itère sur un `set` peut visiter dans un ordre différent d'une exécution à l'autre. Tous les ordres sont corrects pour le cours (« choix alphabétique arbitraire », slide 84), mais pour comparer deux résultats, comparez des *ensembles* ou des valeurs (distances), pas des listes.
3. **Dijkstra et poids négatifs** : résultat faux **sans erreur** si on ne vérifie pas. Mes fonctions `dijkstra*` lèvent `ValueError` (slide 137 : « poids négatifs ⇒ Dijkstra incorrect »).
4. **`inf` + nombre = `inf`** en Python (`from math import inf`) : pratique pour les relaxations (`inf + 3` reste `inf`, donc `inf < inf` est faux et rien n'est relaxé à tort). Mais `inf - inf` donne `nan` : c'est pourquoi `johnson` ne corrige les distances que si `L[v] < inf`.
5. **Graphe non orienté** : chaque arête `(u, v)` apparaît **une seule fois** dans `G.edges()` mais **deux fois** si on parcourt tous les voisins de tous les sommets (2\|E\| au total, slide 29).
6. **Sommets hétérogènes** (`"a"` et `3` dans le même graphe) : `sorted()` échoue. Les fonctions de ce document évitent de trier les sommets.

---

# Partie 2 — Théorie des graphes : Partie mathématique

Toutes les notions des slides, regroupées par thème. Chaque définition porte son numéro de slide. Les ajouts hors cours sont marqués *(complément)*.

## 2.1 Graphe, sommets, arêtes, arcs (slides 5, 25-28)

| Notion | Définition |
|---|---|
| **Graphe** G = (V, E) | V : ensemble **fini** de **sommets** (ou nœuds) ; E ⊆ V × V : ensemble d'**arêtes**. Une arête e = (x, y) a pour **extrémités** x et y. |
| **Graphe orienté** | un élément e = (x, y) de E est un **arc** ; x est la **source** (le début), y la **destination**. En Sage : `DiGraph`. |
| **Graphe non orienté** | les arêtes n'ont pas de sens. En Sage : `Graph`. |
| **Graphe simple** | ni arête multiple, ni boucle. **C'est le cadre de tout le cours** (slide 25). |
| **Ordre / taille** | ordre = \|V\| = n ; taille = \|E\| = m *(complément de vocabulaire ; \|V\| et \|E\| sont les notations du cours)* |

Le dessin d'un graphe est libre (on peut « tordre » les arêtes, slide 28) : seule compte la relation entre sommets.

**Exemple fil rouge (slides 26-27, 35, 36, 41)** : V = {a, b, c, d, e, f, g, h}, E = {(a,d), (b,c), (b,d), (d,e), (e,c), (e,h), (h,d), (f,g), (d,g), (g,h)}.

## 2.2 Voisins et degrés (slides 29-30)

**Non orienté.**

- **Voisins / adjacents** : si (x, y) ∈ E, x et y sont voisins.
- **Degré** d(v) = nombre de voisins de v.
- **Proposition** : Σ_{v∈V} d(v) = 2·\|E\| (chaque arête compte pour 2 extrémités).
- **Corollaire** : le nombre de sommets de **degré impair** est **pair**.
- Notations utiles ailleurs : δ(G) = degré minimum, Δ(G) = degré maximum (slides 101, 203).

**Orienté.**

- Si (x, y) ∈ E : x est **prédécesseur** de y (ou « dominant »), y est **successeur** de x (ou « dominé »).
- **Degré sortant** d⁺(v) = nombre de successeurs ; **degré entrant** d⁻(v) = nombre de prédécesseurs.
- *(complément)* Σ d⁺(v) = Σ d⁻(v) = \|E\|.

## 2.3 Graphes particuliers

| Graphe | Définition | Propriétés à retenir |
|---|---|---|
| **Complet Kₙ** (slide 31) | tous les sommets sont adjacents deux à deux | n(n−1)/2 arêtes *(complément)* ; degré n−1 ; ω = χ = n |
| **Bipartite** (slide 32) | V = V₁ ∪ V₂, V₁ ∩ V₂ = ∅, **aucune arête** à l'intérieur de V₁ ni de V₂ | χ ≤ 2 ; pas de cycle impair *(complément)* ; test par 2-coloriage (BFS) |
| **Planaire** (slide 33) | dessinable **sans croisement d'arêtes** | K₄ planaire, K₆ non planaire ; **théorème des 4 couleurs** : planaire ⇒ χ ≤ 4 |
| **Arbre** (slide 140) | connexe et sans cycle | voir §2.9 |
| **Forêt** (slide 140) | sans cycle (chaque composante connexe est un arbre) | |
| **Graphe sans circuit (DAG)** (slide 103) | orienté, sans circuit | admet un tri topologique |
| **Graphe valué** (slide 117) | chaque arête e a un **poids** p(e) ∈ ℤ (aussi noté p(x, y)) | « valué positif » : tous les poids ≥ 0 |
| **Réseau de transport** (slide 168) | graphe orienté **simple** (sans boucle) **valué** par des **capacités** c(u) entières > 0, avec **une seule source s** (aucun prédécesseur) et **un seul puits p** (aucun successeur) | voir §2.10 |
| **Graphe réduit** (slide 95) | quotient de G par la forte connexité | toujours sans circuit |

## 2.4 Sous-structures (slides 34-35, 201, 147)

- **Sous-graphe** : H = (W, E(W)) avec W ⊆ V et E(W) = {(x, y) ∈ E \| x, y ∈ W} (on garde **toutes** les arêtes entre les sommets conservés). *(Sage : `G.subgraph(vertices=W)`)*
- **Graphe partiel** : H = (V, F) avec F ⊆ E (on garde **tous les sommets**, on retire des arêtes). *(Sage : `G.subgraph(edges=F)`, avec `vertices` complets)*
- **Clique** (slide 201) : sous-ensemble C ⊆ V de sommets tous reliés entre eux (sous-graphe complet). **ω(G)** = taille de la plus grande clique.
- **Arbre couvrant** (slide 147) : graphe partiel de G qui est un arbre.

## 2.5 Chaînes, chemins, cycles, circuits (slides 36-41)

| Notion | Définition |
|---|---|
| **Chaîne** | liste p = (x₁, …, x_k) de sommets telle que deux sommets consécutifs sont voisins ; **longueur = nombre d'arêtes = k − 1**. En orienté : **chemin**. |
| **Chaîne simple** | chaque **arête** n'est empruntée qu'**une seule fois** (slide 37 : les sommets peuvent se répéter) |
| **Chemin élémentaire** | tous les sommets sont distincts (slide 111) |
| **Cycle** | chaîne **simple** avec x₁ = x_k. En orienté : **circuit**. |
| **Distance** (slide 41) | longueur de la plus courte chaîne/chemin entre deux sommets |
| **Diamètre** (slide 41) | plus grande distance entre deux sommets. Exemple fil rouge : d(f, e) = 3, diamètre = 4. |

**Résultats d'existence / de non-existence de cycle**

- **Slide 38** : si tout sommet est de degré ≥ 2, alors G possède **au moins un cycle**. *Preuve par marquage* : on part d'un sommet, on avance toujours vers un voisin non marqué tant qu'il en existe ; le dernier sommet x_k a un voisin autre que x_{k−1} (car d ≥ 2) qui est forcément déjà marqué, donc dans la chaîne : cycle. *(Ma fonction `trouver_cycle` code cette preuve.)*
- **Slide 40** : un graphe **acyclique** à n sommets a **au plus n − 1 arêtes** (récurrence).
- **Slide 77** : un graphe **connexe** d'ordre n a **au moins n − 1 arêtes**.

## 2.6 Représentations d'un graphe (slides 43-51)

**Matrice d'adjacence** A = (a_ij), n × n : a_ij = 1 si (v_i, v_j) ∈ E, 0 sinon.
Non orienté : diagonale de 0, **symétrique**. Orienté : diagonale de 0, pas forcément symétrique.
**Puissances** (slides 44-45, « Aᵏ ? ») : *(complément)* (Aᵏ)_ij = **nombre de chaînes de longueur k** de v_i à v_j. Par exemple (A²)_ii = d(v_i). Les slides montrent A² et A³ de l'exemple à 5 sommets.

**Matrice d'incidence** (orienté, slide 46) : n × m, a_ij = **−1 si e_j sort de x_i**, **+1 si e_j entre dans x_i**, 0 sinon. Chaque colonne contient exactement **deux** valeurs non nulles, soit 2m cases non nulles sur n·m (slide 47). *Attention (slide 46)* : cette convention de signe n'est pas la même que celle de « degré entrant / sortant ».

**Listes d'adjacence** (slides 48-50) : à chaque sommet, la liste de ses voisins (non orienté) ; en orienté, la liste des **successeurs** (`.succ`) et/ou des **prédécesseurs** (`.pred`) selon le besoin.

**Complexité (slide 51)**

| Opération | Liste d'adj. | Matrice d'adj. | Matrice d'incid. |
|---|---|---|---|
| Créer le graphe | O(\|V\|+\|E\|) | O(\|V\|²) | O(\|V\|·\|E\|) |
| Ajouter un sommet | O(1) | O(\|V\|²) | O(\|V\|·\|E\|) |
| Ajouter une arête | O(1) | O(1) | O(\|V\|·\|E\|) |
| Supprimer un sommet | O(\|E\|) | O(\|V\|²) | O(\|V\|·\|E\|) |
| Supprimer une arête | O(\|V\|) | O(1) | O(\|V\|·\|E\|) |
| 2 sommets adjacents ? | O(\|V\|) | O(1) | O(\|E\|) |

→ **liste d'adjacence** pour un graphe avec **peu d'arêtes**, **matrice d'adjacence** pour un graphe avec **beaucoup d'arêtes**.

## 2.7 Connexité

### Cas non orienté (slides 74-77)

- **Connexe** : il existe une chaîne entre chaque paire de sommets.
- **Composante connexe** : sous-graphe connexe **maximal pour l'inclusion** (on ne peut plus ajouter de sommet en restant connexe).
- Graphe connexe ⇔ une seule composante connexe. Un sommet de degré 0 est une composante à lui seul.
- *(Maths)* « il existe une chaîne entre x et y » est une **relation d'équivalence** (réflexive, symétrique, transitive) ; les composantes connexes sont ses **classes d'équivalence**.
- Un graphe connexe d'ordre n a au moins n − 1 arêtes.

### Cas orienté (slides 92-97)

| Notion | Condition (pour tous x, y ∈ V) |
|---|---|
| **faiblement connexe** | connexe si on **oublie l'orientation** |
| **unilatéralement connexe** | chemin de x à y **OU** de y à x |
| **fortement connexe** | chemin de x à y **ET** de y à x |

**fortement connexe ⇒ unilatéralement connexe ⇒ faiblement connexe** (les réciproques sont fausses, exemples slide 93). Le cours s'intéresse surtout à la **forte connexité**.

- **Composante fortement connexe (CFC)** : sous-graphe fortement connexe maximal pour l'inclusion.
- **Graphe réduit** : sommets = CFC de G ; un arc relie x′ à y′ s'il existe un arc de G d'un sommet de la CFC x′ vers un sommet de la CFC y′. Exemple slide 95 : A′ = {A, B, C}, B′ = {D, E}, un seul arc A′ → B′. Le graphe réduit est **sans circuit** *(complément : sinon deux CFC fusionneraient)*.

### k-connexité (slides 99-101)

- **Sommet-séparateur** : ensemble V′ de sommets tel que G \ V′ n'est plus connexe. **k(G)** = plus petit k tel que G a un sommet-séparateur à k sommets : G est **k-sommet-connexe**. Convention : k(Kₙ) = n − 1 (slide 99 : « k(G₃) = 4 (convention) »).
- **Arête-séparateur** : ensemble E′ d'arêtes tel que G \ E′ n'est plus connexe. **k′(G)** = plus petit k tel que G a un arête-séparateur à k arêtes : G est **k-arête-connexe**.
- **Théorème** (slide 101) : **k(G) ≤ k′(G) ≤ δ(G)**.
- **Théorème de Menger** (slide 101) : le nombre minimum d'arêtes à supprimer pour déconnecter deux sommets distincts s et t = le nombre maximum de **chemins arête-disjoints** de s à t. Donc G est k-arête-connexe pour k = le plus petit nombre de tels chemins entre deux sommets quelconques. *(Ma fonction `connexite_aretes` en tire un calcul par flots à capacités 1.)*

## 2.8 Ordre topologique (slides 103-104)

Soit G un graphe orienté **sans circuit**. Un **tri topologique** est un ordre total sur les sommets compatible avec les arcs. *Attention à la convention du cours (slide 103)* : l'ordre est noté « s > t s'il existe un arc de s à t » (exemple : 7 > 1 > 2 > 9 > 8 > 4 > 3 > 5 > 6), et l'**ordre croissant est l'ordre de dépilement du DFS (numérotation postfixe)**. Lu dans le sens « sources d'abord », c'est l'**inverse** de l'ordre postfixe : c'est ce que renvoie ma fonction `tri_topologique` (pour chaque arc u → v, u vient **avant** v).
Application : **ordonnancement de tâches**. Un graphe orienté admet un tri topologique **ssi** il est sans circuit *(complément)*.

## 2.9 Graphes valués et plus courts chemins (slides 111-134)

- **Poids d'un chemin** p(c) = somme des poids de ses arêtes (slide 117 : (a, d, e, c) pèse 3 + 4 + 40 = 47).
- **Non valué** : on minimise le **nombre d'arêtes** (BFS). **Valué** : on minimise la somme des poids.
- Un plus court chemin n'est **pas nécessairement unique** ; il est **élémentaire** (sommets distincts, slide 111) — *sous réserve qu'il n'y ait pas de cycle absorbant*.
- **Principe de sous-optimalité** (slide 112) : si p = (s₁, …, s_n) est un plus court chemin de s₁ à s_n, alors pour tout i, (s₁, …, s_i) est un plus court chemin de s₁ à s_i et (s_i, …, s_n) est un plus court chemin de s_i à s_n. C'est le **fondement de tous les algorithmes** de plus courts chemins.
- **Équation de Bellman** (slide 118) : D(s) = 0 et, pour t ≠ s, **D(t) = min_{x voisin de t} (D(x) + p(x, t))**.
- **Poids négatifs** (slide 128) : un sommet « de label minimal » peut encore changer ⇒ Dijkstra est faux.
- **Cycle / circuit absorbant** (slide 129) : cycle de **poids total négatif**. On peut le parcourir indéfiniment pour faire baisser la distance : **il n'existe alors pas de plus court chemin**. Exemple : A→B (2), B→C (4), C→D (1), D→A (−50) : poids −43. En finance : arbitrage de devises (slide 109).
- Variantes du problème (slides 15, 137) : **source → destination**, **un sommet vers tous**, **toutes les paires**.

## 2.10 Arbres et arbres couvrants (slides 140-149, 159-160)

- **Arbre** = graphe connexe sans cycle (non orienté). **Forêt** = graphe sans cycle.
- **Caractérisations (slide 141)** — pour un graphe T d'ordre n, ces propriétés sont **équivalentes** :
  1. T est un arbre ;
  2. deux sommets quelconques de T sont reliés par **une chaîne unique** ;
  3. T est **connexe** à **n − 1 arêtes** ;
  4. T est connexe et la suppression de **toute** arête le **déconnecte** ;
  5. T est **acyclique** à **n − 1 arêtes** ;
  6. T est acyclique et l'**ajout de toute arête** le rend cyclique en créant **un unique cycle**.
- **Racine** (slide 142) : choisir un sommet r revient à **orienter** l'arbre : père, fils, frère…
- **Arbre couvrant** de G : graphe partiel de G qui est un arbre. **Théorème** (slide 148) : **tout graphe connexe admet un arbre couvrant**. (Hors programme : leur nombre se calcule par Cayley, ou par un mineur de la matrice laplacienne.)
- **Poids d'un graphe** = somme des poids de ses arêtes. **Arbre couvrant minimal (ACM)** = graphe partiel connexe de poids minimal ; c'est forcément un arbre (slide 149).
- **Unicité** (slide 159) : en général l'ACM n'est **pas unique** (l'exemple a 3 ACM) ; **si tous les poids sont distincts, l'ACM est unique** (la réciproque est fausse).
- **Théorème du cycle** (slide 160) : si e est une arête de **poids maximum dans un cycle** C, alors e n'appartient à **aucun ACM**. *Preuve* : si e ∈ T (ACM), retirer e coupe T en deux composantes ; une autre arête e′ du cycle les reconnecte avec p(e′) ≤ p(e) ; on obtient un arbre couvrant de poids ≤ celui de T sans e : contradiction avec la minimalité. C'est ce qui justifie que **Kruskal et Prim (gloutons) sont exacts**.

## 2.11 Flots et coupes (slides 168-184)

- **Réseau de transport** : graphe orienté simple valué par des **capacités** c(u) entières positives, **une source s**, **un puits p**.
- **Flot** f : à chaque arc u associe un **entier f(u) ≥ 0**. **Conservation** : en tout nœud autre que s et p, la somme des flots entrants = la somme des flots sortants. **Valeur du flot** = quantité sortant de s = quantité entrant dans p. Exemple slide 171 : flot de valeur 11.
- **Flot compatible** (slide 170) : 0 ≤ f(u) ≤ c(u) pour tout arc.
- **Chaîne augmentante** (slide 175) : **chaîne non orientée** C de s à p telle que
  - pour tout arc **direct** u ∈ C (parcouru dans son sens) : f(u) < c(u) ;
  - pour tout arc **indirect** u ∈ C (parcouru à contre-sens) : f(u) > 0.

  On peut alors augmenter le flot de **m = min({c(u) − f(u) : u direct} ∪ {f(u) : u indirect})**, en ajoutant m sur les arcs directs et en retirant m sur les arcs indirects.
- **Graphe d'écart** (slide 179) : pour chaque arc e = (u, v), l'arc (u, v) de capacité **c(e) − f(e)** si c(e) ≠ f(e), et l'arc (v, u) de capacité **f(e)** si f(e) ≠ 0. Une chaîne augmentante de G = un **chemin de s à p** dans le graphe d'écart.
- **Coupe** (slide 183) : partition V = Y ∪ Z avec s ∈ Y et p ∈ Z ; **capacité de la coupe** = somme des capacités des arcs allant de Y vers Z.
- **Théorème de Ford-Fulkerson (flot max = coupe min)** : la valeur du flot maximal égale la capacité de la coupe minimale. *Intuition (slide 184)* : tout flot doit traverser la coupe, donc flot ≤ capacité de toute coupe. À l'arrêt de l'algorithme (plus de chaîne augmentante), Y = sommets atteignables depuis s dans le graphe d'écart : tous les arcs de Y vers Z sont **saturés**, tous ceux de Z vers Y ont un flot **nul**, donc valeur du flot = capacité de (Y, Z) : les deux sont optimaux.
- Exemple de la slide 176 : flot maximal = **19**.

## 2.12 Couplages, couvertures, mariages stables (slides 19-20, 186-190)

- **Couplage** M ⊆ E : chaque sommet est incident à **au plus une** arête de M. Un couplage est **maximum** s'il a le plus grand nombre d'arêtes possible. (La slide 19 écrit « maximal », mais l'algorithme d'Edmonds calcule bien un couplage de **cardinal maximum**. Un couplage *maximal pour l'inclusion* est un autre concept, plus faible, qu'un simple glouton obtient.)
- **Couplage parfait** : tout sommet est couvert (exemple slide 190 : u₁↔w₁, u₂↔w₃, u₃↔w₂).
- **Théorème (slide 189)** : dans un graphe bipartite G, la valeur du flot maximal du réseau construit (source → U capacité 1, arêtes U → W capacité 1, W → puits capacité 1) **égale la taille du couplage maximum**. Raison : chaque unité de flot traverse un sommet de U et un de W, une seule fois (capacités 1), ce qui est exactement un couplage.
- **Mariages stables** (slide 19) : avec des **préférences**, un couplage est stable s'il n'existe pas deux personnes qui se préfèrent mutuellement à leur partenaire actuel *(complément de définition)*. Algorithme de **Gale et Shapley**.
- **Couverture par arêtes** (slide 20) : ensemble d'arêtes tel que **chaque sommet** est incident à au moins une arête choisie. Problème **polynomial**.
- **Couverture par sommets** (slide 20) : ensemble de sommets tel que **chaque arête** a une extrémité choisie. Problème **NP-complet**.
- *(complément)* **Théorème de Gallai** : dans un graphe sans sommet isolé, taille de la couverture par arêtes minimale = \|V\| − taille du couplage maximum. *Hall* (existence d'un couplage saturant U) et *König* (couplage max = couverture par sommets min dans un biparti) sont les résultats classiques voisins.

## 2.13 Coloriage (slides 199-204, 227)

- **Coloriage propre** : fonction c : V → ℕ telle que pour toute arête (u, v), **c(u) ≠ c(v)**. G est **k-coloriable** s'il admet un coloriage propre avec au plus k couleurs.
- **Nombre chromatique χ(G)** : plus petit k tel que G soit k-coloriable.
- **Bornes** : **ω(G) ≤ χ(G) ≤ Δ(G) + 1** (slide 203).
- **Valeurs remarquables (slide 204)** :

  | Graphe | χ |
  |---|---|
  | chemin Pₙ | 2 |
  | cycle pair C₂ₖ | 2 |
  | cycle impair C₂ₖ₊₁ | 3 |
  | graphe complet Kₙ | n |
  | graphe bipartite | ≤ 2 |
  | arbre | 2 |

- **Théorème des quatre couleurs** (Appel & Haken, 1976) : tout graphe **planaire** vérifie χ(G) ≤ 4 (1ʳᵉ preuve assistée par ordinateur : 1936 cas).
- **Théorème de Brooks** (1941, slide 227) : si G est **connexe** et n'est **ni un cycle impair ni un graphe complet**, alors **χ(G) ≤ Δ(G)**.
- **Graphe parfait** : χ(H) = ω(H) pour **tout sous-graphe induit** H. DSatur est optimal sur ces graphes.
- **Mycielski** (slide 227) : χ ≫ ω est possible ; le graphe de Mycielski montre que l'écart peut être **arbitrairement grand** : la clique ne suffit pas à prédire χ.
- **Saturation** (slide 217) : sat_t(v) = nombre de **couleurs distinctes** présentes dans le voisinage déjà colorié de v à l'instant t.
- **Modélisations** (slide 199) : carte (régions / frontières), planning d'examens (matières / étudiants communs), fréquences radio (antennes / zones qui se chevauchent), allocation de registres (variables / vivantes simultanément). En général : objets = sommets, incompatibilités = arêtes, classes compatibles = couleurs.

## 2.14 Eulérien, hamiltonien, voyageur de commerce (slides 16-17, 145)

- **Cycle eulérien** : passe par **toutes les arêtes, exactement une fois**, et revient au départ (« dessiner sans lever le crayon »). **Théorème d'Euler (slide 16)** : un graphe admet un cycle eulérien **ssi tous ses sommets sont de degré pair**. *Précision (complément) : il faut aussi que les arêtes soient dans une même composante connexe ; la slide l'omet.* Problème **polynomial** (algorithmes de Fleury, de Hierholzer, linéaire).
- **Cycle hamiltonien** : passe par **tous les sommets, exactement une fois**. Problème **NP-complet**.
- **Voyageur de commerce** : passer par tous les sommets exactement une fois en minimisant la distance. **NP-complet / NP-difficile**. Approximation de facteur 2 si les distances respectent l'**inégalité triangulaire** (slide 145).
- **Postier chinois** : passer par toutes les arêtes **au moins** une fois en minimisant la distance. **Polynomial** en général ; si le graphe est eulérien, un cycle eulérien est une solution (slide 17).

## 2.15 Modéliser un problème par un graphe d'états (slides 65-71)

Quand un problème est une succession de **coups** entre **configurations**, on prend : **sommet = configuration**, **arc = coup possible**. On engendre le graphe de proche en proche à partir d'une **graine** (configuration initiale), en s'arrêtant quand on ne crée plus de nouveaux sommets (slide 66).

- **Jeu de Nim / Fan Tan** (slides 65-70) : 2 tas de 3 allumettes, retirer 1 ou 2 allumettes, **celui qui prend la dernière perd**. Les tas sont indiscernables : on normalise (a, b) avec **a ≥ b**. Configurations : (3,3), (3,2), (3,1), (3,0), (2,2), (2,1), (2,0), (1,1), (1,0), (0,0). **Stratégie** : il faut **finir à (1, 0)** ; le premier joueur joue (3, 1) et gagne à coup sûr.
- **Deux cruches** de r et s litres (slide 71) : actions = vider une cruche, transvaser, remplir complètement. **Nombre de configurations possibles = (r + 1)(s + 1)**. *(complément, vérifié par calcul pour r, s ≤ 8)* Les quantités précises atteignables sont les **multiples de pgcd(r, s) compris entre 0 et max(r, s)** (ex. r = 3, s = 5 : toutes de 0 à 5 ; r = 4, s = 6 : 0, 2, 4, 6).

## 2.16 Complexité et classes de problèmes (slides 13, 16-23, 206-207)

| Problème | Classe | Slide |
|---|---|---|
| Parcours, composantes connexes, CFC, tri topologique | linéaire O(\|V\|+\|E\|) | 83, 87 |
| Plus courts chemins | polynomial (BFS, Dijkstra, Bellman-Ford…) | 136 |
| Cycle eulérien | polynomial | 16 |
| **Cycle hamiltonien** | **NP-complet** | 16 |
| **Voyageur de commerce** | **NP-complet (décision) / NP-difficile (optimisation)** | 17, 145 |
| Postier chinois | polynomial | 17 |
| Flot maximal / coupe minimale | polynomial | 192 |
| Couplage (Edmonds) ; couplage biparti | polynomial | 19, 189 |
| Couverture par arêtes | polynomial | 20 |
| **Couverture par sommets** | **NP-complet** | 20 |
| ACM | polynomial (gloutons exacts) | 162 |
| Clique de taille ≥ k (décision) | **NP-complet** | 22 |
| Lister toutes les cliques maximales | **EXP** (il peut y en avoir un nombre exponentiel) | 22 |
| k-coloriage, décision, k = 1 | trivial (G sans arête ?) | 206 |
| k-coloriage, k = 2 | **polynomial** (BFS/DFS, test de bipartisme) | 206 |
| k-coloriage, k ≥ 3 | **NP-complet** | 206 |
| Calcul de χ(G) | **NP-difficile** | 23, 206 |

Face à un problème NP-complet (slide 207), trois familles d'approches : **algorithmes exacts** (backtracking, *branch & bound*, exponentiels mais optimaux, petits graphes), **algorithmes d'approximation** (garantie « pas trop loin » de l'optimum), **heuristiques gloutonnes** (rapides, aucune garantie ; standard industriel : GCC, LLVM, planificateurs d'examens). Aller plus loin (slide 228) : *recuit simulé*, *algorithmes génétiques*, benchmarks DIMACS.

## 2.17 Formulaire de poche

| À retenir | Formule |
|---|---|
| Somme des degrés | Σ d(v) = 2\|E\| |
| Arbre à n sommets | n − 1 arêtes, connexe, acyclique |
| Acyclique / connexe | \|E\| ≤ n − 1 / \|E\| ≥ n − 1 |
| Connexités | k(G) ≤ k′(G) ≤ δ(G) |
| Nombre chromatique | ω(G) ≤ χ(G) ≤ Δ(G) + 1 ; Brooks : ≤ Δ(G) |
| Flot | flot max = coupe min |
| Couplage biparti | couplage max = flot max du réseau associé |
| Équation de Bellman | D(t) = min_x (D(x) + p(x, t)) |
| Cruches | (r+1)(s+1) configurations |
| Chemin de longueur k | (Aᵏ)_ij *(complément)* |

---

# Partie 3 — Python : Méthodes SageMath

Le cours (slide 59) précise que **« tous les algorithmes vus dans ce cours sont déjà codés : il faudra définir le graphe, puis appliquer correctement »**. Cette partie est la fiche de ces méthodes : de quoi **construire** un graphe, l'**interroger**, et appeler les algorithmes **natifs** de Sage. La partie 4 donne ensuite, pour chaque algorithme, la méthode native *et* ma fonction écrite à la main (utile pour comprendre ce que fait l'algo, et probablement ce que l'examen demande de savoir expliquer).

Documentation officielle (slide 63) : `generic_graph`, `graph`, `digraph` et `graph_plot` sous <https://doc.sagemath.org/html/en/reference/graphs/>. Dans Sage, `G.methode?` affiche la docstring et la signature exacte, `G.<TAB>` liste les méthodes.

> **Lire les ⚠️** : l'API de Sage évolue (valeurs par défaut, noms d'algorithmes). Je n'ai pas pu exécuter Sage ici ; ce qui est marqué ⚠️ est à confirmer avec `?`.

## 3.1 Démarrer

```python
# Notebook JupyterLab (MyDocker, slide 59) : tout est déjà importé.
G = Graph()        # non orienté  (slide 60)
D = DiGraph()      # orienté / dirigé

# Script .py lancé avec  sage -python fichier.py  :
from sage.all import Graph, DiGraph, DisjointSet, graphs, digraphs, matrix
```

Dans un notebook, `^` est la puissance (`A^3`) ; dans un fichier `.py` pur, utiliser `**` (`A**3`).

## 3.2 Créer un graphe

### Mots-clés du cours (slides 60-62)

| Méthode | Effet |
|---|---|
| `G.add_vertex(nom)` | ajoute un sommet (le nom peut être un `str`, un `int`, un tuple…) |
| `G.add_vertices([liste])` | ajoute plusieurs sommets |
| `G.add_edge(u, v)` ou `G.add_edge((u, v))` | ajoute une arête / un arc ; **crée les sommets s'ils n'existent pas** |
| `G.add_edge(u, v, étiquette)` ou `G.add_edge((u, v, étiquette))` | ajoute une arête **valuée** : l'**étiquette (label) sert de poids ou de capacité** |
| `G.add_edges([(u, v), (v, w, 5), …])` | ajoute une liste d'arêtes (crée aussi les sommets) |

```python
# Exemple fil rouge des slides 26-27 (non orienté, puis orienté)
E = [("a","d"),("b","c"),("b","d"),("d","e"),("e","c"),("e","h"),
     ("h","d"),("f","g"),("d","g"),("g","h")]
G = Graph();   G.add_edges(E)
D = DiGraph(); D.add_edges(E)

# Graphe valué (slide 122) : poids = 3e élément
H = Graph()
H.add_edges([("A","B",7), ("A","C",9), ("A","F",14), ("B","C",10), ("B","D",15),
             ("C","D",11), ("C","F",2), ("D","E",6), ("E","F",9)])
```

### Depuis une représentation (slide 61)

```python
# Liste d'adjacence : dict {sommet: liste de voisins}
G = Graph({0: [1, 2], 1: [2], 2: []})
# dict de dict : {sommet: {voisin: étiquette}}  (valué)
H = Graph({"A": {"B": 7, "C": 9}, "B": {"C": 10}})
# Liste d'arêtes
G = Graph([(0, 1), (1, 2), (2, 0)])
# Matrice d'adjacence (symétrique et à diagonale nulle pour un graphe simple non orienté)
G = Graph(matrix([[0,1,1],[1,0,1],[1,1,0]]))
D = DiGraph(matrix([[0,1,0],[0,0,1],[1,0,0]]))
# Matrice pondérée
H = Graph(matrix([[0,3,0],[3,0,4],[0,4,0]]), format="weighted_adjacency_matrix")  # ⚠️ le zéro = « pas d'arête »
```

Slide 61 : *« si non orienté, vérifier les conditions »* : un dict d'adjacence ou une matrice incohérents (arête de u vers v mais pas de v vers u) ne donnent pas le graphe attendu ; Sage symétrise ou signale une erreur selon le cas.

### Graphes classiques prêts à l'emploi

| Appel | Graphe |
|---|---|
| `graphs.CompleteGraph(n)` | Kₙ (slide 31) |
| `graphs.CycleGraph(n)`, `graphs.PathGraph(n)` | cycle Cₙ, chemin Pₙ |
| `graphs.CompleteBipartiteGraph(p, q)` | K_{p,q} (bipartite) |
| `graphs.PetersenGraph()` | graphe de Petersen (χ = 3) |
| `graphs.GridGraph([n, m])` | grille n × m |
| `graphs.MycielskiGraph(k)` | graphe de Mycielski (slide 227) |
| `graphs.RandomGNP(n, p)`, `graphs.RandomTree(n)` | aléatoires, pour tester |
| `digraphs.RandomDirectedGNP(n, p)` | orienté aléatoire |

## 3.3 Interroger un graphe

| Besoin | Méthode | Retour / remarque |
|---|---|---|
| liste des sommets | `G.vertices()`, `list(G)`, `G.vertex_iterator()` | **`for v in G:` énumère les sommets** (slide 62). `vertices()` essaie de trier : ⚠️ erreur si types mélangés, préférer `list(G)` |
| nombre de sommets / d'arêtes | `G.order()`, `G.size()` ; `G.num_verts()`, `G.num_edges()` | \|V\| et \|E\| |
| arêtes | `G.edges()` | liste de **triplets** `(u, v, étiquette)` ; `G.edges(labels=False)` → paires |
| arêtes en itérateur | `G.edge_iterator(labels=True)` | utilisé par mes fonctions |
| étiquette d'une arête | `G.edge_label(u, v)` | `None` si pas d'étiquette |
| modifier l'étiquette | `G.set_edge_label(u, v, w)` | |
| test d'existence | `G.has_vertex(v)`, `G.has_edge(u, v)`, `v in G` | |
| **voisins** (slide 62) | `G.neighbors(v)` | liste ; pour un `DiGraph` ⚠️ renvoie entrants **et** sortants → utiliser les deux suivantes |
| voisins entrants / sortants | `D.neighbors_in(v)`, `D.neighbors_out(v)` | prédécesseurs / successeurs (slide 30) |
| arêtes incidentes | `D.incoming_edges(v)`, `D.outgoing_edges(v)`, `G.edges_incident(v)` | |
| **degré** (slide 62) | `G.degree(v)` ; `G.degree()` → liste de tous les degrés | pour un `DiGraph` : degré entrant + sortant |
| degré entrant / sortant | `D.in_degree(v)`, `D.out_degree(v)` | d⁻(v), d⁺(v) |
| suite / histogramme des degrés | `G.degree_sequence()`, `G.degree_histogram()` | ⚠️ la slide 62 écrit `degree_histogram('d')`, mais la méthode ne prend **pas** d'argument de sommet : histogramme de **tout** le graphe |
| δ(G), Δ(G) | `min(G.degree())`, `max(G.degree())` | degré minimum / maximum |
| **matrice d'adjacence** (slide 62) | `G.adjacency_matrix()` | matrice Sage ; `A^k` compte les chaînes de longueur k |
| matrice d'adjacence pondérée | `G.weighted_adjacency_matrix()` | |
| **matrice d'incidence** | `D.incidence_matrix()` | pour un `DiGraph`, −1 à la source et +1 à la destination, comme la slide 46 |
| distance, diamètre | `G.distance(u, v)`, `G.diameter()`, `G.eccentricity(v)`, `G.radius()` | slide 41 |
| conversion en dict | `G.to_dictionary()` | |

## 3.4 Modifier / transformer un graphe

| Méthode | Effet |
|---|---|
| `G.delete_vertex(v)`, `G.delete_vertices([…])` | supprime des sommets (et leurs arêtes) |
| `G.delete_edge(u, v)`, `G.delete_edges([…])` | supprime des arêtes |
| `G.copy()` | copie indépendante : **à faire avant de modifier un graphe d'entrée** |
| `G.subgraph(vertices=W)` | **sous-graphe** induit par W (slide 34) |
| `G.subgraph(edges=F)` | graphe partiel (slide 34) — ⚠️ vérifier que tous les sommets sont conservés (`vertices=G.vertices()` à passer en plus au besoin) |
| `G.to_directed()`, `G.to_undirected()` | change l'orientation (slide 62) |
| `D.reverse()` | **inverse le sens des flèches** (slide 62) |
| `G.complement()` | graphe complémentaire |
| `G.relabel(...)` | renomme les sommets |
| `G.weighted(True)` | déclare le graphe pondéré (utile pour la comparaison `==` ; mes fonctions n'en ont pas besoin) |

## 3.5 Tester une propriété

| Test | Méthode | Notion du cours |
|---|---|---|
| connexe | `G.is_connected()` | slide 74 (pour un `DiGraph`, c'est la connexité **faible**) |
| fortement connexe | `D.is_strongly_connected()` | slide 92 |
| bipartite | `G.is_bipartite()` ; avec certificat : `G.is_bipartite(certificate=True)` | slide 32 |
| planaire | `G.is_planar()` | slide 62 |
| arbre / forêt | `G.is_tree()`, `G.is_forest()` | slide 140 |
| sans circuit | `D.is_directed_acyclic()` | slide 103 |
| eulérien | `G.is_eulerian()` | slide 16 |
| hamiltonien | `G.is_hamiltonian()` | slide 16 (NP-complet : lent) |
| clique | `G.is_clique(vertices)` | slide 201 |
| parfait | `G.is_perfect()` | slide 227 |
| régulier | `G.is_regular()` | |
| isomorphes | `G.is_isomorphic(H)` | |

## 3.6 Parcours et connexité (chapitre 3 du cours)

| Algorithme du cours | Méthode Sage | Retour |
|---|---|---|
| **Parcours en largeur** (slide 88) | `G.breadth_first_search(s)` | générateur de sommets dans l'ordre BFS. Options : `report_distance=True` (renvoie `(sommet, distance)`), `edges=True`, `ignore_direction=True` ⚠️ |
| **Parcours en profondeur** (slides 83, 85) | `G.depth_first_search(s)` | générateur de sommets dans l'ordre DFS |
| **Composantes connexes** (slide 76) | `G.connected_components()` | liste de listes de sommets ; `G.connected_components_number()` ; `G.connected_component_containing_vertex(v)` ; sous-graphes : `[G.subgraph(c) for c in G.connected_components()]` |
| **CFC** (slides 94-97) | `D.strongly_connected_components()` | liste de listes ; `D.strongly_connected_component_containing_vertex(v)` |
| **Graphe réduit** (slide 95) | `D.strongly_connected_components_digraph()` | `DiGraph` dont chaque sommet est une CFC ⚠️ (le nommage des sommets dépend de la version) |
| **Tri topologique** (slide 104) | `D.topological_sort()` | liste des sommets, `u` avant `v` pour chaque arc `u → v` ; ⚠️ lève `TypeError` si le graphe a un circuit ; tous les tris : `D.topological_sort_generator()` |
| **Existence de cycle** (slide 38) | `G.is_forest()` / `D.is_directed_acyclic()` ; un cycle explicite : `G.cycle_basis()` ⚠️ (base de cycles) | |
| **k-connexité** (slides 99-101) | `G.vertex_connectivity()` → k(G) ; `G.edge_connectivity()` → k′(G) | **Menger** : `G.edge_disjoint_paths(s, t)` ⚠️ |
| **Sommets d'articulation, ponts** (cf. Fleury) | `G.blocks_and_cut_vertices()`, `G.bridges()` | ⚠️ `bridges()` : arêtes dont la suppression déconnecte |

## 3.7 Plus courts chemins (chapitre 4)

Tout passe par `by_weight=True` (utiliser les étiquettes comme poids) et éventuellement `weight_function=lambda e: e[2]` (`e = (u, v, étiquette)` ; **si on donne `weight_function`, `by_weight` est supposé vrai**). Une arête sans étiquette compte 1.

| Besoin | Méthode | Retour |
|---|---|---|
| un plus court chemin s → t | `G.shortest_path(s, t, by_weight=False, algorithm=None, weight_function=None)` | liste de sommets (liste vide si pas de chemin) |
| sa longueur | `G.shortest_path_length(s, t, by_weight=…)` | nombre / `+Infinity` |
| tous les chemins depuis s | `G.shortest_paths(s, by_weight=…)` | dict `sommet → chemin` |
| toutes les distances depuis s | `G.shortest_path_lengths(s, by_weight=…)` | dict `sommet → distance` |
| **toutes les paires** | `G.shortest_path_all_pairs(by_weight=…, algorithm=…)` | `(dist, pred)` : deux dict de dict |
| distances toutes paires | `G.distance_all_pairs(by_weight=…)` | dict de dict |
| **k plus courts chemins** (Yen) | `G.shortest_simple_paths(s, t, by_weight=…)` | générateur de chemins par longueur croissante |
| tous les chemins simples | `G.all_paths(s, t)` ⚠️ | exponentiel |

**Choix de l'algorithme (`algorithm=`)**, noms ⚠️ à vérifier pour votre version :

| Algorithme du cours | Valeur de `algorithm` |
|---|---|
| BFS (graphe non valué) | `"BFS"` ou `"BFS_Bid"` (BFS bidirectionnel) |
| **Dijkstra** | `"Dijkstra_Boost"` (rapide, C++), `"Dijkstra_NetworkX"` |
| **Bellman-Ford** | `"Bellman-Ford_Boost"` (détecte le cycle absorbant : exception `ValueError` ⚠️) |
| **Floyd-Warshall** | `"Floyd-Warshall-Cython"`, `"Floyd-Warshall-Python"` (via `shortest_path_all_pairs`) |
| **Johnson** | `"Johnson_Boost"` (via `shortest_path_all_pairs`) |
| *(défaut)* `algorithm=None` | Sage choisit : BFS si non valué, Dijkstra si poids ≥ 0, Bellman-Ford sinon ⚠️ |

Les fonctions bas niveau de Boost sont aussi importables (⚠️ vérifier les noms) :

```python
from sage.graphs.base.boost_graph import (dijkstra_shortest_paths, bellman_ford_shortest_paths,
                                          johnson_shortest_paths, floyd_warshall_shortest_paths)
dist, pred = dijkstra_shortest_paths(G, "A", weight_function=lambda e: e[2])   # (distances, prédécesseurs)
```

**A\*** : pas de méthode native à ma connaissance ⚠️. Voie de secours : passer par NetworkX, `import networkx as nx ; nx.astar_path(G.networkx_graph(), s, t, heuristic=h, weight="weight")` (⚠️ vérifier que les étiquettes sont bien lues comme poids ; sinon construire le graphe NetworkX soi-même). Ma fonction `a_etoile` (partie 4) évite ce problème.

## 3.8 Arbres couvrants (chapitre 5)

| Besoin | Méthode | Remarque |
|---|---|---|
| **ACM** (Kruskal, Prim) | `G.min_spanning_tree(weight_function=None, algorithm=…, starting_vertex=None)` | renvoie une **liste d'arêtes** `(u, v, poids)`, pas un graphe. `algorithm` ⚠️ : `"Kruskal"`, `"Kruskal_Boost"`, `"Prim_Boost"`, `"Prim_fringe"`, `"Prim_edge"`, `"NetworkX"` ; la valeur par défaut a changé entre versions : **la passer explicitement** |
| poids de l'ACM | `sum(w for _, _, w in G.min_spanning_tree(algorithm="Kruskal"))` | |
| en graphe | `Graph(G.min_spanning_tree(algorithm="Kruskal"))` ou `G.subgraph(edges=T)` | |
| Kruskal en module | `from sage.graphs.spanning_tree import kruskal` ; `kruskal(G, by_weight=True)` | existent aussi `kruskal_iterator`, `filter_kruskal`, `boruvka` |
| un arbre couvrant quelconque | `G.random_spanning_tree()`, `G.spanning_trees()` | ce dernier énumère **tous** les arbres couvrants |
| **nombre** d'arbres couvrants | `G.spanning_trees_count()` | formule de Kirchhoff / Cayley (« hors programme », slide 148) |

**Union-Find** (Kruskal, slide 161) :

```python
D = DisjointSet(G.vertices())      # une classe par sommet
D.find(x)                          # représentant de la classe de x
D.union(x, y)                      # fusionne les classes de x et y
D.number_of_subsets()
```

## 3.9 Flots, coupes, couplages (chapitre 6)

Les capacités sont les **étiquettes** des arcs d'un `DiGraph`.

| Besoin | Méthode | Remarque |
|---|---|---|
| **flot maximal** (Ford-Fulkerson) | `G.flow(s, p, value_only=True, use_edge_labels=True)` ⚠️ | `value_only=True` → la valeur ; `False` → ⚠️ la valeur et le flot sous forme de graphe (étiquette = flot sur l'arc). Avec `use_edge_labels=False`, **toutes les capacités valent 1**. ⚠️ Le défaut de `use_edge_labels` **dépend de la méthode** (`True` pour `flow`, `False` pour `edge_cut`, `edge_connectivity`, `matching`) : toujours le **passer explicitement** |
| algorithme du flot | `algorithm="FF"` (Ford-Fulkerson), `"LP"` (programmation linéaire) ⚠️ | |
| **coupe minimale** | `G.edge_cut(s, p, value_only=True, use_edge_labels=True)` ⚠️ | **attention : `use_edge_labels` vaut `False` par défaut**. `vertices=True` renvoie aussi la partition (Y, Z) ⚠️ |
| coupe de sommets | `G.vertex_cut(s, p)` | |
| chemins disjoints (Menger) | `G.edge_disjoint_paths(s, t)`, `G.vertex_disjoint_paths(s, t)` ⚠️ | |
| **couplage maximum** | `G.matching(value_only=False, algorithm="Edmonds", use_edge_labels=False)` | liste d'arêtes ; `value_only=True` → sa taille. `algorithm="Edmonds"` = **algorithme des fleurs et pétales** (slide 19, via NetworkX) ; `"LP"` = programmation linéaire |
| couplage parfait ? | `G.has_perfect_matching()`, `G.perfect_matchings()` | ⚠️ |
| ensembles d'un graphe bipartite | `G.bipartite_sets()` → `(U, W)` ; `G.bipartite_color()` → dict sommet → 0/1 | échoue si G n'est pas bipartite |
| couverture par sommets | `G.vertex_cover(value_only=False)` | NP-complet, mais résolu exactement par programmation linéaire |
| stable maximum | `G.independent_set()` | |
| mariages stables (Gale-Shapley) | pas de méthode native à ma connaissance ⚠️ | voir ma fonction `gale_shapley` |
| couverture par arêtes | pas de méthode native à ma connaissance ⚠️ | voir `couverture_aretes` |

## 3.10 Cliques et coloriage (chapitre 7)

| Besoin | Méthode | Retour |
|---|---|---|
| **toutes les cliques maximales** | `G.cliques_maximal()` | liste de listes (Bron-Kerbosch, `algorithm="native"` ou `"networkx"` ⚠️) |
| **une clique maximum** | `G.clique_maximum()` | liste de sommets |
| **ω(G)** | `G.clique_number()` | entier |
| **toutes** les cliques de taille maximum | `G.cliques_maximum()` | liste de listes |
| **coloriage optimal** | `G.coloring()` | **liste de classes de couleur** (chaque classe est une liste de sommets) |
| coloriage avec k couleurs | `G.coloring(k=3)` | classes, ou `False` si impossible ⚠️ |
| **χ(G)** | `G.chromatic_number()` | entier |
| algorithme du coloriage | `algorithm="DLX"` (recherche exacte) ou `"MILP"` ⚠️ | exact donc exponentiel (NP-difficile, slide 206) |
| polynôme chromatique | `G.chromatic_polynomial()` | |
| coloriage d'arêtes | `G.chromatic_index()`, `from sage.graphs.graph_coloring import edge_coloring` | slide 23 |
| **Welsh-Powell / DSatur** | **pas de méthode native dans Sage** ⚠️ ; équivalents NetworkX : `nx.greedy_color(G.networkx_graph(), strategy="largest_first")` ≈ Welsh-Powell, `strategy="DSATUR"` ≈ DSatur | voir mes fonctions `welsh_powell`, `dsatur` |

Convertir la liste de classes de Sage en dictionnaire `sommet → couleur` (comme dans les slides) :

```python
classes = G.coloring()
couleur = {v: i for i, classe in enumerate(classes, start=1) for v in classe}
```

## 3.11 Eulérien, hamiltonien, voyageur de commerce

| Besoin | Méthode | Remarque |
|---|---|---|
| cycle eulérien existe ? | `G.is_eulerian()` | `G.is_eulerian(path=True)` pour un **chemin** eulérien |
| **cycle eulérien** | `G.eulerian_circuit(return_vertices=True)` | liste de sommets ; sans option, liste d'arêtes. ⚠️ Pas de circuit eulérien : `False` ou exception selon la version |
| cycle hamiltonien | `G.hamiltonian_cycle()` | ⚠️ NP-complet : exponentiel dans le pire cas |
| **voyageur de commerce** | `G.traveling_salesman_problem(use_edge_labels=True)` | ⚠️ cycle hamiltonien de poids minimal par programmation linéaire (exact) ; **pas** la 2-approximation du cours (slide 145), voir `tsp_approx_2` |
| postier chinois | pas de méthode native à ma connaissance ⚠️ | |

## 3.12 Dessiner (slide 62)

```python
G.show()                                        # dessin dans le notebook
G.show(edge_labels=True)                        # affiche les poids / capacités sur les arêtes
G.show(layout="circular")                       # « spring » par défaut ; aussi "planar", "ranked"
G.show(vertex_size=1000, dist=50)               # réglages utilisés slide 69
G.graphplot(pos=d).show()                       # d : dict {sommet: (x, y)} de positions absolues
G.set_pos(d)                                    # fixe les positions pour les appels suivants
G.show(partition=G.coloring())                  # une couleur par classe : visualise un coloriage !
G.show(edge_colors={"red": T})                  # T : liste d'arêtes à mettre en rouge (ex. un ACM)
```

`G.show()` ne fonctionne que dans un environnement graphique (notebook) ; dans un script, utiliser `G.plot().save("g.png")`.

## 3.13 Correspondance « algorithme du cours → Sage natif → ma fonction »

| Algorithme (slide) | Méthode Sage native | Ma fonction (partie 4) |
|---|---|---|
| BFS (88) | `G.breadth_first_search(s)` | `bfs` |
| DFS (83, 85) | `G.depth_first_search(s)` | `dfs`, `dfs_pile` |
| Composantes connexes (76) | `G.connected_components()` | `composantes_connexes` |
| CFC (96-97) | `D.strongly_connected_components()` | `cfc_sommet`, `toutes_cfc` |
| Graphe réduit (95) | `D.strongly_connected_components_digraph()` | `graphe_reduit` |
| Tri topologique (104) | `D.topological_sort()` | `tri_topologique` |
| PCM non valué (113-115) | `G.shortest_path(s, t)` | `pcm_bfs`, `plus_court_chemin` |
| Dijkstra (121) | `G.shortest_path(s, t, by_weight=True, algorithm="Dijkstra_Boost")` | `dijkstra_naif`, `dijkstra` |
| Bellman-Ford (131) | `…algorithm="Bellman-Ford_Boost"` | `bellman_ford` |
| Floyd-Warshall (137) | `G.shortest_path_all_pairs(by_weight=True, algorithm="Floyd-Warshall-Cython")` | `floyd_warshall` |
| Johnson (137) | `…algorithm="Johnson_Boost"` | `johnson` |
| A\* (15, 137) | *(aucune)* ⚠️ | `a_etoile` |
| Fleury, Hierholzer (16) | `G.eulerian_circuit()` | `fleury`, `hierholzer` |
| TSP 2-approx (145) | *(exact seulement)* `traveling_salesman_problem` | `tsp_approx_2` |
| Kruskal (151), Prim (156) | `G.min_spanning_tree(algorithm=…)` | `kruskal`, `prim` |
| Single-linkage (145) | *(aucune)* | `single_linkage` |
| Ford-Fulkerson, Edmonds-Karp (177-181) | `G.flow(s, p, use_edge_labels=True)` | `ford_fulkerson`, `chaine_augmentante`, `graphe_ecart` |
| Coupe minimale (183-184) | `G.edge_cut(s, p, use_edge_labels=True)` | `coupe_minimale` |
| Couplage biparti par flot (188) | `G.matching()` | `couplage_biparti_flot` |
| Hopcroft-Karp (189) | *(`G.matching()` donne le même résultat)* | `hopcroft_karp` |
| Edmonds, fleurs et pétales (19) | `G.matching(algorithm="Edmonds")` | `couplage_maximum_edmonds` (appelle Sage) |
| Gale-Shapley (19) | *(aucune)* ⚠️ | `gale_shapley` |
| Couverture par arêtes (20) | *(aucune)* ⚠️ | `couverture_aretes` |
| Connexité k, k′ (99-101) | `G.vertex_connectivity()`, `G.edge_connectivity()` | `connexite_sommets`, `connexite_aretes` |
| Bron-Kerbosch (228) | `G.cliques_maximal()` | `bron_kerbosch`, `clique_maximum` |
| Glouton / Welsh-Powell (209-210) | *(aucune)* ⚠️ | `glouton`, `welsh_powell` |
| DSatur (218) | *(aucune)* ⚠️ | `dsatur` |
| 2-coloriage, test bipartite (206) | `G.is_bipartite()`, `G.bipartite_color()` | `deux_coloriage` |
| Coloriage exact (207) | `G.coloring()`, `G.chromatic_number()` | `coloriage_exact`, `nombre_chromatique_exact` |
| Graphe des états : Nim, cruches (65-71) | *(construction à la main)* | `graphe_nim`, `positions_gagnantes`, `graphe_cruches`, `quantites_atteignables` |

## 3.14 Pièges Sage

1. **Les poids sont des étiquettes.** Oublier `by_weight=True` ou `use_edge_labels=True` donne des résultats « non valués » (poids 1) **sans erreur**.
2. **`G.edges()` ⇒ triplets.** Pour des paires : `G.edges(labels=False)`.
3. **`min_spanning_tree` renvoie des arêtes**, pas un graphe.
4. **`G.neighbors(v)` sur un `DiGraph`** n'est pas « les successeurs » : écrire `neighbors_out` / `neighbors_in`.
5. **Un graphe modifié en place** : `G.subgraph(...)` renvoie une copie (`inplace=False` par défaut), mais `G.delete_vertex(v)` modifie `G`. Faire `H = G.copy()` avant.
6. **`G.coloring()` renvoie des classes** (liste de listes), pas un dictionnaire sommet → couleur.
7. **Graphe orienté et connexité** : `D.is_connected()` teste la connexité **faible**. Pour la forte connexité : `D.is_strongly_connected()`.
8. **`use_edge_labels`** : avec `False`, toutes les capacités valent 1 (ce qui est justement ce qu'on veut pour un couplage biparti, mais pas pour l'exemple de la slide 176). Le défaut varie selon la méthode ⚠️ : le préciser à chaque appel (`flow`, `edge_cut`, `edge_connectivity`, `matching`).
9. **Sommets non comparables** (`str` et `int` mélangés) : certaines méthodes triant les sommets échouent ; homogénéiser les noms.

---

# Partie 4 — Fiches de révisions : Les algo utiles

Chaque fiche suit le même plan : **problème résolu → idée (comment l'algo est pensé) → étapes → complexité → pièges → méthode Sage native → ma fonction Python**.

## 4.0 Quel algorithme pour quel problème ?

| Je veux… | Algorithme | Complexité | Fiche |
|---|---|---|---|
| lister tous les sommets d'une composante, une fois chacun | **BFS** ou **DFS** | O(\|V\|+\|E\|) | 4.1 |
| séparer un graphe non orienté en morceaux connexes | **composantes connexes** | O(\|V\|+\|E\|) | 4.1 |
| prouver / trouver un cycle | **marquage** (sommets de degré ≥ 2) | O(\|V\|+\|E\|) | 4.1 |
| séparer un graphe orienté en blocs « mutuellement atteignables » | **CFC** (parcours avant ∩ arrière) + **graphe réduit** | O(n·(n+m)) pour toutes les CFC | 4.1 |
| ordonner des tâches avec contraintes de précédence | **tri topologique** (DFS postfixe) | O(\|V\|+\|E\|) | 4.1 |
| plus court chemin, **graphe non valué** | **PCM-BFS** | O(\|V\|+\|E\|) | 4.2 |
| plus court chemin, **poids ≥ 0** | **Dijkstra** | O(n²) ou O((n+m) log n) | 4.2 |
| plus court chemin, **poids négatifs** / détecter un cycle absorbant | **Bellman-Ford** | O(n·m) | 4.2 |
| plus courts chemins **entre toutes les paires** | **Floyd-Warshall** / **Johnson** | O(n³) / O(n·m + n² log n) | 4.2 |
| plus court chemin avec une **heuristique** de distance | **A\*** | ≤ Dijkstra | 4.2 |
| passer **une fois par chaque arête** | **Hierholzer** / **Fleury** | O(m) / O(m²) | 4.3 |
| passer par tous les sommets, coût minimal (**voyageur**) | **2-approximation** (ACM + DFS) | O(m log n) | 4.3 |
| relier tous les sommets au moindre coût | **Kruskal** / **Prim** | O(m log m) / O((m+n) log n) | 4.4 |
| regrouper des données en k clusters | **single-linkage** (ACM − k−1 arêtes) | | 4.4 |
| faire passer le maximum à travers un réseau ; trouver le goulot | **Ford-Fulkerson** / **Edmonds-Karp** + **coupe min** | O(f·m) / O(n·m²) | 4.5 |
| affecter tâches ↔ machines (graphe biparti) | **couplage par flot** / **Hopcroft-Karp** | O(√n·m) | 4.6 |
| couplage dans un graphe quelconque | **Edmonds** (fleurs et pétales) | polynomial | 4.6 |
| couplage avec préférences | **Gale-Shapley** | O(n²) | 4.6 |
| couvrir tous les sommets par des arêtes | couplage max + glouton (**Gallai**) | polynomial | 4.6 |
| connectivité k(G), k′(G) | **Menger** (flots unitaires) | | 4.1 |
| plus grande clique / toutes les cliques maximales | **Bron-Kerbosch** | exponentiel | 4.7 |
| colorier avec peu de couleurs (heuristique) | **Welsh-Powell** / **DSatur** | O(n²) | 4.7 |
| colorier avec 2 couleurs / tester si biparti | **BFS en alternant** | O(\|V\|+\|E\|) | 4.7 |
| colorier **de façon optimale** (petit graphe) | **backtracking** | exponentiel | 4.7 |
| gagner un jeu / atteindre une quantité | **graphe des états** + parcours | | 4.8 |

---

## 4.1 Parcours et connexité

### 4.1.1 Parcours en largeur — BFS (slides 87-89)

- **Problème** : explorer **une composante connexe** en visitant chaque sommet **une seule fois**, **par niveaux** (d'abord les voisins de la source, puis leurs voisins non vus…).
- **Idée** : on garde les sommets découverts dans une **FILE** (premier arrivé, premier parti). Un sommet est **marqué dès qu'il est mis en file**, donc jamais ajouté deux fois.
- **Étapes** : ajouter s à la file F et le marquer ; tant que F est non vide : soit u la tête ; pour chaque voisin v non marqué de u, ajouter v à F et le marquer ; défiler u.
- **Complexité** : **O(\|V\|+\|E\|)** (chaque sommet et chaque arête vus une fois).
- **Pièges** : l'ordre de visite des voisins est arbitraire (slide 89) ; ne parcourt que la composante de s.
- **Sage** : `G.breadth_first_search(s)`.

```python
def bfs(G, s):
    """Parcours en largeur (slide 88) : exploration par niveaux, avec une FILE.
    Renvoie la liste des sommets atteints depuis s, dans l'ordre de visite. O(|V|+|E|)."""
    marque = {s}
    file = deque([s])
    ordre = []
    while file:
        u = file.popleft()                 # tête de file
        ordre.append(u)
        for v in _succ(G, u):
            if v not in marque:
                marque.add(v)              # on marque au moment de l'ajout
                file.append(v)
    return ordre
```

### 4.1.2 Parcours en profondeur — DFS (slides 83-86)

- **Problème** : même objectif que BFS, mais en **explorant à fond** une branche avant de revenir en arrière.
- **Idée** : **récursion** (la pile d'appels fait office de pile) ou **PILE explicite** (slide 85) : tant que le sommet du dessus a un voisin non marqué, on y va et on l'empile ; sinon on **dépile**.
- **Étapes (récursif, slide 83)** : marquer s ; pour chaque voisin v de s non marqué : DFS(G, v).
- **Complexité** : **O(\|V\|+\|E\|)**.
- **Pièges** : la version récursive peut dépasser la limite de récursion de Python (~1000) sur un grand graphe ⇒ préférer `dfs_pile`, ou `sys.setrecursionlimit`.
- **Sage** : `G.depth_first_search(s)`.

```python
def dfs(G, s, marque=None, ordre=None):
    """Parcours en profondeur, version récursive (slide 83). O(|V|+|E|)."""
    if marque is None:
        marque, ordre = set(), []
    marque.add(s)
    ordre.append(s)
    for v in _succ(G, s):
        if v not in marque:
            dfs(G, v, marque, ordre)
    return ordre


def dfs_pile(G, s):
    """Parcours en profondeur avec une PILE explicite (slide 85).
    Même ordre de visite que la version récursive."""
    marque, ordre = {s}, [s]
    pile = [(s, iter(_succ(G, s)))]        # (sommet, itérateur sur ses voisins)
    while pile:
        u, voisins = pile[-1]
        for v in voisins:
            if v not in marque:            # voisin non marqué : on empile
                marque.add(v)
                ordre.append(v)
                pile.append((v, iter(_succ(G, v))))
                break
        else:                              # plus de voisin libre : on dépile
            pile.pop()
    return ordre
```

### 4.1.3 Composantes connexes (slides 74-77)

- **Problème** : décomposer un graphe non orienté en **composantes connexes** (sous-graphes connexes maximaux).
- **Idée** : lancer un parcours (BFS ou DFS) depuis un sommet non encore vu ; tout ce qui est atteint forme **une composante** ; recommencer tant qu'il reste des sommets non marqués.
- **Complexité** : **O(\|V\|+\|E\|)**.
- **Pièges** : un sommet isolé est une composante ; pour un graphe orienté, cette fonction **oublie l'orientation** (connexité faible).
- **Sage** : `G.connected_components()`, `G.is_connected()`.

```python
def composantes_connexes(G):
    """Composantes connexes (slides 76-77) : liste d'ensembles de sommets.
    Pour un graphe orienté, on oublie l'orientation (connexité faible)."""
    H = G.to_undirected() if G.is_directed() else G
    reste = set(H.vertex_iterator())
    composantes = []
    while reste:
        s = next(iter(reste))
        C = set(bfs(H, s))                 # un parcours = une composante connexe
        composantes.append(C)
        reste -= C
    return composantes


def est_connexe(G):
    """Graphe non vide à une seule composante connexe."""
    return len(composantes_connexes(G)) == 1
```

🧪 **Exemple sur le graphe fil rouge (slides 26 et 41)** : un BFS depuis `a` (seul voisin : `d`), les distances depuis `f` (d(f, e) = 3), le diamètre (4), le nombre de composantes connexes et le test d'Euler (sommets de degré impair ⇒ pas de cycle eulérien).

```python
# Graphe des slides 26 et 41
G = Graph()
G.add_edges([("a","d"),("b","c"),("b","d"),("d","e"),("e","c"),("e","h"),
             ("h","d"),("f","g"),("d","g"),("g","h")])
print(bfs(G, "a")[:2], len(bfs(G, "a")))   # a n'a qu'un voisin (d) ; la suite de l'ordre dépend des voisins
L, Pred = pcm_bfs(G, "f")                # distances depuis f
print(sorted(L.items()))
print(len(plus_court_chemin(G, "f", "e")) - 1, L["e"])   # distance f-e = 3 (slide 41)
print(max(max(pcm_bfs(G, v)[0].values()) for v in G))  # diamètre = 4 (slide 41)
print(len(composantes_connexes(G)), est_eulerien(G))
```

Sortie obtenue :

```text
['a', 'd'] 8
[('a', 3), ('b', 3), ('c', 4), ('d', 2), ('e', 3), ('f', 0), ('g', 1), ('h', 2)]
3 3
4
1 False
```

### 4.1.4 Existence d'un cycle (slide 38)

- **Problème** : si tous les sommets ont un degré ≥ 2, trouver un cycle (la slide prouve qu'il en existe un).
- **Idée (preuve par marquage)** : on construit une chaîne en avançant toujours vers un voisin **non marqué**. Quand on est bloqué sur x_k, comme d(x_k) ≥ 2, x_k a un voisin autre que x_{k−1}, forcément déjà marqué donc dans la chaîne : on le rejoint, ce qui **ferme un cycle**.
- **Complexité** : O(\|V\|+\|E\|).
- **Sage** : `G.is_forest()` (pas de cycle ?), `G.cycle_basis()`.

```python
def trouver_cycle(G):
    """Preuve par marquage de la slide 38 : si tout sommet est de degré >= 2,
    on avance de voisin non marqué en voisin non marqué ; le dernier sommet a
    forcément un voisin (autre que son prédécesseur) déjà dans la chaîne : cycle."""
    if any(G.degree(v) < 2 for v in G):
        raise ValueError("la propriété demande un degré minimum >= 2")
    x = next(iter(G))
    chaine, marque = [x], {x}
    while True:
        libres = [v for v in G.neighbors(chaine[-1]) if v not in marque]
        if not libres:
            break
        chaine.append(libres[0])
        marque.add(libres[0])
    dernier = chaine[-1]
    pere = chaine[-2] if len(chaine) > 1 else None
    v = next(w for w in G.neighbors(dernier) if w != pere)   # déjà marqué
    return chaine[chaine.index(v):] + [v]
```

### 4.1.5 Composantes fortement connexes — CFC (slides 94-97)

- **Problème** : dans un graphe **orienté**, regrouper les sommets **mutuellement atteignables** (chemin de x à y **et** de y à x).
- **Idée (double marquage)** : la CFC de s est l'ensemble des sommets **atteignables depuis s** (parcours dans le sens des flèches : V₁) **et** qui **atteignent s** (parcours en sens inverse : V₂). Donc **CFC(s) = V₁ ∩ V₂**.
- **Toutes les CFC (slide 97)** : prendre un sommet x de V′ (initialement V), calculer sa CFC Cᵢ, retirer Cᵢ de V′, répéter jusqu'à V′ = ∅.
- **Complexité** : un appel O(\|V\|+\|E\|) ; toutes les CFC : au plus n appels, donc O(n·(n+m)) avec cette méthode simple *(des algorithmes de Tarjan / Kosaraju font du linéaire, hors cours)*.
- **Graphe réduit (slide 95)** : un sommet par CFC, un arc entre deux CFC s'il existe un arc entre elles dans G. **Toujours sans circuit.** Ma fonction renvoie `(R, C)` : `R` est un `DiGraph` dont le sommet `i` correspond à la CFC `C[i]`.
- **Sage** : `D.strongly_connected_components()`, `D.strongly_connected_components_digraph()` ⚠️.

```python
def _atteignables(G, s, suivants):
    """Sommets atteignables depuis s en suivant la fonction `suivants` (marquage)."""
    marque, file = {s}, deque([s])
    while file:
        u = file.popleft()
        for v in suivants(G, u):
            if v not in marque:
                marque.add(v)
                file.append(v)
    return marque


def cfc_sommet(G, s):
    """Composante fortement connexe de s (slide 96) :
    parcours dans le sens des flèches (V1), puis en sens inverse (V2) ; CFC = V1 ∩ V2."""
    V1 = _atteignables(G, s, _succ)
    V2 = _atteignables(G, s, _pred)
    return V1 & V2


def toutes_cfc(G):
    """Toutes les composantes fortement connexes (slide 97) : on répète sur les sommets restants."""
    restants, C = set(G.vertex_iterator()), []
    while restants:
        x = next(iter(restants))
        Ci = cfc_sommet(G, x)
        C.append(Ci)
        restants -= Ci
    return C


def graphe_reduit(G):
    """Graphe réduit = quotient par la forte connexité (slide 95).
    Renvoie (R, C) : R a un sommet i par composante C[i] ; c'est un DAG."""
    C = toutes_cfc(G)
    numero = {v: i for i, Ci in enumerate(C) for v in Ci}
    R = DiGraph()
    R.add_vertices(range(len(C)))
    for u, v, *_ in G.edge_iterator():
        if numero[u] != numero[v]:
            R.add_edge(numero[u], numero[v])
    return R, C
```

🧪 **Exemple (slides 94-95)** : deux CFC {A, B, C} et {D, E}, graphe réduit à un arc.

```python
# Slides 94-95 : deux composantes fortement connexes {A,B,C} et {D,E}
D = DiGraph()
D.add_edges([("A","B"),("B","C"),("C","A"),("B","D"),("D","E"),("E","D")])
print(sorted(map(sorted, toutes_cfc(D))))
R, C = graphe_reduit(D)
print([(sorted(C[u]), sorted(C[v])) for u, v, *_ in R.edge_iterator()])   # un seul arc : A' -> B'
```

Sortie obtenue :

```text
[['A', 'B', 'C'], ['D', 'E']]
[(['A', 'B', 'C'], ['D', 'E'])]
```

### 4.1.6 Tri topologique (slides 103-104)

- **Problème** : ordonner les sommets d'un graphe orienté **sans circuit** pour que chaque arc u → v place u avant v (ordonnancement de tâches).
- **Idée** : lors d'un **DFS**, un sommet est « terminé » (dépilé) **après** tous ceux qu'on peut atteindre depuis lui. L'ordre de dépilement (**numérotation postfixe**) place donc les successeurs avant leur prédécesseur ; **lu à l'envers**, on obtient l'ordre voulu. La slide 104 utilise une file `F` où l'on ajoute `s` *après* l'exploration de ses voisins : c'est exactement l'ordre postfixe (ordre croissant de la slide 103).
- **Étapes** : pour chaque sommet non marqué s, `tritopoSlave(s)` = marquer s ; pour chaque voisin v non marqué, `tritopoSlave(v)` ; puis **ajouter s à F** (après la boucle).
- **Complexité** : **O(\|V\|+\|E\|)**.
- **Pièges** : ⚠️ le pseudo-code de la slide 104 écrit « Ajouter s à F » **à l'intérieur** de la boucle sur les voisins, ce qui ajouterait s plusieurs fois ; la bonne version (la mienne) l'ajoute **une fois, après** la boucle. Si le graphe a un circuit, la fonction lève `ValueError`.
- **Sage** : `D.topological_sort()`.

```python
def tri_topologique(G):
    """Tri topologique d'un graphe orienté sans circuit (slide 104) :
    DFS, puis numérotation POSTFIXE (ordre de dépilement) lue à l'envers.
    Renvoie les sommets tels que chaque arc u -> v place u avant v.
    Lève ValueError si G contient un circuit."""
    marque, en_cours, postfixe = set(), set(), []

    def visiter(s):
        marque.add(s)
        en_cours.add(s)
        for v in G.neighbors_out(s):
            if v in en_cours:
                raise ValueError("circuit détecté : pas de tri topologique")
            if v not in marque:
                visiter(v)
        en_cours.discard(s)
        postfixe.append(s)                 # s est « dépilé » : tous ses successeurs sont finis

    for s in G.vertex_iterator():
        if s not in marque:
            visiter(s)
    return postfixe[::-1]
```

🧪 **Exemple** : ordonnancement de tâches (chantier).

```python
# Ordonnancement de tâches : un arc u -> v signifie « u avant v »
T = DiGraph()
T.add_edges([("fondations","murs"),("murs","toit"),("murs","electricite"),
             ("electricite","peinture"),("toit","peinture")])
ordre = tri_topologique(T)
print(all(ordre.index(u) < ordre.index(v) for u, v, *_ in T.edge_iterator()))
```

Sortie obtenue :

```text
True
```

### 4.1.7 k-connexité et théorème de Menger (slides 99-101)

- **Problème** : mesurer la robustesse d'un graphe non orienté : k(G) (sommets à retirer pour le déconnecter), k′(G) (arêtes à retirer).
- **Idée pour k′** : **Menger** — le nombre minimum d'arêtes séparant s de t est le nombre maximum de chemins arête-disjoints de s à t, c'est-à-dire le **flot maximal de s à t quand toutes les capacités valent 1**. k′(G) = minimum de ce flot sur t, pour s fixé. Pour k(G), on teste par force brute (exponentiel, petits graphes) tous les ensembles de sommets par taille croissante.
- **Sage** : `G.edge_connectivity()`, `G.vertex_connectivity()`.

```python
def connexite_aretes(G):
    """k'(G) par le théorème de Menger (slide 101) : min sur t de (nb max de chemins
    arête-disjoints de s à t) = flot max de s à t avec toutes les capacités à 1."""
    if G.order() < 2 or not est_connexe(G):
        return 0
    R = DiGraph()
    R.add_vertices(list(G.vertex_iterator()))
    for u, v, *_ in G.edge_iterator():
        R.add_edge(u, v, 1)
        R.add_edge(v, u, 1)
    s = next(iter(G))
    return min(ford_fulkerson(R, s, t)[0] for t in G.vertex_iterator() if t != s)


def connexite_sommets(G):
    """k(G) par la définition (slide 99) : plus petit nombre de sommets dont la suppression
    déconnecte G (convention : K_n -> n-1). Exponentiel : à réserver aux petits graphes."""
    n = G.order()
    for k in range(0, n - 1):
        for S in combinations(list(G.vertex_iterator()), k):
            H = G.copy()
            H.delete_vertices(list(S))
            if not est_connexe(H):
                return k
    return n - 1
```

---

## 4.2 Plus courts chemins

Rappel des trois cas (slide 109 / 136) :

| | BFS | Dijkstra | Bellman-Ford |
|---|---|---|---|
| Graphe | non valué | valué positif | valué quelconque |
| Poids négatifs | — | **non** | oui |
| Cycles absorbants | — | — | **détecte** |
| Complexité | O(n+m) | O((n+m) log n) | O(n·m) |
| Source unique, chemin reconstruit | oui | oui | oui |

**Fondement commun** : le principe de sous-optimalité (slide 112) et l'équation D(t) = min_x (D(x) + p(x, t)) (slide 118). Chaque sommet reçoit un label **L(v)** (la meilleure longueur connue) et un label **Pred(v)** (son prédécesseur sur ce chemin).

### 4.2.1 Plus courts chemins en nombre d'arêtes — PCM-BFS (slides 113-115)

- **Problème** : toutes les distances (en nombre d'arêtes) depuis s dans un **graphe non valué**.
- **Idée** : un BFS visite les sommets **par distance croissante** ; la distance d'un sommet est donc celle de son découvreur + 1. On enregistre `L(v) = L(u) + 1` et `Pred(v) = u`.
- **Récupérer le chemin (slide 115)** : on part de t, on **empile** `Pred(t)`, `Pred(Pred(t))`… jusqu'à s ; on dépile pour lire le chemin de s à t.
- **Remarque (slide 114)** : un sommet resté à ∞ est **inaccessible** depuis s.
- **Complexité** : O(\|V\|+\|E\|).
- **Sage** : `G.shortest_path(s, t)`, `G.shortest_path_lengths(s)`.

```python
def pcm_bfs(G, s):
    """Plus courts chemins en NOMBRE D'ARÊTES depuis s (slide 113).
    Renvoie (L, Pred) : L[v] = distance, Pred[v] = prédécesseur sur un plus court chemin.
    Un sommet absent de L est inaccessible (distance infinie)."""
    L, Pred = {s: 0}, {s: None}
    file = deque([s])
    while file:
        u = file.popleft()
        for v in _succ(G, u):
            if v not in L:                 # « non marqué »
                L[v] = L[u] + 1
                Pred[v] = u
                file.append(v)
    return L, Pred


def plus_court_chemin(G, s, t):
    """Un plus court chemin de s à t, graphe non valué (slide 115)."""
    _, Pred = pcm_bfs(G, s)
    return reconstruire_chemin(Pred, s, t)
```

### 4.2.2 Dijkstra (slides 118-126)

- **Problème** : plus courts chemins depuis s dans un graphe valué à **poids ≥ 0**.
- **Idée (glouton)** : on fait grossir un ensemble de sommets **« traités »** dont la distance est définitive. À chaque tour : (1) **sélection** du sommet non traité y de label **minimal** ; (2) **mise à jour** de ses voisins z : si `L(z) > L(y) + p(y, z)` alors `L(z) ← L(y) + p(y, z)` et `Pred(z) ← y`. Seuls les voisins du sommet ajouté changent (slide 119). *Pourquoi c'est correct* : comme les poids sont ≥ 0, aucun chemin passant par un sommet non traité ne peut raccourcir le label minimal.
- **Résultat** : un **arbre des plus courts chemins** (slide 122).
- **Complexité (slide 126)** :
  - **version naïve** (tableau non trié) : sélection O(n) répétée n fois = O(n²), mises à jour O(m) ⇒ **O(n²)**, adaptée aux **graphes denses** ;
  - **version tas binaire** : extraction O(log n) × n + mises à jour O(log n) × m ⇒ **O((n+m) log n)**, adaptée aux **graphes creux**.
- **Pièges** : **poids négatifs ⇒ Dijkstra faux** (slide 128 : un sommet « minimal » peut encore baisser). Mes fonctions lèvent `ValueError`.
- **Sage** : `G.shortest_path(s, t, by_weight=True, algorithm="Dijkstra_Boost")`.

```python
def _verifier_positif(w, u, v):
    if w < 0:
        raise ValueError(f"poids négatif sur ({u}, {v}) : Dijkstra n'est pas valable, utiliser Bellman-Ford")


def dijkstra_naif(G, s, poids_fn=None):
    """Dijkstra, version « tableau non trié » en O(n²) (slides 121 et 126) : adapté aux graphes denses.
    Renvoie (L, Pred) ; L[v] = inf si v est inaccessible."""
    w = poids_fn or (lambda u, v: poids(G, u, v))
    L = {v: inf for v in G.vertex_iterator()}
    Pred = {v: None for v in L}
    L[s] = 0
    non_marques = set(L)
    while non_marques:
        y = min(non_marques, key=L.get)    # phase 1 : sélection du sommet de poids minimal
        if L[y] == inf:
            break                          # le reste est inaccessible
        non_marques.remove(y)              # on marque y
        for z in _succ(G, y):              # phase 2 : mise à jour des voisins
            if z in non_marques:
                poids_yz = w(y, z)
                _verifier_positif(poids_yz, y, z)
                if L[z] > L[y] + poids_yz:
                    L[z], Pred[z] = L[y] + poids_yz, y
    return L, Pred


def dijkstra(G, s, poids_fn=None):
    """Dijkstra avec tas binaire (module heapq), O((n+m) log n) (slide 126) : graphes creux.
    Renvoie (L, Pred). `poids_fn(u, v)` permet de remplacer les étiquettes (utilisé par Johnson)."""
    w = poids_fn or (lambda u, v: poids(G, u, v))
    L = {v: inf for v in G.vertex_iterator()}
    Pred = {v: None for v in L}
    L[s] = 0
    tas, ordre = [(0, 0, s)], count(1)     # (distance, départage, sommet)
    traites = set()
    while tas:
        d, _, y = heappop(tas)
        if y in traites:
            continue                       # entrée périmée du tas
        traites.add(y)
        for z in _succ(G, y):
            if z in traites:
                continue
            poids_yz = w(y, z)
            _verifier_positif(poids_yz, y, z)
            if d + poids_yz < L[z]:
                L[z], Pred[z] = d + poids_yz, y
                heappush(tas, (L[z], next(ordre), z))
    return L, Pred
```

🧪 **Exemple (slide 122)** : distances depuis A, chemin A→E, et accord des deux versions.

```python
# Slide 122
G = Graph()
G.add_edges([("A","B",7),("A","C",9),("A","F",14),("B","C",10),("B","D",15),
             ("C","D",11),("C","F",2),("D","E",6),("E","F",9)])
L, Pred = dijkstra(G, "A")
print(sorted(L.items()))                 # [('A',0),('B',7),('C',9),('D',20),('E',20),('F',11)]
print(reconstruire_chemin(Pred, "A", "E"))
print(dijkstra_naif(G, "A")[0] == L)     # même résultat, en O(n²)
```

Sortie obtenue :

```text
[('A', 0), ('B', 7), ('C', 9), ('D', 20), ('E', 20), ('F', 11)]
['A', 'C', 'F', 'E']
True
```

### 4.2.3 Bellman-Ford (slides 128-134)

- **Problème** : plus courts chemins depuis s avec des **poids négatifs** possibles ; **détecter un cycle absorbant** (slide 129).
- **Idée (programmation dynamique, slide 130)** : après la i-ème passe, on a vu **au moins tous les plus courts chemins de ≤ i arêtes**. Comme un plus court chemin est élémentaire (≤ \|V\|−1 arêtes), \|V\|−1 passes de **relaxation de toutes les arêtes** suffisent.
- **Étapes (slide 131)** : L(s) = 0, les autres à ∞ ; répéter \|V\|−1 fois : pour toute arête (u, v), si `L(v) > L(u) + p(u, v)` alors mettre à jour L(v) et Pred(v).
- **Propriétés (slide 134)** : si aucun changement entre deux passes, on s'arrête ; **si un changement subsiste à la \|V\|-ième passe, il y a un cycle absorbant** (et réciproquement).
- **Complexité** : **O(\|V\|·\|E\|)**.
- **Pièges** : avec un cycle absorbant atteignable, il **n'y a pas de plus court chemin** : ma fonction renvoie `cycle_absorbant=True` et `L`, `Pred` ne sont pas significatifs. En **non orienté**, une arête de poids négatif est déjà un cycle absorbant (aller-retour).
- **Sage** : `…algorithm="Bellman-Ford_Boost"`.

```python
def bellman_ford(G, s, poids_fn=None):
    """Bellman-Ford (slide 131) : |V|-1 passes de relaxation de toutes les arêtes,
    plus une passe de détection. O(|V|·|E|). Poids négatifs autorisés.
    Renvoie (L, Pred, cycle_absorbant) ; cycle_absorbant = True s'il est atteignable depuis s
    (dans ce cas L et Pred ne sont pas significatifs)."""
    w = poids_fn or (lambda u, v: poids(G, u, v))
    L = {v: inf for v in G.vertex_iterator()}
    Pred = {v: None for v in L}
    L[s] = 0
    for _ in range(G.order()):             # |V|-1 passes + 1 passe pour détecter
        changement = False
        for u in G.vertex_iterator():
            if L[u] == inf:
                continue
            for v in _succ(G, u):
                if L[v] > L[u] + w(u, v):
                    L[v], Pred[v] = L[u] + w(u, v), u
                    changement = True
        if not changement:                 # rien n'a bougé : on peut s'arrêter
            return L, Pred, False
    return L, Pred, True                   # encore un changement à la |V|-ième passe
```

🧪 **Exemple (slides 132-133 puis 129)** : poids négatifs sans cycle absorbant, puis circuit de poids −43.

```python
# Slide 132 (poids négatifs) puis slide 129 (cycle absorbant)
G = DiGraph()
G.add_edges([("S","A",10),("S","E",8),("E","D",1),("D","A",-4),
             ("D","C",-1),("A","C",2),("C","B",-2),("B","A",1)])
L, Pred, cycle = bellman_ford(G, "S")
print(sorted(L.items()), cycle)
print(reconstruire_chemin(Pred, "S", "B"))
H = DiGraph()
H.add_edges([("A","B",2),("B","C",4),("C","D",1),("D","A",-50)])   # circuit de poids -43
print(bellman_ford(H, "A")[2])
d, cycle_fw = floyd_warshall(G)
print(d["S"]["B"], cycle_fw, johnson(G)[0]["S"]["B"])
```

Sortie obtenue :

```text
[('A', 5), ('B', 5), ('C', 7), ('D', 9), ('E', 8), ('S', 0)] False
['S', 'E', 'D', 'A', 'C', 'B']
True
5 False 5
```

### 4.2.4 Toutes les paires : Floyd-Warshall et Johnson (cités slides 15, 137)

**Floyd-Warshall — O(\|V\|³).**

- **Idée (programmation dynamique)** : d_k(i, j) = longueur du meilleur chemin de i à j qui n'utilise **que des sommets intermédiaires parmi {1..k}**. On passe de k−1 à k : `d_k(i,j) = min(d_{k−1}(i,j), d_{k−1}(i,k) + d_{k−1}(k,j))` (soit on évite k, soit on passe par k).
- **Détection** : s'il existe un sommet v avec `d(v, v) < 0`, il y a un cycle absorbant.
- Adapté aux graphes **denses** ; accepte les poids négatifs.

**Johnson — O(\|V\|·\|E\| + \|V\|² log \|V\|).**

- **Idée** : se ramener à Dijkstra (n fois) en **supprimant les poids négatifs** sans changer les plus courts chemins. (1) Ajouter un sommet fictif relié à tous par des arcs de poids 0 et lancer **Bellman-Ford** : on obtient un **potentiel** h(v). (2) Nouveaux poids **w′(u, v) = w(u, v) + h(u) − h(v) ≥ 0** (inégalité triangulaire sur h) ; tout chemin de u à v est modifié de la **même** quantité h(u) − h(v), donc les plus courts chemins restent les mêmes. (3) **Dijkstra** depuis chaque sommet. (4) Corriger : d(u, v) = d′(u, v) − h(u) + h(v).
- Adapté aux graphes **creux** ; lève une erreur s'il y a un cycle absorbant.
- **Sage** : `G.shortest_path_all_pairs(by_weight=True, algorithm="Floyd-Warshall-Cython" | "Johnson_Boost")`.

```python
def floyd_warshall(G):
    """Floyd-Warshall (cité slides 15 et 137) : programmation dynamique, O(n³).
    d_k(i,j) = meilleur chemin de i à j n'utilisant que les sommets intermédiaires {1..k}.
    Renvoie (d, cycle_absorbant) avec d[u][v] = distance (inf si inaccessible)."""
    V = list(G.vertex_iterator())
    d = {u: {v: (0 if u == v else inf) for v in V} for u in V}
    for u, v, *_ in G.edge_iterator():
        d[u][v] = min(d[u][v], poids(G, u, v))
        if not G.is_directed():
            d[v][u] = min(d[v][u], poids(G, u, v))
    for k in V:                            # sommet intermédiaire autorisé
        for i in V:
            for j in V:
                if d[i][k] + d[k][j] < d[i][j]:
                    d[i][j] = d[i][k] + d[k][j]
    return d, any(d[v][v] < 0 for v in V)


def johnson(G):
    """Johnson (cité slides 15 et 137) : toutes paires avec poids négatifs, sans cycle absorbant.
    1) Bellman-Ford depuis un sommet fictif relié à tous par des arcs de poids 0 -> potentiel h ;
    2) nouveaux poids w'(u,v) = w(u,v) + h(u) - h(v) >= 0 ; 3) Dijkstra depuis chaque sommet ;
    4) on corrige : d(u,v) = d'(u,v) - h(u) + h(v).  Renvoie (dist, pred)."""
    D = G if G.is_directed() else G.to_directed()
    h = {v: 0 for v in D.vertex_iterator()}           # = distances depuis le sommet fictif
    for _ in range(D.order() + 1):
        changement = False
        for u, v, *_ in D.edge_iterator():
            if h[u] + poids(D, u, v) < h[v]:
                h[v] = h[u] + poids(D, u, v)
                changement = True
        if not changement:
            break
    else:
        raise ValueError("cycle absorbant : Johnson est inapplicable")
    nouveau_poids = lambda u, v: poids(D, u, v) + h[u] - h[v]
    dist, pred = {}, {}
    for u in D.vertex_iterator():
        L, P = dijkstra(D, u, poids_fn=nouveau_poids)
        dist[u] = {v: (L[v] - h[u] + h[v] if L[v] < inf else inf) for v in L}
        pred[u] = P
    return dist, pred
```

### 4.2.5 A\* (cité slides 15, 109, 137)

- **Problème** : plus court chemin d'**un** sommet s à **un** sommet t quand on dispose d'une **heuristique** h(v) qui estime la distance de v à t (GPS : distance à vol d'oiseau ; jeux vidéo : déplacement des PNJ sur une carte).
- **Idée** : c'est Dijkstra, mais on extrait du tas le sommet de plus petit **g(v) + h(v)** (distance déjà parcourue + estimation restante) au lieu de g(v) seul : on explore **vers la cible**.
- **Condition** : h doit être **admissible** (h(v) ≤ vraie distance de v à t) ; alors le chemin trouvé est optimal. Avec h = 0, on retrouve Dijkstra.
- **Sage** : pas de méthode native à ma connaissance ⚠️ (NetworkX : `nx.astar_path`).

```python
def a_etoile(G, s, t, h):
    """A* (cité slides 15 et 137) : Dijkstra guidé par une heuristique h(v) <= distance(v, t)
    (heuristique admissible, ex. distance à vol d'oiseau). On extrait du tas le sommet de plus
    petit g(v) + h(v). Avec h = 0 on retrouve Dijkstra. Renvoie (distance, chemin)."""
    g, Pred = {s: 0}, {s: None}
    tas, ordre = [(h(s), 0, s)], count(1)
    while tas:
        f, _, u = heappop(tas)
        if f > g[u] + h(u):
            continue                       # entrée périmée
        if u == t:
            return g[t], reconstruire_chemin(Pred, s, t)
        for v in _succ(G, u):
            nouveau = g[u] + poids(G, u, v)
            if nouveau < g.get(v, inf):
                g[v], Pred[v] = nouveau, u
                heappush(tas, (nouveau + h(v), next(ordre), v))
    return inf, None
```

🧪 **Exemple** : grille 5 × 5, heuristique de Manhattan (admissible).

```python
# A* sur une grille 5x5 sans obstacle : h = distance de Manhattan (admissible)
G = Graph()
n = 5
for i in range(n):
    for j in range(n):
        if i + 1 < n: G.add_edge((i, j), (i + 1, j), 1)
        if j + 1 < n: G.add_edge((i, j), (i, j + 1), 1)
cible = (4, 4)
h = lambda v: abs(v[0] - cible[0]) + abs(v[1] - cible[1])
distance, chemin = a_etoile(G, (0, 0), cible, h)
print(distance, len(chemin))
```

Sortie obtenue :

```text
8 9
```

---

## 4.3 Eulérien et voyageur de commerce

### 4.3.1 Cycle eulérien : Hierholzer et Fleury (slide 16)

- **Problème** : passer par **toutes les arêtes exactement une fois** et revenir au départ.
- **Théorème d'Euler** : possible **ssi tous les degrés sont pairs** (dans une même composante connexe).
- **Hierholzer — linéaire.** *Idée* : partir d'un sommet et avancer en **effaçant les arêtes** parcourues jusqu'à être bloqué ; comme tous les degrés sont pairs, on est alors revenu au point de départ (c'est un sous-cycle). On **dépile** le circuit ; dès qu'un sommet dépilé a encore des arêtes, on lance un nouveau sous-cycle depuis lui, qu'on **recoud** dans le circuit.
- **Fleury — O(m²).** *Idée* : à chaque pas, on prend une arête non encore utilisée **en évitant un pont** (une arête dont la suppression déconnecterait les arêtes restantes) **sauf s'il n'y a pas d'autre choix**.
- **Sage** : `G.eulerian_circuit(return_vertices=True)`, `G.is_eulerian()`.

```python
def est_eulerien(G):
    """Théorème d'Euler (slide 16) : cycle eulérien <=> tous les degrés sont pairs
    (et les arêtes sont dans une même composante connexe)."""
    actifs = [v for v in G if G.degree(v) > 0]
    return (all(G.degree(v) % 2 == 0 for v in G)
            and len(composantes_connexes(G.subgraph(actifs))) <= 1)


def hierholzer(G, depart=None):
    """Algorithme de Hierholzer, linéaire (cité slide 16) : on avance en effaçant les arêtes
    jusqu'à être bloqué (on est alors revenu au départ), puis on dépile en recousant les sous-cycles.
    Renvoie le cycle eulérien sous forme de liste de sommets."""
    if any(G.degree(v) % 2 for v in G):
        raise ValueError("un sommet de degré impair : pas de cycle eulérien")
    reste = {v: set(G.neighbors(v)) for v in G}       # arêtes non encore utilisées
    if depart is None:
        depart = next((v for v in G if reste[v]), None)
        if depart is None:
            return []                                  # aucun arête
    pile, circuit = [depart], []
    while pile:
        u = pile[-1]
        if reste[u]:
            v = reste[u].pop()
            reste[v].discard(u)
            pile.append(v)
        else:
            circuit.append(pile.pop())
    if len(circuit) != G.size() + 1:
        raise ValueError("les arêtes ne sont pas toutes connectées entre elles")
    return circuit


def fleury(G, depart=None):
    """Algorithme de Fleury (cité slide 16), O(m²) : on efface les arêtes au fur et à mesure
    en évitant de prendre un PONT sauf s'il n'y a pas d'autre choix."""
    if any(G.degree(v) % 2 for v in G):
        raise ValueError("un sommet de degré impair : pas de cycle eulérien")
    H = G.copy()
    u = depart if depart is not None else next(v for v in H if H.degree(v) > 0)
    circuit = [u]
    while H.size() > 0:
        voisins = H.neighbors(u)
        if not voisins:
            raise ValueError("graphe non connexe")
        choix = voisins[0]
        if len(voisins) > 1:
            for v in voisins:
                H.delete_edge(u, v)
                est_pont = v not in set(bfs(H, u))     # v n'est plus joignable : (u,v) était un pont
                H.add_edge(u, v)
                if not est_pont:
                    choix = v
                    break
        H.delete_edge(u, choix)
        circuit.append(choix)
        u = choix
    return circuit
```

🧪 **Exemple** : K₅ (tous les degrés valent 4) possède un cycle eulérien de 10 arêtes.

```python
# K5 : tous les degrés valent 4 (pairs) -> cycle eulérien de 10 arêtes
K5 = Graph()
K5.add_edges([(i, j) for i in range(5) for j in range(i + 1, 5)])
c = hierholzer(K5)
print(len(c) - 1, c[0] == c[-1], len(fleury(K5)) - 1)
```

Sortie obtenue :

```text
10 True 10
```

### 4.3.2 Voyageur de commerce : 2-approximation (slide 145)

- **Problème** : tournée passant **une fois par chaque sommet** avec une distance totale minimale (NP-difficile), dans un graphe **complet** dont les distances vérifient l'**inégalité triangulaire**.
- **Idée** : (1) calculer un **ACM** T ; (2) faire un **parcours en profondeur** de T ; (3) lister les sommets dans l'ordre de **première visite** et revenir au départ (on « raccourcit » les repassages, ce que permet l'inégalité triangulaire). *Garantie* : poids(ACM) ≤ longueur de la tournée optimale (retirer une arête de la tournée optimale donne un arbre couvrant) ; le tour complet de l'arbre mesure 2 × poids(ACM) ; les raccourcis ne l'allongent pas ⇒ tournée ≤ **2 × optimum**.
- **Pièges** : sans inégalité triangulaire, aucune garantie ; ce n'est **pas** la solution exacte.
- **Sage** : `G.traveling_salesman_problem()` calcule la solution **exacte** ⚠️.

```python
def tsp_approx_2(G, s=None):
    """Voyageur de commerce : 2-approximation (slide 145). G = graphe complet pondéré dont les
    distances respectent l'inégalité triangulaire. ACM (Prim) puis parcours en profondeur de l'arbre :
    l'ordre de première visite donne la tournée. Renvoie (tournée fermée, coût)."""
    if s is None:
        s = next(iter(G))
    T = Graph()
    T.add_vertices(list(G.vertex_iterator()))
    T.add_edges(prim(G, s))
    ordre = dfs(T, s)
    tournee = ordre + [s]
    cout = sum(poids(G, a, b) for a, b in zip(tournee, tournee[1:]))
    return tournee, cout
```

### 4.3.3 Postier chinois (slide 17) — *expliqué seulement*

Passer par **toutes les arêtes au moins une fois** en minimisant la distance. **Polynomial.** Si le graphe est eulérien, un cycle eulérien est la solution. Sinon, on **double** certaines arêtes pour rendre tous les degrés pairs (en choisissant un couplage de poids minimal entre les sommets de degré impair, calculé avec des plus courts chemins), puis on cherche un cycle eulérien du graphe obtenu. *Non codé : le cours ne détaille pas l'algorithme.*

---

## 4.4 Arbres couvrants minimaux

**Problème** (slides 144-149) : relier tous les sommets d'un graphe valué connexe en **minimisant le poids total**. Le résultat est forcément un **arbre** (un cycle contiendrait une arête superflue) : l'**ACM**. Applications : câblage réseau, réseau ferroviaire ou électrique, single-linkage clustering, approximation du voyageur de commerce.

**Pourquoi un glouton suffit** (théorème du cycle, slide 160) : l'arête de poids maximal d'un cycle n'appartient à aucun ACM. Donc on peut toujours « garder la meilleure » sans regret.

### 4.4.1 Kruskal (slides 151-154)

- **Idée** : algorithme glouton **sur les arêtes**.
- **Étapes** : F = ∅ ; **trier E par poids croissant** ; pour chaque arête e dans cet ordre, tant que \|F\| < \|V\|−1 : si **F ∪ {e} ne forme pas de cycle**, ajouter e à F.
- **Test « pas de cycle »** : par **Union-Find** (structure de classes d'équivalence) : e = (u, v) ne ferme pas de cycle ssi u et v sont dans des classes **différentes** ; on **fusionne** alors les deux classes. Ce test devient négligeable devant le tri.
- **Complexité** : **O(\|E\| log \|E\|)** (le tri) ; adapté aux graphes **creux** (slide 161).
- **Pièges** : en cas d'ex-æquo, **plusieurs ACM** sont possibles (slides 152-154 : trois choix, même poids 40). Sur un graphe **non connexe**, Kruskal calcule une **forêt couvrante minimale**. Toutes les arêtes doivent avoir un **poids** (une étiquette) : sans étiquette, le tri échoue.
- **Sage** : `G.min_spanning_tree(algorithm="Kruskal")`.

```python
def kruskal(G):
    """Kruskal (slide 151) : on trie les arêtes par poids croissant et on garde celles qui
    ne ferment pas de cycle ; Union-Find = DisjointSet de Sage. O(|E| log |E|).
    Renvoie la liste des arêtes (u, v, poids) d'une forêt couvrante minimale."""
    composantes = DisjointSet(list(G.vertex_iterator()))
    F = []
    for u, v, w in sorted(G.edge_iterator(), key=lambda e: e[2]):
        if composantes.find(u) != composantes.find(v):    # F ∪ {e} sans cycle
            composantes.union(u, v)
            F.append((u, v, w))
            if len(F) == G.order() - 1:
                break
    return F
```

### 4.4.2 Prim (slides 156-157)

- **Idée** : algorithme glouton **sur les sommets**, de type « marquage » : on **fait grossir un arbre** à partir de s.
- **Étapes** : S = {s}, F = ∅ ; tant que \|S\| < \|V\| : prendre l'**arête (u, v) de poids minimal avec u ∈ S et v ∉ S**, ajouter v à S et (u, v) à F.
- **Implémentation** : un **tas binaire** contient les arêtes sortantes de S ; on extrait la plus légère et on ignore celles dont l'extrémité est déjà dans S.
- **Complexité** : **O((\|E\|+\|V\|) log \|V\|)**. La slide 161 le dit adapté aux graphes denses.
- **Lien avec Dijkstra (slide 162)** : *Prim = Dijkstra avec un critère local* : Dijkstra trie par **distance totale depuis s** (L(y) + p), Prim par le **poids de l'arête** seule.
- **Pièges** : calcule l'ACM de la **composante connexe de s** seulement. Fonction écrite pour un graphe **non orienté**.
- **Sage** : `G.min_spanning_tree(algorithm="Prim_Boost", starting_vertex=s)` ⚠️.

```python
def prim(G, s=None):
    """Prim (slide 156) : on fait grossir un arbre S depuis s en ajoutant toujours l'arête de
    poids minimal qui sort de S (tas binaire). O((|E|+|V|) log |V|).
    Renvoie les arêtes (u, v, poids) de l'ACM de la composante connexe de s."""
    if s is None:
        s = next(iter(G))
    S, F = {s}, []
    tas, ordre = [], count()

    def ajouter_arretes(u):
        for v in G.neighbors(u):
            if v not in S:
                heappush(tas, (poids(G, u, v), next(ordre), u, v))

    ajouter_arretes(s)
    while tas and len(S) < G.order():
        w, _, u, v = heappop(tas)
        if v in S:
            continue                                       # arête devenue interne
        S.add(v)
        F.append((u, v, w))
        ajouter_arretes(v)
    return F
```

🧪 **Exemple (slide 152)** : poids de l'ACM = 5 + 5 + 6 + 7 + 8 + 9 = **40**, avec Kruskal comme avec Prim.

```python
# Slide 152 : poids de l'ACM = 40
G = Graph()
G.add_edges([("A","B",7),("A","D",5),("B","C",8),("B","D",9),("B","E",8),("C","E",5),
             ("D","E",15),("D","F",6),("E","F",8),("E","G",9),("F","G",11)])
print(sum(w for _, _, w in kruskal(G)), sum(w for _, _, w in prim(G, "A")))
print(len(kruskal(G)), "arêtes = |V| - 1 =", G.order() - 1)
```

Sortie obtenue :

```text
40 40
6 arêtes = |V| - 1 = 6
```

### 4.4.3 Single-linkage clustering (slide 145)

- **Problème** : regrouper des données en **k clusters**.
- **Idée** : construire le **graphe complet** (sommet = donnée, arête = distance), calculer l'**ACM**, puis **supprimer les k−1 arêtes de plus gros poids** : il reste k composantes connexes = k clusters. (Les k−1 plus longues arêtes de l'ACM sont les « ponts » les plus larges entre groupes.)

```python
def single_linkage(G, k):
    """Clustering « single-linkage » (slide 145) : ACM du graphe complet des distances,
    puis on supprime les k-1 arêtes de plus gros poids -> k clusters (listes de sommets)."""
    F = sorted(kruskal(G), key=lambda e: e[2])
    gardees = F[:max(0, len(F) - (k - 1))]
    H = Graph()
    H.add_vertices(list(G.vertex_iterator()))
    H.add_edges(gardees)
    return composantes_connexes(H)
```

---

## 4.5 Flots et coupes

**Problème** (slides 165-166) : faire passer le **maximum de « quelque chose »** (eau, véhicules, données) de la source s au puits p d'un **réseau de transport** dont les arcs ont une **capacité**. Applications : réseaux hydrauliques/électriques, trafic internet, affectation (couplage), **segmentation d'image** (la coupe minimale sépare l'objet du fond).

### 4.5.1 Ford-Fulkerson et Edmonds-Karp (slides 174-181)

- **Idée** : partir d'un **flot compatible** (le flot nul), puis l'**améliorer tant qu'on peut** le long de **chaînes augmentantes**.
- **Chaîne augmentante (slide 175)** : chaîne **non orientée** de s à p dont les arcs **directs** ont f < c (de la place) et les arcs **indirects** (parcourus à contre-sens) ont f > 0 (on peut « reprendre » du flot). On augmente de **m = min des écarts c−f (directs) et des f (indirects)**.
- **Recherche par marquage (slide 178)** : on part de s ; pour chaque arc (v, u) avec u non marqué et **f < c**, on marque u (`pred(u) = v`) ; pour chaque arc (u, v) avec u non marqué et **f > 0**, on marque u aussi ; on s'arrête quand p est marqué ou qu'il n'y a plus de sommet à explorer (**plus de chaîne augmentante ⇒ flot maximal**).
- **Graphe d'écart (slide 179-180)** : même chose vue autrement. Chaque arc (u, v) donne un arc (u, v) de capacité **c − f** (s'il reste de la place) et un arc (v, u) de capacité **f** (s'il y a du flot à reprendre). Une chaîne augmentante est un **simple chemin de s à p dans le graphe d'écart**.
- **Complexité (slide 181)** :
  - **Ford-Fulkerson classique** (chaîne quelconque) : chaque itération gagne ≥ 1, donc ≤ f_max itérations, chacune en O(\|V\|+\|E\|) : **O(f_max · (\|E\|+\|V\|))** — *pseudo-polynomial*. **Piège** : sur le réseau à deux arcs de capacité 100 et un arc central de capacité 1, si on a « pas de chance » on alterne S→A→B→P et S→B→A→P et on met **200 itérations** pour un gain de 1 chacune.
  - **Edmonds-Karp (1972)** : choisir la **plus courte** chaîne augmentante (par **BFS**) ⇒ **O(\|V\|·\|E\|²)**, **indépendant de f_max**. Le pseudo-code ne change pas, seul le choix de la chaîne.
- **Sage** : `G.flow(s, p, use_edge_labels=True)` ⚠️.

```python
def chaine_augmentante(G, f, s, p, plus_courte=True):
    """Recherche d'une chaîne augmentante (slide 178) par marquage depuis s.
    f = dict {(u, v): flot}. Arc direct (v,u) utilisable si f < c ; arc indirect (u,v) parcouru
    à l'envers utilisable si f > 0. plus_courte=True : file (BFS) -> Edmonds-Karp.
    Renvoie None, ou la liste [(arc, sens)] de s à p avec sens = +1 (direct) ou -1 (indirect)."""
    pred = {s: None}
    ouverts = deque([s])
    while ouverts and p not in pred:
        v = ouverts.popleft() if plus_courte else ouverts.pop()
        for u in G.neighbors_out(v):                       # arc direct (v, u)
            if u not in pred and f[(v, u)] < poids(G, v, u):
                pred[u] = (v, +1)
                ouverts.append(u)
        for u in G.neighbors_in(v):                        # arc indirect (u, v)
            if u not in pred and f[(u, v)] > 0:
                pred[u] = (v, -1)
                ouverts.append(u)
    if p not in pred:
        return None
    chaine, x = [], p
    while pred[x] is not None:
        v, sens = pred[x]
        chaine.append(((v, x) if sens == +1 else (x, v), sens))
        x = v
    return chaine[::-1]


def ford_fulkerson(G, s, p, plus_courte=True):
    """Flot maximal de s à p (slides 174-181). G : DiGraph dont les étiquettes sont les capacités.
    plus_courte=False : Ford-Fulkerson classique, O(f_max·|E|) ; True : Edmonds-Karp, O(|V|·|E|²).
    Renvoie (valeur, f) avec f = dict {(u, v): flot}."""
    f = {(u, v): 0 for u, v, *_ in G.edge_iterator()}      # on part du flot nul
    while True:
        chaine = chaine_augmentante(G, f, s, p, plus_courte)
        if chaine is None:
            break
        m = min(poids(G, *arc) - f[arc] if sens == +1 else f[arc] for arc, sens in chaine)
        for arc, sens in chaine:
            f[arc] += m * sens                             # +m sur direct, -m sur indirect
    valeur = (sum(f[(s, v)] for v in G.neighbors_out(s))
              - sum(f[(u, s)] for u in G.neighbors_in(s)))
    return valeur, f


def graphe_ecart(G, f):
    """Graphe d'écart (slide 179) : (u,v) de capacité c-f si c != f, (v,u) de capacité f si f != 0.
    (On suppose qu'il n'y a pas d'arcs opposés dans G.)"""
    E = DiGraph()
    E.add_vertices(list(G.vertex_iterator()))
    for u, v, c in G.edge_iterator():
        if c != f[(u, v)]:
            E.add_edge(u, v, c - f[(u, v)])
        if f[(u, v)] != 0:
            E.add_edge(v, u, f[(u, v)])
    return E
```

### 4.5.2 Coupe minimale (slides 183-184)

- **Définition** : une coupe est une partition V = Y ∪ Z avec s ∈ Y et p ∈ Z ; sa capacité est la somme des capacités des arcs allant **de Y vers Z**.
- **Théorème (Ford-Fulkerson)** : **flot maximal = capacité de la coupe minimale**.
- **Comment la lire** : quand l'algorithme s'arrête, **Y = sommets atteignables depuis s dans le graphe d'écart**, Z = le reste. Les arcs de Y vers Z sont **saturés** (sinon on avancerait dans le graphe d'écart), ceux de Z vers Y ont un flot **nul** ; la valeur du flot est donc la capacité de (Y, Z) : le **goulot d'étranglement** (« où se trouve la saturation », slide 18).
- **Sage** : `G.edge_cut(s, p, use_edge_labels=True)` ⚠️.

```python
def coupe_minimale(G, s, p, f):
    """Coupe minimale associée à un flot maximal f (slide 184) :
    Y = sommets atteignables depuis s dans le graphe d'écart, Z = le reste.
    Renvoie (Y, Z, capacité) ; capacité = valeur du flot (théorème flot max = coupe min)."""
    Y, file = {s}, deque([s])
    while file:
        v = file.popleft()
        for u in G.neighbors_out(v):
            if u not in Y and f[(v, u)] < poids(G, v, u):
                Y.add(u)
                file.append(u)
        for u in G.neighbors_in(v):
            if u not in Y and f[(u, v)] > 0:
                Y.add(u)
                file.append(u)
    Z = set(G.vertex_iterator()) - Y
    capacite = sum(poids(G, u, v) for u, v, *_ in G.edge_iterator() if u in Y and v in Z)
    return Y, Z, capacite


def verifier_flot(G, f, s, p):
    """Flot compatible (0 <= f <= c) et conservation en tout sommet autre que s et p (slide 170)."""
    if any(not (0 <= f[(u, v)] <= poids(G, u, v)) for (u, v) in f):
        return False
    for v in G.vertex_iterator():
        if v != s and v != p:
            entrant = sum(f[(u, v)] for u in G.neighbors_in(v))
            sortant = sum(f[(v, u)] for u in G.neighbors_out(v))
            if entrant != sortant:
                return False
    return True
```

🧪 **Exemple (slides 176 et 183)** : flot maximal **19**, coupe minimale de capacité 19, et Ford-Fulkerson classique (chaîne quelconque) donne bien la même valeur.

```python
# Slide 176 : flot maximal = 19
G = DiGraph()
G.add_edges([("S","A",10),("S","C",10),("A","B",4),("A","C",2),("A","D",8),
             ("C","D",9),("D","B",6),("B","P",10),("D","P",10)])
valeur, f = ford_fulkerson(G, "S", "P")            # Edmonds-Karp
print(valeur, verifier_flot(G, f, "S", "P"))
Y, Z, capacite = coupe_minimale(G, "S", "P", f)
print(sorted(Y), sorted(Z), capacite)              # flot max = coupe min
print(ford_fulkerson(G, "S", "P", plus_courte=False)[0])
```

Sortie obtenue :

```text
19 True
['C', 'S'] ['A', 'B', 'D', 'P'] 19
19
```

---

## 4.6 Couplages, couvertures, mariages stables

### 4.6.1 Couplage biparti par réduction au flot maximal (slides 186-190)

- **Problème** : dans un graphe biparti G = (U ∪ W, E), trouver un **couplage maximum** (affecter des tâches à des machines, des candidats à des postes…).
- **Idée** : **se ramener à un flot** (slide 188). On ajoute une source s reliée à chaque sommet de U (capacité 1), un puits p relié depuis chaque sommet de W (capacité 1), et on oriente chaque arête de U vers W (capacité 1).
- **Théorème (slide 189)** : **valeur du flot maximal = taille du couplage maximum**. Chaque unité de flot emprunte un sommet de U et un de W une seule fois : c'est un couplage. Les arêtes portant du flot 1 forment le couplage.
- **Complexité** : au plus min(\|U\|, \|W\|) itérations de O(\|V\|+\|E\|) : **O(min(\|U\|,\|W\|)·(\|V\|+\|E\|))**.
- **Sage** : `G.matching()` ; `G.bipartite_sets()` pour obtenir (U, W).

```python
def couplage_biparti_flot(G, U=None, W=None):
    """Couplage maximum d'un graphe biparti par réduction au flot maximal (slides 188-189) :
    source -> U (cap. 1), arêtes U -> W (cap. 1), W -> puits (cap. 1).
    Renvoie l'ensemble des couples (u, w) du couplage."""
    if U is None:
        U, W = G.bipartite_sets()
    U, W = set(U), set(W)
    s, p = ("source*",), ("puits*",)                       # sommets fictifs
    R = DiGraph()
    R.add_vertices(list(G.vertex_iterator()) + [s, p])
    for u in U:
        R.add_edge(s, u, 1)
    for w in W:
        R.add_edge(w, p, 1)
    for a, b, *_ in G.edge_iterator():
        if a in U and b in W:
            R.add_edge(a, b, 1)
        elif b in U and a in W:
            R.add_edge(b, a, 1)
    _, f = ford_fulkerson(R, s, p)
    return {(u, w) for (u, w), x in f.items() if x == 1 and u in U and w in W}
```

### 4.6.2 Hopcroft-Karp (cité slide 189)

- **Idée** : améliorer la méthode précédente en augmentant **plusieurs chemins à la fois**. À chaque **phase** : un **BFS** étiquette les sommets par niveaux à partir des sommets libres de U ; puis des **DFS** trouvent un **ensemble maximal de chemins augmentants les plus courts, disjoints**, qu'on applique tous. On montre qu'il y a au plus O(√\|V\|) phases.
- **Complexité** : **O(√\|V\| · \|E\|)** — algorithme standard du couplage biparti.

```python
def hopcroft_karp(G, U=None, W=None):
    """Hopcroft-Karp (cité slide 189), O(√|V|·|E|) : à chaque phase, un BFS construit les niveaux
    à partir des sommets libres de U, puis des DFS trouvent un maximum de chemins augmentants
    (les plus courts) disjoints. Renvoie l'ensemble des couples (u, w)."""
    if U is None:
        U, W = G.bipartite_sets()
    U = list(U)
    paire_U = {u: None for u in U}
    paire_W = {w: None for w in W}

    def niveaux():
        dist, file, dist_libre = {}, deque(), inf
        for u in U:
            if paire_U[u] is None:
                dist[u] = 0
                file.append(u)
        while file:
            u = file.popleft()
            if dist[u] + 1 > dist_libre:
                break
            for w in G.neighbors(u):
                x = paire_W[w]
                if x is None:
                    dist_libre = min(dist_libre, dist[u] + 1)
                elif x not in dist:
                    dist[x] = dist[u] + 1
                    file.append(x)
        return dist, dist_libre

    def augmenter(u, dist, dist_libre):
        for w in G.neighbors(u):
            x = paire_W[w]
            if ((x is None and dist[u] + 1 == dist_libre)
                    or (x is not None and dist.get(x) == dist[u] + 1
                        and augmenter(x, dist, dist_libre))):
                paire_U[u], paire_W[w] = w, u
                return True
        dist[u] = inf                                      # impasse : on n'y repasse plus
        return False

    while True:
        dist, dist_libre = niveaux()
        if dist_libre == inf:
            break                                          # plus de chemin augmentant
        for u in U:
            if paire_U[u] is None:
                augmenter(u, dist, dist_libre)
    return {(u, w) for u, w in paire_U.items() if w is not None}
```

### 4.6.3 Couplage dans un graphe quelconque : Edmonds (slide 19)

- **Problème** : couplage maximum dans un graphe **non biparti** (polynomial).
- **Idée (fleurs et pétales)** : on cherche des **chemins augmentants** (alternant arêtes hors du couplage / dans le couplage, entre deux sommets libres) ; un **cycle impair** rencontré (une **fleur**) peut empêcher de les voir : on le **contracte** en un seul sommet, on cherche dans le graphe contracté, puis on **déplie**. Un couplage est maximum ssi il n'existe plus de chemin augmentant *(théorème de Berge, complément)*.
- **Choix** : l'algorithme est **appelé via Sage** (il est implémenté, via NetworkX) plutôt que recodé.
- **Sage** : `G.matching(algorithm="Edmonds")`.

```python
def couplage_maximum_edmonds(G):
    """Couplage maximum d'un graphe QUELCONQUE : algorithme d'Edmonds (fleurs et pétales),
    cité slide 19. Pas recodé ici : Sage l'implémente (algorithm='Edmonds', via NetworkX)."""
    return {frozenset((u, v)) for u, v, *_ in G.matching(value_only=False, algorithm="Edmonds")}
```

### 4.6.4 Mariages stables : Gale-Shapley (slide 19)

- **Problème** : n « proposants » et n « receveurs » ont chacun une **liste de préférences** ; trouver un couplage **stable** (aucune paire ne préfère se mettre ensemble plutôt que de rester avec son partenaire). Utilisé pour **Admission Post-Bac**.
- **Idée** : tant qu'un proposant est libre, il se déclare à son **receveur préféré parmi ceux non encore essayés**. Un receveur **garde le meilleur prétendant** reçu jusqu'ici et refuse les autres (le prétendant écarté redevient libre). Chaque proposant n'essaie chaque receveur qu'une fois ⇒ **O(n²)** propositions et terminaison garantie. *(Complément : le résultat est stable et optimal pour le camp qui propose.)*
- **Exemple** : voir 🧪 ci-dessous.

```python
def gale_shapley(pref_proposants, pref_receveurs):
    """Mariages stables, Gale-Shapley (cité slide 19, utilisé par Admission Post-Bac).
    Chaque proposant se déclare au receveur préféré non encore essayé ; un receveur garde
    le meilleur prétendant. pref_* : dict {personne: liste ordonnée de l'autre camp}.
    Renvoie {proposant: receveur} (stable, optimal pour les proposants)."""
    rang = {r: {p: i for i, p in enumerate(prefs)} for r, prefs in pref_receveurs.items()}
    libres = deque(pref_proposants)
    suivant = {p: 0 for p in pref_proposants}              # prochain choix de chaque proposant
    fiance = {}                                            # receveur -> proposant retenu
    while libres:
        p = libres.popleft()
        r = pref_proposants[p][suivant[p]]
        suivant[p] += 1
        if r not in fiance:
            fiance[r] = p
        elif rang[r][p] < rang[r][fiance[r]]:              # r préfère p à son prétendant actuel
            libres.append(fiance[r])
            fiance[r] = p
        else:
            libres.append(p)
    return {p: r for r, p in fiance.items()}
```

### 4.6.5 Couverture par arêtes (slide 20)

- **Problème** : choisir un **minimum d'arêtes** telles que **chaque sommet** soit incident à au moins une arête choisie. **Polynomial** (alors que la couverture par sommets est NP-complète).
- **Algorithme (slide 20)** : commencer par un **couplage**, puis **compléter** glouton, une arête quelconque par sommet non couvert.
- **Piège** : ⚠️ la slide écrit « couplage **maximal** » ; pour obtenir un **minimum**, il faut partir d'un couplage de **cardinal maximum** (donc Edmonds). Taille obtenue = **\|V\| − \|couplage max\|** (théorème de Gallai). Impossible s'il y a un **sommet isolé** : ma fonction lève une erreur.

```python
def couverture_aretes(G, couplage=None):
    """Couverture par arêtes minimale (slide 20) : on part d'un couplage MAXIMUM, puis on
    complète par une arête quelconque pour chaque sommet non couvert.
    Taille obtenue = |V| - |couplage| (théorème de Gallai). Renvoie un ensemble d'arêtes."""
    if any(G.degree(v) == 0 for v in G):
        raise ValueError("sommet isolé : aucune couverture par arêtes n'existe")
    if couplage is None:
        couplage = [(u, v) for u, v, *_ in G.matching(value_only=False)]
    C = {frozenset(e) for e in couplage}
    couverts = {x for e in C for x in e}
    for v in G.vertex_iterator():
        if v not in couverts:
            u = G.neighbors(v)[0]
            C.add(frozenset((u, v)))
            couverts.update((u, v))
    return C
```

🧪 **Exemples** : couplage parfait de la slide 190 (par flot, par Hopcroft-Karp) et mariages stables.

```python
# Slide 186 : couplage parfait dans un graphe biparti
G = Graph()
G.add_edges([("u1","w1"),("u1","w2"),("u2","w2"),("u2","w3"),("u3","w2")])
U, W = {"u1","u2","u3"}, {"w1","w2","w3"}
print(sorted(couplage_biparti_flot(G, U, W)))
print(len(hopcroft_karp(G, U, W)))
# Mariages stables (Gale-Shapley)
hommes  = {"A": ["x","y","z"], "B": ["y","x","z"], "C": ["x","y","z"]}
femmes  = {"x": ["B","A","C"], "y": ["A","B","C"], "z": ["A","B","C"]}
print(sorted(gale_shapley(hommes, femmes).items()))
```

Sortie obtenue :

```text
[('u1', 'w1'), ('u2', 'w3'), ('u3', 'w2')]
3
[('A', 'x'), ('B', 'y'), ('C', 'z')]
```

---

## 4.7 Cliques et coloriage

### 4.7.1 Bron-Kerbosch : cliques maximales (cité slide 228)

- **Problème** : lister **toutes les cliques maximales** (non extensibles) ; la plus grande donne **ω(G)**, borne inférieure de χ(G). Décider s'il existe une clique de taille ≥ k est **NP-complet**, et lister toutes les cliques est **EXP** (slide 22).
- **Idée (récursion avec trois ensembles)** : **R** = clique en construction, **P** = candidats pouvant encore l'étendre (voisins de tous les sommets de R), **X** = sommets déjà traités (pour ne pas redonner la même clique). Si P et X sont vides, R est **maximale**. Sinon, pour chaque v candidat : appeler avec R ∪ {v}, P ∩ N(v), X ∩ N(v), puis déplacer v de P vers X. Le **pivot** (sommet u de P ∪ X qui a le plus de voisins dans P) permet de ne tester que P \ N(u) : beaucoup moins d'appels.
- **Sage** : `G.cliques_maximal()`, `G.clique_maximum()`, `G.clique_number()`.

```python
def bron_kerbosch(G):
    """Bron-Kerbosch avec pivot (cité slide 228) : liste de TOUTES les cliques maximales.
    R = clique en construction, P = candidats pour l'étendre, X = sommets déjà traités.
    Si P et X sont vides, R est maximale. Le nombre de cliques peut être exponentiel."""
    voisins = {v: set(G.neighbors(v)) for v in G}
    resultat = []

    def bk(R, P, X):
        if not P and not X:
            resultat.append(R)
            return
        pivot = max(P | X, key=lambda u: len(P & voisins[u]))
        for v in list(P - voisins[pivot]):
            bk(R | {v}, P & voisins[v], X & voisins[v])
            P = P - {v}
            X = X | {v}

    bk(set(), set(voisins), set())
    return resultat


def clique_maximum(G):
    """Une clique de taille maximale ; sa taille est ω(G) (borne inférieure de χ(G))."""
    return max(bron_kerbosch(G), key=len)
```

### 4.7.2 Coloriage : définitions de code et glouton (slides 202, 209)

Un coloriage est un dictionnaire `sommet → couleur ∈ {1, 2, …}`. Il est **propre** si deux voisins n'ont jamais la même couleur.

- **Glouton naïf (slide 209)** : parcourir les sommets dans un **ordre quelconque** et donner à chacun la **plus petite couleur non utilisée par ses voisins déjà coloriés**. **L'ordre change tout** : sur le chemin A-B-C-D, l'ordre A, B, C, D donne 2 couleurs, l'ordre A, D, B, C en donne 3.
- **Borne** : un glouton n'utilise jamais plus de **Δ(G) + 1** couleurs (un sommet a au plus Δ voisins).

```python
def est_coloriage_propre(G, c):
    """c : V -> N est propre si deux sommets voisins n'ont jamais la même couleur (slide 202)."""
    return all(v in c for v in G) and all(c[u] != c[v] for u, v, *_ in G.edge_iterator())


def _plus_petite_couleur(G, v, c):
    interdites = {c[u] for u in G.neighbors(v) if u in c}   # couleurs des voisins déjà coloriés
    k = 1
    while k in interdites:
        k += 1
    return k


def glouton(G, ordre):
    """Glouton naïf (slide 209) : dans l'ordre donné, plus petite couleur libre. Le résultat dépend de l'ordre."""
    c = {}
    for v in ordre:
        c[v] = _plus_petite_couleur(G, v, c)
    return c
```

### 4.7.3 Welsh-Powell (slides 210-215)

- **Idée** : traiter en priorité les sommets de **fort degré** (les plus contraints) : ils réduisent le plus le choix de leurs voisins. C'est le glouton avec **tri statique par degré décroissant**.
- **Étapes** : trier V par degré décroissant v₁…v_n ; pour i = 1..n : `c(v_i) = plus petite couleur ∉ {c(u) : u voisin de v_i déjà colorié}`.
- **Complexité** : tri O(n log n) + à l'étape k, au plus k−1 voisins déjà coloriés : 0+1+…+(n−1) = **O(n²)** (slide 225).
- **Pièges** : **pas optimal** en général ; en cas d'**ex-æquo de degré**, l'ordre choisi change le résultat (slides 213-215) ; garanti seulement ≤ Δ + 1.
- **Sage** : pas de méthode native ⚠️ ; NetworkX `strategy="largest_first"`.

```python
def welsh_powell(G, ordre=None):
    """Welsh-Powell (slide 210) : glouton dans l'ordre de DEGRÉ DÉCROISSANT (tri statique), O(n²).
    `ordre` permet d'imposer un autre ordre (pour reproduire les contre-exemples du cours)."""
    if ordre is None:
        ordre = sorted(G.vertex_iterator(), key=lambda v: -G.degree(v))
    return glouton(G, ordre)
```

### 4.7.4 DSatur (slides 217-223)

- **Limite de Welsh-Powell (slide 217)** : un tri **une fois pour toutes** ignore l'évolution du coloriage ; le sommet le plus contraint à l'étape k n'est pas forcément celui de plus fort degré au départ.
- **Saturation** de v à l'instant t : nombre de **couleurs distinctes** dans son voisinage déjà colorié.
- **Étapes (Brélaz 1979)** : tant qu'il reste des sommets non coloriés : choisir celui de **saturation maximale** (ex-æquo : **plus grand degré**), lui donner la plus petite couleur libre.
- **Complexité** : n étapes × recherche du max O(n) + mises à jour O(m) = **O(n²)** (slide 225).
- **Propriétés** : **optimal sur les graphes bipartites** (il suit les niveaux BFS) et **parfaits** ; pas optimal en général (slide 223 : un graphe construit pour le piéger trouve 4 couleurs) ; résultat ≤ Δ + 1 ; souvent meilleur que Welsh-Powell en pratique.
- **Sage** : pas de méthode native ⚠️ ; NetworkX `strategy="DSATUR"`.

```python
def dsatur(G):
    """DSatur, Brélaz 1979 (slide 218) : on colorie toujours le sommet de SATURATION maximale
    (nombre de couleurs différentes dans son voisinage), à égalité le plus grand degré. O(n²)."""
    c = {}
    non_colories = set(G.vertex_iterator())
    sat = {v: set() for v in non_colories}
    while non_colories:
        v = max(non_colories, key=lambda u: (len(sat[u]), G.degree(u)))
        c[v] = _plus_petite_couleur(G, v, c)
        non_colories.remove(v)
        for u in G.neighbors(v):
            sat[u].add(c[v])                                # la saturation des voisins augmente
    return c
```

🧪 **Exemples (slides 211-212, 214)** : Welsh-Powell dans l'ordre E, B, D, C, A, F, G donne 3 couleurs ; sur le contre-exemple de la slide 214, deux ordres donnent 4 puis 3 couleurs ; DSatur et l'algorithme exact retrouvent χ = 3 = ω.

```python
# Slides 211-212 : Welsh-Powell dans l'ordre E, B, D, C, A, F, G
G = Graph()
G.add_edges([("E","B"),("E","D"),("E","C"),("E","F"),("E","G"),("B","D"),
             ("B","C"),("B","A"),("D","A"),("D","G"),("C","F")])
c = welsh_powell(G, ["E","B","D","C","A","F","G"])
print(sorted(c.items()), est_coloriage_propre(G, c))
print(max(dsatur(G).values()), nombre_chromatique_exact(G)[0], len(clique_maximum(G)))
# Slide 214 : même graphe, deux ordres -> 4 puis 3 couleurs
X = Graph()
X.add_edges([("B","E"),("B","F"),("B","C"),("B","A"),("B","G"),("E","F"),("E","D"),
             ("E","G"),("F","C"),("C","A"),("A","D")])
print(max(welsh_powell(X, list("BEACFDG")).values()), max(welsh_powell(X, list("BEFCADG")).values()))
print(deux_coloriage(G) is None)           # G contient un triangle : pas biparti
```

Sortie obtenue :

```text
[('A', 1), ('B', 2), ('C', 3), ('D', 3), ('E', 1), ('F', 2), ('G', 2)] True
3 3 3
4 3
True
```

### 4.7.5 Cas k = 2 : test de bipartisme (slide 206)

- **Idée** : colorier avec 2 couleurs est **polynomial** : un **BFS** colorie la source en 1, ses voisins en 2, les voisins de ceux-ci en 1… Si une arête relie deux sommets de **même couleur**, le graphe **n'est pas biparti** (il contient un cycle impair).
- **Sage** : `G.is_bipartite()`, `G.bipartite_color()`.

```python
def deux_coloriage(G):
    """Cas k = 2 : polynomial (slide 206). BFS en alternant les couleurs ; renvoie le coloriage
    ou None si une arête relie deux sommets de même couleur (graphe non biparti)."""
    c = {}
    for s in G.vertex_iterator():
        if s in c:
            continue
        c[s] = 1
        file = deque([s])
        while file:
            u = file.popleft()
            for v in G.neighbors(u):
                if v not in c:
                    c[v] = 3 - c[u]
                    file.append(v)
                elif c[v] == c[u]:
                    return None
    return c
```

### 4.7.6 Algorithme exact : backtracking (slide 207)

- **Problème** : décider si G est k-coloriable, **optimal mais exponentiel** (k ≥ 3 est NP-complet) : à réserver aux **petits graphes** ou en dernier recours.
- **Idée** : sommet par sommet (par degré décroissant), essayer chaque couleur ≤ k **compatible** avec les voisins déjà coloriés ; si aucun choix n'est possible, **revenir en arrière** (backtrack) et changer le choix précédent.
- **Calcul de χ** : comme χ ≥ ω, on essaie k = ω, ω+1, … ; le premier k qui marche est χ(G).
- **Sage** : `G.coloring()`, `G.chromatic_number()`.

```python
def coloriage_exact(G, k):
    """Algorithme exact par backtracking (slide 207) : essaie toutes les couleurs <= k
    sommet par sommet (degré décroissant) et revient en arrière sur les impasses.
    Exponentiel. Renvoie un coloriage à <= k couleurs, ou None."""
    ordre = sorted(G.vertex_iterator(), key=lambda v: -G.degree(v))
    c = {}

    def placer(i):
        if i == len(ordre):
            return True
        v = ordre[i]
        interdites = {c[u] for u in G.neighbors(v) if u in c}
        plafond = min(k, max(c.values(), default=0) + 1)   # évite les symétries entre couleurs
        for couleur in range(1, plafond + 1):
            if couleur not in interdites:
                c[v] = couleur
                if placer(i + 1):
                    return True
                del c[v]
        return False

    return dict(c) if placer(0) else None


def nombre_chromatique_exact(G):
    """χ(G) exact : on essaie k = ω(G), ω+1, ... (car χ >= ω). Renvoie (χ, coloriage optimal)."""
    if G.order() == 0:
        return 0, {}
    k = len(clique_maximum(G))
    while True:
        c = coloriage_exact(G, k)
        if c is not None:
            return k, c
        k += 1
```

### 4.7.7 Autres approches (slides 207, 228) — *expliquées seulement*

- **Branch & bound** : exploration d'un arbre de décisions (affecter une couleur à chaque sommet) avec une **borne** (ex. nombre de couleurs déjà utilisées vs meilleure solution connue) qui permet d'**élaguer** les branches inutiles. Exact, exponentiel dans le pire cas.
- **Recuit simulé** : méta-heuristique : on part d'un coloriage, on le modifie au hasard, on **accepte** une dégradation avec une probabilité qui diminue avec une « température » (pour échapper aux minima locaux).
- **Algorithmes génétiques** : on fait évoluer une **population** de coloriages par **sélection**, **croisement** et **mutation**.
- **Algorithmes d'approximation** : garantissent un résultat « pas trop loin » de l'optimum ; mais approcher χ(G) à un facteur constant est lui-même difficile (slide 206).

---

## 4.8 Modélisation par graphe d'états : Nim et cruches (slides 65-71)

- **Idée** : **sommet = configuration**, **arc = coup**. On part d'une **graine** (configuration initiale), on liste les **opérations possibles**, on **engendre le graphe de proche en proche** jusqu'à ne plus créer ni sommet ni arc (slide 66). On **normalise** les configurations équivalentes (ici (a, b) avec a ≥ b : les tas sont indiscernables).
- **Nim / Fan Tan** : le joueur qui retire la **dernière allumette perd**. On remonte le graphe (sans circuit) des **puits vers la source** : une position est **gagnante** s'il existe un coup vers une position **perdante pour l'adversaire**. Ici : on gagne en arrivant à (1, 0) ; le premier joueur joue (3, 1).
- **Cruches** r et s : configuration (a, b) avec 0 ≤ a ≤ r, 0 ≤ b ≤ s ⇒ **(r+1)(s+1)** configurations ; coups : remplir, vider, transvaser. Un **BFS depuis (0, 0)** donne les configurations atteignables, d'où les quantités d'eau précises obtenables.

```python
def graphe_nim(tas, retraits=(1, 2)):
    """Graphe des configurations du jeu de Nim (slides 65-70) : sommet = tuple des tas restants
    (rangé par ordre décroissant, les tas étant indiscernables), arc = un coup possible.
    On engendre le graphe de proche en proche à partir de la configuration initiale."""
    depart = tuple(sorted(tas, reverse=True))
    D = DiGraph()
    D.add_vertex(depart)
    a_traiter = [depart]
    while a_traiter:
        etat = a_traiter.pop()
        for i, n in enumerate(etat):
            for r in retraits:
                if r <= n:
                    nouveau = tuple(sorted(etat[:i] + (n - r,) + etat[i + 1:], reverse=True))
                    if nouveau not in D:
                        D.add_vertex(nouveau)
                        a_traiter.append(nouveau)
                    D.add_edge(etat, nouveau)
    return D


def positions_gagnantes(D):
    """gagnant[e] = True si le joueur qui doit jouer en e gagne à coup sûr (variante : celui qui
    retire la dernière allumette PERD). On remonte le DAG des puits vers la source :
    e est gagnant s'il existe un coup vers une position PERDANTE pour l'adversaire."""
    gagnant = {}
    for e in reversed(D.topological_sort()):               # successeurs traités avant e
        if not any(e):
            gagnant[e] = True                              # l'adversaire vient de prendre la dernière
        else:
            gagnant[e] = any(not gagnant[x] for x in D.neighbors_out(e))
    return gagnant


def graphe_cruches(r, s):
    """Graphe des configurations (a, b) de deux cruches de r et s litres : remplir, vider, transvaser.
    Il y a (r+1)(s+1) configurations (slide 71)."""
    D = DiGraph()
    D.add_vertices([(a, b) for a in range(r + 1) for b in range(s + 1)])
    for a in range(r + 1):
        for b in range(s + 1):
            t = min(a, s - b)                              # quantité transvasée A -> B
            u = min(b, r - a)                              # quantité transvasée B -> A
            for nouveau in [(r, b), (a, s), (0, b), (a, 0), (a - t, b + t), (a + u, b - u)]:
                if nouveau != (a, b):
                    D.add_edge((a, b), nouveau)
    return D


def quantites_atteignables(r, s):
    """Quantités d'eau précises obtenables dans une des cruches, en partant de (0, 0) :
    configurations atteignables par un BFS sur le graphe des états."""
    atteint = set(bfs(graphe_cruches(r, s), (0, 0)))
    return sorted({a for a, b in atteint} | {b for a, b in atteint})
```

🧪 **Exemples (slides 65-71)**

```python
# Jeu de Nim, 2 tas de 3 allumettes, retirer 1 ou 2 (slides 65-70)
D = graphe_nim([3, 3])
print(D.order(), "configurations,", D.size(), "coups")
gagnant = positions_gagnantes(D)
print(gagnant[(3, 3)], [x for x in D.neighbors_out((3, 3)) if not gagnant[x]])
# Cruches de 3 L et 5 L (slide 71)
print(graphe_cruches(3, 5).order(), quantites_atteignables(3, 5))
print(quantites_atteignables(4, 6))        # pgcd = 2 : seulement les quantités paires
```

Sortie obtenue :

```text
10 configurations, 20 coups
True [(3, 1)]
24 [0, 1, 2, 3, 4, 5]
[0, 2, 4, 6]
```

---

## 4.9 Synthèse de révision

### Complexités à connaître

| Algorithme | Complexité | Condition / remarque | Slide |
|---|---|---|---|
| BFS, DFS, composantes connexes | O(\|V\|+\|E\|) | | 83, 87 |
| Tri topologique | O(\|V\|+\|E\|) | graphe sans circuit | 104 |
| Dijkstra (tableau) | O(n²) | poids ≥ 0, graphes denses | 126 |
| Dijkstra (tas) | O((n+m) log n) | poids ≥ 0, graphes creux | 126 |
| Bellman-Ford | O(n·m) | poids quelconques, détecte les cycles absorbants | 131-136 |
| Floyd-Warshall | O(n³) | toutes paires | 137 |
| Johnson | O(n·m + n² log n) | toutes paires, graphes creux | 137 |
| Hierholzer | linéaire | cycle eulérien | 16 |
| Kruskal | O(\|E\| log \|E\|) | graphes creux | 151, 161 |
| Prim | O((\|E\|+\|V\|) log \|V\|) | graphes denses | 156, 161 |
| Ford-Fulkerson | O(f_max·(\|E\|+\|V\|)) | pseudo-polynomial | 181 |
| Edmonds-Karp | O(\|V\|·\|E\|²) | indépendant de f_max | 181 |
| Couplage biparti par flot | O(min(\|U\|,\|W\|)·(\|V\|+\|E\|)) | | 189 |
| Hopcroft-Karp | O(√\|V\|·\|E\|) | | 189 |
| Welsh-Powell | O(\|V\|²) | pas optimal | 210, 225 |
| DSatur | O(\|V\|²) | pas optimal | 218, 225 |
| Coloriage exact, Bron-Kerbosch | exponentiel | | 22, 207 |

### Ce qu'il faut savoir **dérouler à la main**

1. **Dijkstra** : tableau des labels étape par étape (slides 122, 123, 125) : on entoure le minimum non traité, on met à jour **ses voisins seulement**.
2. **Bellman-Ford** : tableau par itération k (slides 132-133) ; s'arrêter quand rien ne change.
3. **BFS / DFS** : file / pile, ordre arbitraire des voisins (slides 84-89).
4. **Kruskal / Prim** : trier les arêtes ; refuser celles qui ferment un cycle ; plusieurs choix possibles en cas d'égalité.
5. **Ford-Fulkerson** : chaîne augmentante, graphe d'écart, lire la **coupe minimale** (slides 176-184).
6. **Welsh-Powell / DSatur** : tableau « sommet / degré / voisins colorés / couleur » (slides 211, 219).
7. **Modéliser** : savoir dire ce qu'est un sommet, ce qu'est une arête (slide 199).

### Coquilles et subtilités repérées dans les slides

| Slide | Ce que dit la slide | À retenir |
|---|---|---|
| 16 | « un graphe admet un cycle eulérien ssi tous ses sommets sont de degré pair » | Il faut **en plus** que les arêtes soient dans une **même composante connexe** |
| 19 | « couplage **maximal** » (algorithme d'Edmonds) | Il s'agit d'un couplage de **cardinal maximum** |
| 20 | « commencer par un couplage **maximal**, compléter en glouton » | Pour une couverture **minimale**, partir d'un couplage de **cardinal maximum** (Gallai) |
| 62 | `G.degree_histogram('d')` | La méthode **ne prend pas d'argument** de sommet |
| 103 | tri topologique défini par « arc de s à t ⇒ s > t » | Convention inversée : **l'ordre croissant = ordre de dépilement** du DFS ; l'ordre « sources d'abord » est son inverse |
| 104 | « Ajouter s à F » dans la boucle sur les voisins | À mettre **après** la boucle (une seule fois par sommet) |
| 168 | réseau de transport | Il faut **une seule source** et **un seul puits** ; sinon, on ajoute une « super-source » et un « super-puits » reliés par des arcs de capacité infinie *(complément)* |
| 204 | arbre : χ = 2 | Un arbre réduit à **un sommet** a χ = 1 |
| 227 | « bipartite : χ = 2 si G est connexe non vide » | Précisément : χ = 2 si G est biparti **avec au moins une arête** (la connexité n'est pas nécessaire) |
