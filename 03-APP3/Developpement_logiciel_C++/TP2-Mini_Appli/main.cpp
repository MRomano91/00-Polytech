/*
 Entiers arbitraires

  Les entiers sont représentes en C++ par une série de bit de taille fixe. Cela implique
  un certain nombre de limitation. Dans cette exercice, nous allons implémenter un systême
  permettant de représenter un entier comme une série de chiffre de longueur arbitraire.
*/

#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
#include <cassert>
#include <sstream>

/*
  ETAPE 1
  * Implémentez une enumeration digit qui contient des valeur énumérés pour les valeurs 0 à  9
    nommées digit0, digit1, etc...

  * Implémentez une fonction to_digit qui prend un entier en paramètre et renvoi l'énuméré de digit
    correspondant. Ex to_digit(2) renvoi digit::digit2. Utilisez assert() pour vérifier que l'entier
    en entrée est bien compris entre 0 et 9 inclus.

  * Ecrivez une fonction to_int qui prend un digit en entrée et renvoi l'entier correspondant.

  Pour ces deux fonctions, écrivez une fonction test_digit qui vérifie le comportement de ces
  fonctions de manière convaincante.
*/

enum class digit { digit0 = 0, digit1, digit2, digit3, digit4, digit5, digit6, digit7, digit8, digit9 };

digit to_digit(int n)  {
  assert(n >= 0 && n <= 9);  // vérifier que n est entre 0 et 9 inclus
  return static_cast<digit>(n);
}

int to_int(digit d) { 
  return static_cast<int>(d);
}

void test_digit()
{
    for (int i = 0; i <= 9; ++i) {
        digit d = to_digit(i);
        int j = to_int(d);
        if (i != j) {
        std::cout << "Test failed for i = " << i << "\n";
        }
    }
}

/*
  ETAPE 2
  * Implémentez une fonction decompose qui prend un nombre entier 64 bits non-signé et le decompose
    en la liste de ses chiffres. Cette decomposition sera renvoyée sous la forme d'un tableau de digit.

  Ecrivez une fonction test_decompose qui verifie le comportement de cette fonction de manière
  convaincante.
*/

std::vector<digit> decompose(std::uint64_t n)
{
    std::vector<digit> digits;
    if (n == 0) {
        digits.push_back(digit::digit0);
        return digits;
    }
    while (n > 0) {
        int remainder = n % 10;
        digits.insert(digits.begin(), to_digit(remainder));
        n /= 10;
    }
  return digits;
}

void test_decompose()
{
    {
        std::uint64_t n = 0;
        std::vector<digit> att = { digit::digit0 };
        std::vector<digit> res = decompose(n);
        if (res != att) {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
    {
        std::uint64_t n = 12345;
        std::vector<digit> att = { digit::digit1, digit::digit2, digit::digit3, digit::digit4, digit::digit5 };
        std::vector<digit> res = decompose(n);
        if (res != att) {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
    {
        std::uint64_t n = 9876543210;
        std::vector<digit> att = { digit::digit9, digit::digit8, digit::digit7, digit::digit6, digit::digit5,
                                        digit::digit4, digit::digit3, digit::digit2, digit::digit1, digit::digit0 };
        std::vector<digit> res = decompose(n);
        if (res != att) {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
}

/*
  ETAPE 3
  * Implementez une structure number contenant un tableau de digit représentant les
    chiffres d'un nombre et un bool représentant son signe.

  * Implementez une fonction as_number qui convertit un entier 64 bits en une instance
    de la structure number. Réutilisez au plus les éléments déjà  définis.

  * Implementez une fonction as_number qui convertit une chaine de caractere contenant
    un entier de taille arbitraire en une instance de la structure number.
    Réutilisez au plus les éléments déjà  définis.

  Ecrivez une fonction test_as_number qui verifie le comportement de cette fonction de manière
  convaincante.
*/

struct number{
    std::vector<digit> digits ;
    bool signe ;
};

number as_number(std::int64_t n){
    number num;
    if (n < 0) {
        num.signe = false;
        n = -n;
    } else {
        num.signe = true;
    }
    num.digits = decompose(static_cast<std::uint64_t>(n));
    return num;
}

int str_to_int(std::string const& s){
    if (s.empty()) return 0;
    
    bool is_negative = (s[0] == '-');
    std::int64_t res = 0;
    
    size_t start = is_negative ? 1 : 0;
    for (size_t i = start; i < s.length(); ++i) {
        char c = s[i];
        if (c < '0' || c > '9') {
            std::cout << "Error : La chaîne contient des caractères non numériques\n";
            return 0;
        }
        res = res * 10 + (c - '0');
    }
    
    return is_negative ? -res : res;
}
number as_number(std::string const& s){
    return as_number(str_to_int(s));
}

void test_as_number()
{
    {
        std::uint64_t n = 0;
        number att = { { digit::digit0 }, true };
        number res = as_number(n);
        if (res.digits != att.digits || res.signe != att.signe)
        {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
    {
        std::string n = "12345";
        number att = { {digit::digit1, digit::digit2, digit::digit3, digit::digit4, digit::digit5} , true};
        number res = as_number(n);
        if (res.digits != att.digits || res.signe != att.signe)
        {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
    {
        std::string n = "-12345";
        number att = { {digit::digit1, digit::digit2, digit::digit3, digit::digit4, digit::digit5} , false};
        number res = as_number(n);
        if (res.digits != att.digits || res.signe != att.signe)
        {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
    {
        std::uint64_t n = 12345;
        number att = { {digit::digit1, digit::digit2, digit::digit3, digit::digit4, digit::digit5} , true};
        number res = as_number(n);
        if (res.digits != att.digits || res.signe != att.signe)
        {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
    {
        std::uint64_t n = -12345;
        number att = { {digit::digit1, digit::digit2, digit::digit3, digit::digit4, digit::digit5} , false};
        number res = as_number(n);
        if (res.digits != att.digits || res.signe != att.signe)
        {
            std::cout << "Test failed for n = " << n << "\n";
        }
    }
}

/*
  ETAPE 4
  * Implementez un operator<< permettant d'inserer une instance de number dans un flux de sortie

  Ecrivez une fonction test_stream qui verifie le comportement de ces fonctions de manière
  convaincante. Vous utiliserez pour ca un flux de chaine afin que votre test ne depende pas d'I/O
  clavier.
*/

std::ostream& operator<<(std::ostream& os, number const& n)
{
    if (!n.signe) {
        os << "-";
    }
    for (auto d : n.digits) {
        os << to_int(d);
    }
    return os;
}

void test_stream()
{
    {
        std::uint64_t n = 12345;
        number num = as_number(n);
        std::ostringstream oss;
        oss << num;
        std::string output = oss.str();
        if (output != "12345") {
            std::cout << "Test failed for n = " << n << ", got " << output << "\n";
        }
    }
    {
        std::string n = "-12345";
        number num = as_number(n);
        std::ostringstream oss;
        oss << num;
        std::string output = oss.str();
        if (output != "-12345") {
            std::cout << "Test failed for n = " << n << ", got " << output << "\n";
        }
    }
    {
        std::uint64_t n = 0;
        number num = as_number(n);
        std::ostringstream oss;
        oss << num;
        std::string output = oss.str();
        if (output != "0") {
            std::cout << "Test failed for n = " << n << ", got " << output << "\n";
        }
    }
}

/*
  ETAPE 5
  * Implementez un operator+ permettant d'effectuer la somme de deux numbers s'ils sont positifs
    (bonus: gérer aussi les cas où ils peuvent être négatifs).

  Ecrivez une fonction test_add qui verifie le comportement de ces fonctions de manière
  convaincante.
*/

int64_t number_as_int(number num){
    int64_t n = 0;
    for (auto d : num.digits) {
        n = n * 10 + to_int(d);
    }
    if (!num.signe) {
        n = n * (-1);
    }
    return n;
}

number operator+(number const& a, number const& b)
{
    int64_t A = number_as_int(a);
    int64_t B = number_as_int(b);
    int64_t sum = A+B;
    return as_number(sum);
}

void test_add()
{
    {
        number a = as_number(12345);
        number b = as_number(67890);
        number res = a + b;
        number att = as_number(80235);
        if (res.digits != att.digits || res.signe != att.signe) {
            std::cout << "Test failed for addition of 12345 and 67890\n";
        }
    }
    {
        number a = as_number(-12345);
        number b = as_number(67890);
        number res = a + b;
        number att = as_number(55545);
        if (number_as_int(res) != number_as_int(att)) {
            std::cout << "Test failed for addition of -12345 and 67890\n";
        }
    }
    {
        number a = as_number(-5000);
        number b = as_number(-3000);
        number res = a + b;
        number att = as_number(-8000);
        if (number_as_int(res) != number_as_int(att)) {
            std::cout << "Test failed for addition of -5000 and -3000\n";
        }
    }
}

/*
  ETAPE 6
  * Implementez une fonction abs  qui renvoit la valeur absolu d'un number
  * Implementez une fonction is_even  qui verifie si un number est pair
  * Implementez une fonction is_divisible_by_3  qui verifie si un number est divisible par 3
  * Implementez une fonction is_divisible_by_5  qui verifie si un number est divisible par 5
  * Implementez une fonction is_divisible_by_10 qui verifie si un number est divisible par 10
  * Implementez une fonction magnitude qui renvoit le nombre p tel que la valeur absolue de n
    est strictement superieur a 10^p. Par exemple, magnitude(-758) = 2 car 758 > 100 mais 758 < 1000.

  On rappel que n est divisible par 3 si la somme de ses chiffres est elle-même divisible par 3.

  Vous implémenterez toutes fonctions intermediaires necessaires au fonctionnement de ces
  fonctions.

  Ecrivez une fonction test_tests qui verifie le comportement de ces fonctions de manière
  convaincante.
*/

number abs(number n)
{ 
    if (!n.signe) {
        n.signe = true;
    }
    return n ; 
}
bool is_even( number const& n )
{
    return (to_int(n.digits.back()) % 2 == 0);
}
bool is_divisible_by_3( number const& n )
{
    int64_t N = number_as_int(n);
    return (N % 3 == 0);
}
bool is_divisible_by_5( number const& n ){
    return (to_int(n.digits.back()) % 5 == 0);
}
bool is_divisible_by_10( number const& n ){
    return (to_int(n.digits.back()) == 0);
}
int magnitude( number const& n )
{
    return static_cast<int>(n.digits.size()) - 1;
}

void test_tests()
{
    {
        number n = as_number(-1234);
        number res = abs(n);
        if (res.signe != true) {
            std::cout << "Test failed for abs(-1234)\n";
        }
    }
    {
        number n = as_number(2468);
        if (!is_even(n)) {
            std::cout << "Test failed for is_even(2468)\n";
        }
    }
    {
        number n = as_number(12345);
        if (is_even(n)) {
            std::cout << "Test failed for is_even(12345)\n";
        }
    }
    {
        number n = as_number(123);
        if (!is_divisible_by_3(n)) {
            std::cout << "Test failed for is_divisible_by_3(123)\n";
        }
    }
    {
        number n = as_number(124);
        if (is_divisible_by_3(n)) {
            std::cout << "Test failed for is_divisible_by_3(124)\n";
        }
    }
    {
        number n = as_number(125);
        if (!is_divisible_by_5(n)) {
            std::cout << "Test failed for is_divisible_by_5(125)\n";
        }
    }
    {
        number n = as_number(126);
        if (is_divisible_by_5(n)) {
            std::cout << "Test failed for is_divisible_by_5(126)\n";
        }
    }
    {
        number n = as_number(130);
        if (!is_divisible_by_10(n)) {
            std::cout << "Test failed for is_divisible_by_10(130)\n";
        }
    }
    {
        number n = as_number(131);
        if (is_divisible_by_10(n)) {
            std::cout << "Test failed for is_divisible_by_10(131)\n";
        }
    }
    {
        number n = as_number(758);
        int res = magnitude(n);
        if (res != 2) {
            std::cout << "Test failed for magnitude(758)\n";
        }
    }
}

int main()
{
  test_digit();
  test_decompose();
  test_as_number();
  test_stream();
  test_add();
  test_tests();
}