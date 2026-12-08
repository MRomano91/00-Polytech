#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdint>
#include <string>
#include <cassert>
#include <tuple>
#include <numeric>
#include <algorithm>
#include <cassert>
#include <map>


std::string normalize(std::string const &s_i){
    std::string s = s_i ;
    s.erase(std::remove(s.begin(), s.end(), ' '), s.end());
    std::sort(s.begin(),s.end());
    return s ;
}

bool are_anagrams(std::string const &s1, std::string const &s2){
    if (normalize(s1) == normalize(s2)){return true;}
    return false;
}

std::vector<std::string> load(){
    std::vector<std::string> res = {} ;
    std::ifstream in("words.txt");
    if (!in) {std::cout <<"Error : Impossible d'ouvrir le fichier: words.txt \n";}

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {continue;};
        res.push_back(line);
    }
    return res ;
}


using dictionary = std::multimap<std::string, std::string>;
/*
PARTIE 3 QUESTION 1 : L'interet d'utiliser une multimap plutôt qu'une map simple est que
chaque cle peu avoir plusieurs valeurs qui lui sont ratachées (contrairement aux maps simples
 où une cle = une valeur). De plus il y a une notion d'ordonnancement (indices). 
*/

dictionary convert(std::vector<std::string> const &v){
    dictionary res = {} ;
    for(auto elem : v){
        res.insert( decltype(res)::value_type(normalize(elem) , elem ) ) ;
    }
    return res ;
}

std::vector<std::string> anagrams(dictionary const &d, std::string const &s){
    std::vector<std::string> res = {};
    auto range = d.equal_range(normalize(s));
    for (auto i = range.first ; i != range.second; ++i){
        if (i->second != s)
            res.push_back(i->second) ;
    }
    return res ;
}

int main(){
    assert(normalize("bc a") == "abc") ;
    assert(are_anagrams("aaabbb" , "ababab")) ;
    
    
    std::vector<std::string> v = load();
    assert(v.size() == 109582) ;
    assert(v.at(v.size()-1) == "zyzzyvas") ;

    
    std::vector<std::string> test_words = { "anagram", "parrot", "abba", "insert", "silent" };
    for(auto w : test_words){
        std::vector<std::string> _test = anagrams(convert(v) , w) ;
        for (auto e : _test) {
            std::cout << e << ' ' << std::endl ;
        }
    }
    return 0 ;
}
