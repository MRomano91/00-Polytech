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
#include <stack> 
#include <cassert>
#include <random>
#include <execution>
#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <locale>
#include <numeric>
#include <vector>

struct point4D{
    float x,y,z,t ;
};

point4D randomPoint(){
    point4D pt ;

    std::default_random_engine gen;
    pt.x = static_cast<float>(gen())/static_cast<float>(gen.max());
    pt.y = static_cast<float>(gen())/static_cast<float>(gen.max());
    pt.z = static_cast<float>(gen())/static_cast<float>(gen.max());
    pt.t = static_cast<float>(gen())/static_cast<float>(gen.max());
    return pt ;
}

std::ostream& operator<<(std::ostream& os, const point4D& p){
    os << '(' << p.x << ',' << p.y << ',' << p.z << ',' << p.t  << ')';
    return os;
}

void fivePoint4D(std::vector<point4D> &v){
    std::generate_n(std::back_inserter(v), 5,randomPoint) ;
}
void print(std::vector<point4D> &v){
    std::for_each(v.begin(), v.end(), [](const point4D& p) { std::cout << p << ' '; });
}

double dist(point4D const&P1, point4D const&P2){
    return std::sqrt( (P1.x - P2.x)*(P1.x - P2.x) + (P1.y - P2.y)*(P1.y - P2.y) + (P1.z - P2.z)*(P1.z - P2.z) + (P1.z - P2.z)*(P1.t - P2.t) ) ;
}

//pas trouvé
float pathLength(std::vector<point4D> const &v){
    float res ;
    std::vector<point4D> v2 ;
    std::for_each(v.begin(), v.end(), [](point4D p){ dist(v2.find(v2.begin(),v2.end(),p) , v.find(v.begin(),v.end(),p)+1 )}) ;
    res = std::accumulate(v2.begin(),v2.end(),0) ;
    return res ;
}

point4D quantize(point4D p){
    p.x = roundf(p.x) ;
    p.y = roundf(p.y) ;
    p.z = roundf(p.z) ;
    p.t = roundf(p.t) ;
}

point4D operatorlt(){

}

int main () {
    return 0 ;
}

