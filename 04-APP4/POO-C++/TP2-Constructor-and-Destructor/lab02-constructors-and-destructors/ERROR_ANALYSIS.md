# Analyse des deux erreurs de compilation

## Code actuel (avec liste d'initialisation) ✅

```cpp
canvas::canvas(std::ostream& out, int width, int height) 
  : out_(out), width_(width), height_(height), centre_{width / 2.0, height / 2.0}
{
  out_ << "<svg ... >\n";
  alive_++;
}
```

## Code avec affectations dans le corps (ERREUR) ❌

```cpp
canvas::canvas(std::ostream& out, int width, int height)
{
  out_ = out;                                    // ERREUR 1
  width_ = width;                               // OK
  height_ = height;                             // OK
  centre_ = {width / 2.0, height / 2.0};       // ERREUR 2 (implicitement)
  
  out_ << "<svg ... >\n";
  alive_++;
}
```

---

## Les deux erreurs de compilation

### **Erreur 1 : Affectation à une référence**

**Ligne problématique :**
```cpp
out_ = out;  // ❌ ERREUR DE COMPILATION
```

**Message d'erreur :**
```
error: cannot bind non-const lvalue reference of type 'std::ostream&' 
to an rvalue of type 'std::ostream'
```
ou simplement :
```
error: no viable overloaded '='
```

**Raison :**
- `out_` est une **référence** (`std::ostream&`)
- Les références **ne peuvent pas être assignées** ou réassignées
- Une référence doit être **initialisée lors de sa création** (dans la liste d'initialisation)
- Une fois liée à une variable, elle reste liée à vie et ne peut pas pointer vers une autre variable

**La liste d'initialisation permet :**
```cpp
: out_(out)  // ✅ Lie la référence lors de sa création
```

**Le corps ne permet pas :**
```cpp
{ out_ = out; }  // ❌ Tentative impossible de réassigner une référence
```

---

### **Erreur 2 : Ordre d'initialisation des membres**

Même si l'Erreur 1 était contournée, il y a un problème conceptuel avec `centre_`.

**Déclaration dans le header :**
```cpp
private:
  std::ostream& out_;
  int           width_;
  int           height_;
  point         centre_;  // Dépend de width_ et height_
```

**Dans la liste d'initialisation :**
```cpp
: out_(out), width_(width), height_(height), centre_{width / 2.0, height / 2.0}
```
- L'ordre de la MIL **n'importe pas** pour le fonctionnement
- C'est l'**ordre de déclaration des membres** qui détermine l'ordre réel d'initialisation
- `centre_` est initialisé **après** `width_` et `height_` (c'est leur ordre de déclaration)
- On peut donc utiliser leurs valeurs pour calculer `centre_`

**Dans le corps :**
```cpp
{
  width_ = width;
  height_ = height;
  centre_ = {width / 2.0, height / 2.0};  // ❌ PROBLÈME
}
```

**Le problème :**
- Avant d'entrer dans le corps, **tous les membres sont déjà initialisés** par défaut
- `centre_` a d'abord été initialisé implicitement à `{0.0, 0.0}`
- Puis réassigné à la bonne valeur dans le corps
- C'est une **double initialisation inefficace** et contraire aux bonnes pratiques
- On perd le contrôle sur le moment exact de l'initialisation

**Compilateur peut refuser :**
- Si `point` n'a pas d'opérateur d'assignation, cela sera une erreur
- Ou bien cela compile mais avec une double initialisation inefficace

---

## Résumé

| Aspect | Liste d'initialisation | Corps |
|--------|----------------------|-------|
| **Références** | ✅ Peuvent être liées | ❌ Impossible d'assigner |
| **Membres const** | ✅ Peuvent être initialisés | ❌ Impossible d'assigner |
| **Ordre d'initialisation** | ✅ Suivi correctement | ⚠️ Perte de contrôle |
| **Efficacité** | ✅ Une seule initialisation | ❌ Initialisation + assignation |

**La liste d'initialisation permet ce que le corps ne permet pas :**
1. **Initialiser les références** (binding)
2. **Initialiser les membres const**
3. **Initialiser les membres dans le bon ordre**
4. **Une seule passe d'initialisation** (efficacité)
