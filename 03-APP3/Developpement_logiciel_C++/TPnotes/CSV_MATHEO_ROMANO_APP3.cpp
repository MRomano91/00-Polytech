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



struct Student {
    std::string Firstname ;
    std::string Lastname ;
    float note_ex1 ;
    float note_ex2 ;
    float note_ex3 ;

    float total () const
    {
        return note_ex1 + note_ex2 + note_ex3 ;
    } ;

    std::tuple<int, float> best_grade() const
    {
        float max = -1 ;
        std::vector<float> t = {note_ex1 + note_ex2 + note_ex3 } ;
        int imax = 0 ;
        for (int i = 0 ; i<static_cast<int>(t.size()) ; i++){
            if (t.at(i) > max) { 
                max = t.at(i) ;
                imax = i ;
            }
        }
        auto res = std::make_tuple(imax , max) ;
        return res ;
    };

    std::tuple<int, float> worst_grade() const
    {
        float min = 21 ;
        std::vector<float> t = {note_ex1 + note_ex2 + note_ex3 } ;
        int imin = 0 ;
        for (int i = 0 ; i<static_cast<int>(t.size()) ; i++){
            if (t.at(i) < min) { 
                min = t.at(i) ;
                imin = i ;
            }
        }
        auto res = std::make_tuple(imin , min) ;
        return res ;
    };
};


std::istream& operator>>(std::istream &is , std::string &s){
    is >> s ;
  return is;
}

std::vector<Student> parse_csv(const std::string& filename){
    std::vector<Student> res = {};
    std::ifstream in(filename);
    if (!in) {std::cout <<"Error : Impossible d'ouvrir le fichier: " + filename + "\n";}

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {continue;};
        
        std::string delim = "," ;
        while (line.find(delim) != std::string::npos){
            line.replace(line.find( delim ),delim.length()," ");
        }
        std::istringstream iss(line);
        std::string Firstname ;
        std::string Lastname ;
        float note_ex1 ;
        float note_ex2 ;
        float note_ex3 ;
        iss >> Firstname >> Lastname >> note_ex1 >> note_ex2 >> note_ex3 ;
        
        Student s = {Firstname , Lastname , note_ex1 , note_ex2 , note_ex2};
        res.push_back(s);
    }
    return res ;
};

Student best_student(std::vector<Student> vec){
    float max ;
    Student res ; 
    for(auto st : vec){
        std::tuple b = st.best_grade();
        if (max < std::get<1>(b)){
            max = std::get<1>(b) ;
            res = st ;
        }
    }
    return res ;
};

Student worst_student(std::vector<Student> vec){
    float min ;
    Student res ; 
    for(auto st : vec){
        std::tuple b = st.worst_grade();
        if (min > std::get<1>(b)){
            min = std::get<1>(b) ;
            res = st ;
        }
    }
    return res ;
};

std::vector<float> table_note (std::vector<Student> _class){
    std::vector<float> vres = {} ;
    for(auto st : _class){
        vres.push_back(st.note_ex1) ; 
        vres.push_back(st.note_ex2) ;
        vres.push_back(st.note_ex3) ;
    }
    return vres ;
}

std::vector<float> table_law_note (std::vector<Student> _class){
    std::vector<float> vres = {} ;
    for(auto st : _class){
        vres.push_back(std::get<1>(st.worst_grade())) ;
    }
    return vres ;
}

float avg(std::vector<Student> _class){
    std::vector<float> vres = table_note(_class) ;
    float res = 0 ;
    float nb = 0.0 ;
    res = std::accumulate(vres.begin(), vres.end(), 0) ;
    res = res / nb ;
}

float med(std::vector<Student> _class){
    std::vector<float> vres = table_note(_class) ;
    std::sort(vres.begin(),vres.end()) ;
    return vres.at(static_cast<int>(vres.size()/2)) ;
}

int passing_students (std::vector<Student> _class){
    std::vector<float> vres = table_law_note(_class) ;
    std::sort(vres.begin(),vres.end()) ;
    while(vres[0] == 0){
        vres.erase(vres.begin());
    }
    return vres.size() ;
}

int main(){
    return 0 ;
}