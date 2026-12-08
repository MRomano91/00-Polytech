# Rapport de Projet d'Algorithmie : La Bobliste

**Etudiant :** ROMANO Mathéo   
**Date :** 29 Mars 2026  
**Cours :** Algorithmique - Polytech App3  

---

## 1. Introduction
Ce rapport présente l'implémentation de la **Bobliste**, une structure de données hybride conçue pour optimiser l'accès aux éléments d'une liste chaînée. En ajoutant une liste secondaire de "sauts" positionnés de manière quadratique ($n - i^2$), nous visons une complexité de recherche en $O(\sqrt{n})$ au lieu de $O(n)$.

En effet, pour trouver le meilleur point de départ, on parcourt la liste secondaire. Comme les positions sont définies par $n - i^2$, le nombre de "bobcases" est égal à la partie entière de $\sqrt{n}$.Justification : On cherche le plus grand $i$ tel que $n - i^2 \ge 0$, soit $i \le \sqrt{n}$. Le parcours de la liste secondaire est donc en $O(\sqrt{n})$.

---

## 2. Analyse des Fonctions (bobliste.py)

### 2.1 Fonction `getElement(L, i)`
* **Fonctionnement :** On parcourt la liste secondaire pour trouver le saut le plus proche de l'indice $i$ sans le dépasser. Une fois ce "point d'entrée" trouvé, on termine le parcours de manière linéaire dans la liste principale.
* **Complexité :** $O(\sqrt{n})$. La liste secondaire contient environ $\sqrt{n}$ éléments, et l'écart entre deux sauts consécutifs $(n - (i-1)^2) - (n - i^2) = 2i - 1$ est également proportionnel à $\sqrt{n}$.

### 2.2 Fonction `add(L, v)`
* **Fonctionnement :** La valeur $v$ est insérée dans une nouvelle cellule en tête de la liste principale. On incrémente la taille $n$.
* **Complexité :** * L'insertion en tête est en $O(1)$.
    * Le maintien de la structure nécessite un appel à `_rebuild_bobcases`. Pour optimiser, nous ne reconstruisons la liste secondaire que lorsque $n$ est un carré parfait.
    * **Complexité amortie :** $O(\sqrt{n})$ dans le pire cas de reconstruction, mais $O(1)$ dans la majorité des appels.

### 2.3 Fonction `pop(L)`
* **Fonctionnement :** La première cellule est supprimée de la liste principale. On met à jour le pointeur `head` vers le prochain élément et on décrémente la taille $n$. On appelle ensuite `_rebuild_bobcases` pour recalculer la structure secondaire suite au changement d'indices.
* **Complexité :** * La suppression de la première cellule et la mise à jour de `head` sont en $O(1)$.
    * Le maintien de la structure nécessite un appel à `_rebuild_bobcases`. Grâce à l'optimisation (reconstruction uniquement si $n$ est un carré parfait quand $n > 250$), la majorité des appels à `pop` s'exécutent en $O(1)$.
    * **Complexité amortie :** $O(1)$ en moyenne, mais $O(n)$ lorsqu'une reconstruction complète est nécessaire (tous les carrés parfaits).

### 2.4 Pourquoi choisir un espacement non contant ?
Bob a choisi un espacement **non constant**, basé sur $n - i^2$, pour garantir que le nombre de sauts et la distance entre eux restent proportionnels à $\sqrt{n}$. Un espacement fixe deviendrait inefficace à mesure que la liste grandit, car le nombre de sauts augmenterait linéairement en conséquence. Cette structure quadratique équilibre parfaitement le coût du parcours de la liste secondaire et celui de la recherche finale, optimisant la complexité globale en $O(\sqrt{n})$.

Les cases sont plus rapprochées à la fin car pour une liste chaînée l'accès au début est immédiat via la tête, alors que la fin est coûteuse à atteindre. En densifiant les points de repère près du dernier élément, Bob compense le coût élevé du parcours linéaire de tous les éléments.

### 2.5 Fonction `insertSorted(L, v)`
* **Fonctionnement :** On utilise la liste secondaire pour identifier rapidement la zone d'insertion. On parcourt ensuite linéairement jusqu'à trouver la position $v_{prev} \le v < v_{next}$.
* **Complexité :** $O(\sqrt{n})$. L'utilisation des bobcases permet d'éviter de parcourir toute la liste depuis le début. La reconstruction de la liste secondaire est effectuée de manière optimisée (amortie) pour garantir les performances du test de rapidité.

---

## 3. Évolution vers la liste doublement chaînée (bobliste2.py)

### 3.1 Pourquoi une liste doublement chaînée ?
Comme suggéré dans la question 6 du sujet, la suppression efficace nécessite de pouvoir accéder au prédécesseur d'une cellule sans avoir à reparcourir la liste depuis le début. L'ajout du pointeur `prev` dans `Cell2` permet de supprimer une cellule en $O(1)$ une fois qu'elle est localisée.

### 3.2 Fonction `remove(L, x)`
* **Fonctionnement :** 1.  Recherche du saut le plus proche via `bobhead`.
    2.  Parcours linéaire jusqu'à trouver la valeur $x$.
    3.  Suppression par mise à jour des liens : `curr.prev.next = curr.next` et `curr.next.prev = curr.prev`.
* **Complexité :** $O(\sqrt{n})$. La recherche prend $O(\sqrt{n})$ et la suppression physique est en $O(1)$.

---

## 4. Justification des performances (Tests de rapidité)

### Test 4 (Insertion de 10 000 / 50 000 éléments)
L'optimisation cruciale a été de limiter les appels à `_rebuild_bobcases`. Une reconstruction totale à chaque insertion transformerait la complexité en $O(n^2)$. En ne reconstruisant que lorsque $n$ est un carré parfait ($1, 4, 9, 16...$), on divise radicalement le nombre d'opérations lourdes, permettant de passer sous la barre des 1 seconde pour 10 000 éléments.

### Test 5 (Suppression)
Grâce à la structure doublement chaînée, chaque suppression reste en $O(\sqrt{n})$. Sans le pointeur `prev`, chaque suppression aurait nécessité un parcours linéaire depuis le début pour trouver le parent, rendant la suppression globale extrêmement lente.

---

## 5. Conclusion
La Bobliste est un excellent compromis entre une liste chaînée classique et une structure plus complexe comme la Skip List. Elle démontre comment une gestion intelligente d'index (ici quadratique) peut transformer un algorithme linéaire en un algorithme de complexité sous-linéaire.
