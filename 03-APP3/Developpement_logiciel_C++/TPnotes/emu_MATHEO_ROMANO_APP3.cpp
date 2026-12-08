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

struct context {
    std::stack<int> stack;
    std::vector<std::string> mnemonics = {"add" , "sub" , "mul" , "div" , "neg" , "print" , "dup" , "pop" , "swap" , "over"} ;

    void add (){
        int a = stack.top() ;
        stack.pop() ;
        int b = stack.top();
        stack.pop();
        stack.push(a+b);
    }
    void sub (){
        int a = stack.top() ;
        stack.pop() ;
        int b = stack.top();
        stack.pop();
        stack.push(b-a);
    }
    void mult (){
        int a = stack.top() ;
        stack.pop() ;
        int b = stack.top();
        stack.pop();
        stack.push(a*b);
    }
    void div (){
        int a = stack.top() ;
        stack.pop() ;
        int b = stack.top();
        stack.pop();
        stack.push(static_cast<int>(b/a));
    }
    void neg (){
        int a = stack.top() ;
        stack.pop() ;
        stack.push(-a);
    }
    void print(){
        std::cout<<stack.top()<<std::endl;
        stack.pop();
    }
    
    void dup(){
        stack.push(stack.top());
    }
    void pop(){
        stack.top();
    }
    void swap (){
        int a = stack.top() ;
        stack.pop() ;
        int b = stack.top();
        stack.pop();
        stack.push(a);
        stack.push(b);
    }
    void over(){
        int a = stack.top() ;
        stack.pop() ;
        int b = stack.top();
        stack.push(a);
        stack.push(b);
    }

    void execute(const std::string& instr){
        int test_nb ;
        std::istringstream iss(instr);
        if(iss >> test_nb){
            stack.push(test_nb) ;
        }
        std::string mnemonic = "Error" ;
        for(auto op : mnemonics){
            if(instr == op){
                mnemonic = instr ;
                break ;
            }
        }
        if (mnemonic == "Error"){
            std::cout<< mnemonic << std::endl ;
        }
        //je voudrais remplacer le vector et le switch case par une map de fonction, je n'est pas trouvé la syntax.
        else {
            if(mnemonic == "add"){add();}
            if(mnemonic == "sub"){sub();}
            if(mnemonic == "mult"){mult();}
            if(mnemonic == "div"){div();}
            if(mnemonic == "print"){print();}
            if(mnemonic == "dup"){dup();}
            if(mnemonic == "pop"){pop();}
            if(mnemonic == "add"){swap();}
            if(mnemonic == "over"){over();}
        }

    }

    void run(std::string filename){
        std::ifstream in(filename);
        if (!in) {std::cout <<"Error : Impossible d'ouvrir le fichier: " + filename +" \n";}

        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) {continue;};
            execute(line);
        }
    }
};




int main (){
    context c ;
    c.run("test.txt");
    return 0 ;
}

