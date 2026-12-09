# Récapitulatif des fonctions Python — TPs Algorithmique 2

Seules les fonctions définies avec `def` dans les fichiers `Algo2_TP*.ipynb` sont listées.
Les TP3 et TP5 n'en contiennent aucune : ils utilisent directement les méthodes SageMath (`distance`, `shortest_path`, `flow`, ...).

---

## Algo2_TP2.ipynb — Parcours de graphes

### `parcours_profondeur`

- **Fichier / exercice** : `Algo2_TP2.ipynb`, partie « Parcours en profondeur → Profondeur récursif » (hors exercices numérotés du TD)
- **Algorithme de référence** : parcours en profondeur (DFS, *Depth-First Search*), version récursive
- **Objectif / fonctionnement** : visiter tous les sommets accessibles depuis un sommet de départ (le premier sommet du graphe par défaut). On marque le sommet courant comme vu et on l'affiche, puis on relance la fonction sur chaque voisin pas encore vu. On descend donc le plus loin possible dans une branche avant de revenir en arrière. Sur `Gcours`, elle affiche `1 2 4 6 5 3 7`.
- **Attention** : `seen = []` est un argument par défaut mutable. La liste est conservée d'un appel à l'autre, donc un deuxième appel sur le même graphe n'affiche rien.

```python
def parcours_profondeur(g: Graph, node = None, seen = []):
    if not node:
        node = g.vertices()[0]

    seen.append(node)
    print(node, end=' ')
    for child in g.neighbors(node):
        if child in seen:
            continue
        parcours_profondeur(g, child)
```

### `parcours_profondeur_pile`

- **Fichier / exercice** : `Algo2_TP2.ipynb`, partie « Parcours en profondeur → Profondeur itératif » (hors exercices numérotés du TD)
- **Algorithme de référence** : parcours en profondeur (DFS), version itérative avec une pile
- **Objectif / fonctionnement** : faire le même parcours sans récursion. On regarde le sommet en haut de la pile : s'il a un voisin non vu, on l'empile et on le marque, sinon on le dépile et on l'ajoute au résultat. La liste obtenue est l'**ordre de fin de traitement** (post-ordre) du DFS, et la fonction la renvoie inversée. Sur `Gcours`, elle renvoie `[1, 3, 7, 2, 6, 5, 4]`.
- **Remarque** : ce résultat n'est pas l'ordre de découverte des sommets. Le post-ordre inversé est en revanche exactement ce qu'il faut pour un **tri topologique** (exercice 7 du TD).

```python
def parcours_profondeur_pile(g: Graph, node = None):
    if not node:
        node = g.vertices()[0]

    stack = []
    seen = []
    res = []

    stack.append(node)
    seen.append(node)

    while stack:
        neighbours = [n for n in g.neighbors(stack[-1]) if n not in seen]

        if len(neighbours) > 0:
            stack.append(neighbours[0])
            seen.append(neighbours[0])
        else:
            if stack:
                res.append(stack.pop())

    res.reverse()
    return res
```

### `parcours_largeur`

- **Fichier / exercice** : `Algo2_TP2.ipynb`, partie « Parcours en largeur » (hors exercices numérotés du TD)
- **Algorithme de référence** : parcours en largeur (BFS, *Breadth-First Search*) avec une file
- **Objectif / fonctionnement** : visiter les sommets niveau par niveau, c'est-à-dire par distance croissante (en nombre d'arêtes) depuis le sommet de départ. On ajoute en fin de file tous les voisins non vus du sommet en tête, puis on retire ce sommet de la file et on l'ajoute au résultat. Sur `Gcours`, elle affiche `[1, 2, 3, 5, 4, 6, 7]`.

```python
def parcours_largeur(G,deb=None) :
    if not deb:
        deb = G.vertices()[0]
    P = [deb]
    res = []
    vu = [deb]
    while P :
        new = False
        for v in G.neighbors(P[0]) :
            if v not in vu :
                P.append(v)
                vu.append(v)
                new = True
        if not(new) :
            res.append(P.pop(0))
    print(res)
```

---

## Algo2_TP4.ipynb — Arbres couvrants

### `get_weight_from_vertices`

- **Fichier / exercice** : `Algo2_TP4.ipynb`, **Exercice 7 TD** (EXT, cour intérieure, atelier, administration)
- **Algorithme de référence** : arbre couvrant de poids minimum (ACPM). On l'utilise sur le résultat de `min_spanning_tree()` de Sage, qui applique **Kruskal** par défaut (Prim est aussi disponible).
- **Objectif / fonctionnement** : calculer le poids total d'un arbre couvrant en additionnant le 3ᵉ élément (le poids) de chaque arête `(u, v, poids)`. Dans l'exercice, on enlève un ou plusieurs bâtiments (6, 7, 8) du graphe, on calcule l'ACPM du sous-graphe restant et on compare les coûts de raccordement obtenus.
- **Remarques** :
  - Malgré son nom, la fonction reçoit une liste d'**arêtes**, pas de sommets.
  - Dans la boucle de l'exercice, la condition `v != i` ne retire aucun sommet quand `i` est une liste (`[6, 7]`, etc.). Il faudrait écrire `v not in (i if isinstance(i, list) else [i])`.

```python
def get_weight_from_vertices(vertices):
    return sum([v[2] for v in vertices])
```

---

## Algo2_TP6.ipynb — Coloration de graphes

### `afficher_coloriage`

- **Fichier / exercice** : `Algo2_TP6.ipynb`, cellule utilitaire commune (utilisée dans les exercices 4, 5 et 6)
- **Algorithme de référence** : aucun algorithme de graphe, c'est un outil de visualisation pour la **coloration de sommets**
- **Objectif / fonctionnement** : afficher un graphe avec ses sommets coloriés. La fonction prend un dictionnaire `sommet → numéro de couleur`, regroupe les sommets par couleur, convertit chaque numéro en couleur réelle de la palette et appelle `G.plot(vertex_colors=...)`, avec des positions imposées si on en fournit.

```python
def afficher_coloriage(G, couleurs, titre='', pos=None):
    groupes = defaultdict(list)
    for v, c in couleurs.items():
        groupes[c].append(v)
    vc = {palette[(c-1) % len(palette)]: vs for c, vs in groupes.items()}
    kwargs = dict(vertex_colors=vc, title=titre)
    if pos:
        kwargs['pos'] = pos
    return G.plot(**kwargs)
```

### `welsh_powell`

- **Fichier / exercice** : `Algo2_TP6.ipynb`, **Exercice 2a** (implémentation), appliquée dans l'exercice 2b (graphe `G2`) et l'exercice 5 (planification d'examens)
- **Algorithme de référence** : **Welsh-Powell**, une heuristique gloutonne de coloration de sommets
- **Objectif / fonctionnement** : colorier le graphe pour que deux sommets voisins n'aient jamais la même couleur, en essayant d'utiliser peu de couleurs (sans garantie d'atteindre le nombre chromatique χ(G)). On trie les sommets par degré décroissant (ordre alphabétique en cas d'égalité). Ensuite, chaque sommet reçoit dans cet ordre la plus petite couleur qui n'est pas déjà portée par un de ses voisins coloriés. La fonction renvoie un dictionnaire `sommet → couleur (≥ 1)`. Sur `G2`, elle utilise 4 couleurs.

```python
def welsh_powell(G, verbose=True):
    sommets = sorted(G.vertices(), key=lambda v: (-G.degree(v), str(v)))
    couleurs = {}
    # (affichage verbose omis)
    for v in sommets:
        neighbors_colors = sorted([couleurs[colored] for colored in couleurs.keys() if colored in G.neighbors(v)])
        if neighbors_colors:
            c = list(set(range(1, len(neighbors_colors)+2)) - set(neighbors_colors))[0]
        else:
            c = 1
        couleurs[v] = c
    return couleurs
```

### `dsatur`

- **Fichier / exercice** : `Algo2_TP6.ipynb`, **Exercice 2a** (fourni par l'enseignant), appliquée dans l'exercice 4 (graphe de Mycielski) et l'exercice 6 (allocation de fréquences radio)
- **Algorithme de référence** : **DSatur** (Brélaz, 1979), une heuristique gloutonne de coloration par degré de saturation
- **Objectif / fonctionnement** : colorier le graphe avec peu de couleurs en choisissant l'ordre des sommets au fur et à mesure. À chaque étape, on prend le sommet non colorié dont la **saturation** est maximale, c'est-à-dire celui qui a le plus de couleurs différentes parmi ses voisins. En cas d'égalité, on prend le degré le plus fort, puis l'ordre alphabétique. On lui donne la plus petite couleur que n'utilise aucun de ses voisins. C'est souvent mieux que Welsh-Powell, mais ce n'est pas toujours optimal non plus.

```python
def dsatur(G, verbose=True):
    deg = {v: G.degree(v) for v in G.vertices()}
    couleurs = {}
    non_col = set(G.vertices())
    while non_col:
        def sat(v):
            return len({couleurs[u] for u in G.neighbors(v) if u in couleurs})
        v = max(non_col, key=lambda v: (sat(v), deg[v], str(v)))
        interdites = {couleurs[u] for u in G.neighbors(v) if u in couleurs}
        c = 1
        while c in interdites:
            c += 1
        couleurs[v] = c
        non_col.remove(v)
    return couleurs
```

### `ordered_welsh_powell`

- **Fichier / exercice** : `Algo2_TP6.ipynb`, **Exercice 3** (contre-exemple pour DSatur)
- **Algorithme de référence** : coloration **gloutonne séquentielle**, c'est-à-dire Welsh-Powell avec un ordre de sommets imposé
- **Objectif / fonctionnement** : même principe que `welsh_powell`, mais c'est l'utilisateur qui donne l'ordre de traitement des sommets au lieu du tri par degré (un `assert` vérifie que l'ordre contient le bon nombre de sommets). L'exercice montre qu'il existe toujours un ordre qui donne une coloration optimale : avec l'ordre `BCHEFGAD`, le graphe `Gce` est colorié en **3 couleurs**, alors que DSatur en utilise davantage.

```python
def ordered_welsh_powell(G: Graph, order: [int], verbose = True):
    assert len(order) == len(G.vertices()), f"Attendu ordre de taille {len(G.vertices())}, fourni: {len(order)}"
    sommets = order
    couleurs = {}
    for v in sommets:
        neighbors_colors = sorted([couleurs[colored] for colored in couleurs.keys() if colored in G.neighbors(v)])
        if neighbors_colors:
            c = list(set(range(1, len(neighbors_colors)+2)) - set(neighbors_colors))[0]
        else:
            c = 1
        couleurs[v] = c
    return couleurs
```

### `test_wp`, `test_ds`, `test_ex`

- **Fichier / exercice** : `Algo2_TP6.ipynb`, **Exercice 7** (benchmark)
- **Algorithme de référence** : prévues pour comparer Welsh-Powell, DSatur et la coloration exacte (`G.chromatic_number()` / `G.coloring()`) sur des graphes aléatoires `graphs.RandomGNP(n, p)`
- **Objectif / fonctionnement** : **non implémentées**, ces fonctions ne contiennent que `pass`. Elles doivent mesurer, avec `timeit`, le temps d'exécution et le nombre de couleurs de chaque méthode.

```python
def test_wp():
    pass

def test_ds():
    pass

def test_ex():
    pass
```
