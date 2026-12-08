# -*- coding: utf-8 -*-
import sys
sys.stdout.reconfigure(encoding='utf-8')

from liste import Cell, isSorted
from math import isqrt

class Cell2:
    def __init__(self, value):
        self.val = value
        self.next = None
        self.prev = None
    
    def __repr__(self):
        return "【"+str(self.val)+"】"

class Bobliste:
    def __init__(self, v=None):
        self.head = Cell(v) if v else None
        self.bobhead = Cell2(v) if v else None
        self.n = 1 if v else 0
    
    def __repr__(self):
        s = "bobhead 🡒"
        c = self.bobhead
        while c is not None:
            s += str(c)
            if c.next is not None:
                s+="🡒"
            c = c.next
        
        c = self.head
        s += "\nhead 🡒"
        while c is not None:
            s += str(c)
            if c.next is not None:
                s+="⟷"
            c = c.next
        return s+"\n"

    def _rebuild_bobcases(self):
        """ 
        Recalcule la liste secondaire (bobcases) à partir de la liste principale.
        Cette fonction doit être appelée à chaque fois que la taille n de la liste principale change,
        car les positions de bobcases dépendent de n.
        """
        # Si n n'est pas un carré parfait, les positions de bobcases ne changent pas, donc on ne fait rien
        root = isqrt(self.n)
        if self.n > 250 and root * root != self.n:
            return 

        # Recalculer la liste secondaire (bobcases) à partir de la liste principale
        self.bobhead = None
        if self.n == 0: return

        # Calculer les positions de bobcases selon la formule n - i²
        targets = []
        i = 1
        while True:
            pos = self.n - i*i
            if pos < 0: break
            targets.append(pos)
            i += 1
        targets.sort()

        # Parcourir la liste principale et créer les bobcases aux positions calculées
        curr = self.head
        curr_idx = 0
        last_bob = None
        for target_pos in targets:
            while curr_idx < target_pos:
                curr = curr.next
                curr_idx += 1
            new_bob = Cell(curr)
            if self.bobhead is None: self.bobhead = new_bob
            else: 
                last_bob.next = new_bob
                new_bob.prev = last_bob
            last_bob = new_bob


def add(L,v):
    ''' Ajoute une case au début de L
    Input: L, une Bobliste
    Output: pas d'output ; on ajoute en place une case de valeur v en tête de L
    '''
    # Créer une nouvelle Cell2
    new_cell = Cell2(v)
    
    # Insérer en tête
    if L.head is not None:
        new_cell.next = L.head
        L.head.prev = new_cell
    L.head = new_cell
    L.n += 1
    # Recalculer la liste secondaire
    if isqrt(L.n)**2 == L.n:  # Si n est un carré parfait, on doit reconstruire la liste secondaire
        L._rebuild_bobcases()

    
def pop(L):
    ''' Supprime la première case de L
    Input: L, une Bobliste
    Output: La valeur de la première case de L si elle existe, None sinon. 
    '''
    # Vérifier que la liste n'est pas vide avant de tenter de supprimer, puis la supprimer et mettre à jour le pointeur head
    if L.head is None:
        return None
    val = L.head.val
    L.head = L.head.next
    if L.head is not None:
        L.head.prev = None
    L.n -= 1
    # Recalculer la liste secondaire car les positions de bobcases ont changé
    L._rebuild_bobcases()
    # Retourner la valeur supprimée
    return val


def getElementFromJump(curr, i, best_pos, parcours):
    ''' Parcours final dans la liste principale à partir du meilleur point de départ trouvé via les bobcases
    Input: curr, la cellule de départ ; i, l'indice de l'élément à trouver ; best_pos, la position de curr ; parcours, "before" ou "after" selon que curr est avant ou après i
    Output: La valeur de la case en position i dans L si elle existe, None sinon.
    '''
    if parcours == "before":
        for _ in range(i - best_pos):
            curr = curr.next
    else:
        for _ in range (best_pos - i):
            curr = curr.prev
    
    return curr.val if curr is not None else None
    
def getElement(L,i):
    ''' Accès à la i-ème case de L
    Input: L, une Bobliste
    Output: La valeur de la case en position i dans L si elle existe, None sinon.
    '''
    if L.n == 0 or L.head is None:
        return None
    if i < 0 or i >= L.n:
        return None
    
    # Trouver le meilleur point de départ via la liste secondaire
    best_cell = L.head
    best_pos = 0
    curr_bob = L.bobhead
    
    # Calculer les positions de saut possibles (n - k²) et les stocker
    possible_indices = []
    k = 1
    while k*k <= L.n:
        possible_indices.append(L.n - k*k)
        k += 1
    possible_indices.sort() # Ordre croissant des positions de sauts

    prev_pos_of_jump = -1
    post_pos_of_jump = -1
    idx_in_boblist = 0
    while curr_bob is not None and not(i > prev_pos_of_jump and i < post_pos_of_jump):
        prev_pos_of_jump = possible_indices[idx_in_boblist]
        post_pos_of_jump = possible_indices[idx_in_boblist + 1] if idx_in_boblist + 1 < len(possible_indices) else L.n
        mid_pos_of_jump = (prev_pos_of_jump + post_pos_of_jump) // 2
        
        if mid_pos_of_jump <= i:
            best_pos = prev_pos_of_jump
            best_cell = curr_bob.val
            parcours = "before"
        
        if mid_pos_of_jump > i:
            best_pos = post_pos_of_jump
            best_cell = curr_bob.next.val
            parcours = "after"
            break # On a dépassé i

        curr_bob = curr_bob.next
        idx_in_boblist += 1

    # Parcours final dans la liste principale (max sqrt(n) étapes)
    curr = best_cell
    return getElementFromJump(curr, i, best_pos, parcours)


def insertSorted(L,v):
    ''' Insertion de la valeur v dans une Bobliste triée
    Input: L, une Bobliste triée ; v, une valeur correspondant au type interne des cases de L
    Output: pas d'output ; on modifie L en place en insérant une case de valeur v
            au bon endroit pour qu'elle reste triée.
    '''
    # Créer la nouvelle case
    new_cell = Cell2(v)
    
    # Cas spécial - liste vide
    if L.n == 0 or L.head is None:
        L.head = new_cell
        L.n = 1
        L._rebuild_bobcases()
        return
    
    # Cas spécial - insérer au début
    if v < L.head.val:
        add(L, v)
        return
    
    best_cell = L.head  # Par défaut, commencer à la tête
    bob_cell = L.bobhead

    while bob_cell.next is not None and best_cell.val < v:
        cell_at_pos = bob_cell.val  # Cellule pointée par ce bobcase
        if cell_at_pos.val < v:
            best_cell = cell_at_pos
        
        bob_cell = bob_cell.next
    
    # À partir de best_cell, parcourir pour trouver la position exacte d'insertion
    prev = best_cell
    while prev.next is not None and prev.next.val < v:
        prev = prev.next
    
    # Insérer new_cell entre prev et prev.next avec mise à jour des liens bidirectionnels
    new_cell.prev = prev
    new_cell.next = prev.next
    prev.next = new_cell
    if new_cell.next is not None:
        new_cell.next.prev = new_cell
    
    # Recalculer la liste secondaire car les indices ont changé
    L.n += 1
    L._rebuild_bobcases()
            
    
def remove(L, v):
    if L.n == 0 or L.head is None:
        return False

    # ÉTAPE 1 : Trouver le meilleur point de départ (le dernier saut < v)
    curr = L.head
    curr_bob = L.bobhead
    
    while curr_bob is not None:
        # Si la cellule pointée par le saut est encore inférieure à v, on avance
        if curr_bob.val.val < v:
            curr = curr_bob.val
            curr_bob = curr_bob.next
        else:
            break

    # ÉTAPE 2 : Recherche linéaire à partir de ce point
    while curr is not None and curr.val <= v:
        if curr.val == v:
            # ÉTAPE 3 : Suppression chirurgicale
            if curr.prev is not None:
                curr.prev.next = curr.next
            else:
                L.head = curr.next
            
            if curr.next is not None:
                curr.next.prev = curr.prev
            
            L.n -= 1
            L._rebuild_bobcases() # Important pour garder la structure n-i²
            return True
        curr = curr.next

    return False

#############################
# Fonctions de vérification #
#############################

def check(L):
    ''' Vérifie qu'une liste doublement chaînée est cohérente'''
    c = L.head
    if c is None:
        return True
    if c.prev is not None:
        return False
    while c.next:
        if c.next.prev is not c:
            return False
        c = c.next
    return True

def toBobliste(t):
    """ Transforme un tableau t (sous la forme d'une liste Python) en bobliste L
    """
    L = Bobliste()
    for i in range(len(t)-1,-1,-1):
        add(L,t[i])
    return L


if __name__ == '__main__':
    ''' Une série de tests permettant de vérifier votre code.
    Vous pouvez en ajouter si vous le désirez, à condition que cela soit dans ce bloc.
    Ainsi, ces tests ne sont pas exécutés si le fichier est importé comme une librairie externe.
    '''
    from utilities import shuffle, rapidityTest
    
    #####################    
    # Fonctions de test #
    #####################

    # Test de validité pour add et getElement
    def test1():
        ''' Construit une bobliste de taille 20 par insertions en tête successives.
            Vérifie que la bobliste obtenue est correcte.
            Vérifie que l'accès aux éléments est correct.
        '''
        L = toBobliste(range(20))
        text = "bobhead 🡒【【4】】🡒【【11】】🡒【【16】】🡒【【19】】\n"
        text += "head 🡒【0】⟷【1】⟷【2】⟷【3】⟷【4】⟷【5】⟷【6】⟷【7】⟷【8】⟷【9】⟷【10】"
        text += "⟷【11】⟷【12】⟷【13】⟷【14】⟷【15】⟷【16】⟷【17】⟷【18】⟷【19】\n"
        assert str(L) == text
        assert check(L)
        for i in range(20):
            assert getElement(L,i)==i
        print("Le test de validité pour add et getElement est un succès!\n")
    
    # Test de rapidité pour add et getElement
    def test2():
        ''' Construit une bobliste de taille 100000.
            Mesure le temps de construction.
            Mesure le temps d'accès aux éléments.
        '''
        n = 100000
        L = Bobliste()
        args = [(L,i) for i in range(n-1,-1,-1)]
        print("Construction d'une bobliste de taille",n,":")
        assert rapidityTest(add,args) < 1
        args = [(L,i) for i in range(n)]
        print("\nAccès aux éléments de la bobliste :")
        assert rapidityTest(getElement,args) < 10
        print("Le test de rapidité pour add et getElement est un succès!\n")
        
    # Test de validité pour insertSorted et remove
    def test3():
        L = toBobliste(range(1,10))
        assert remove(L,3)
        assert not remove(L,3)
        assert remove(L,1)
        insertSorted(L,4)
        insertSorted(L,20)
        text = "bobhead 🡒【【2】】🡒【【7】】🡒【【20】】\n"
        text += "head 🡒【2】⟷【4】⟷【4】⟷【5】⟷【6】⟷【7】⟷【8】⟷【9】⟷【20】\n"
        assert str(L) == text
        print("Le test de validité pour insertSorted et remove est un succès!\n")
        
    # Test de rapidité pour insertSorted
    def test4():
        n = 10000
        t = list(range(n))
        shuffle(t)
        L = Bobliste()
        args = [(L,x) for x in t]
        print("Création d'une liste triée de taille",n,":")
        assert rapidityTest(insertSorted, args) < 1
        print("Le test de rapidité pour insertSorted est un succès!\n")
    
    # Test de rapidité pour remove
    def test5():
        n = 10000
        L = toBobliste(range(n))
        args = list(range(n))
        shuffle(args)
        def rm(x):
            assert remove(L,x)
        assert rapidityTest(rm,args) < 1
        print("Le test de rapidité pour remove est un succès!\n")

    # Exécution des tests (vous pouvez commenter ceux qui concernent une partie pas encore implémentée)
    test1()
    test2()
    test3()
    test4()
    test5()