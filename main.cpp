#include "funcs.cpp"

int main(){
    Patient p;
    Stack<Patient> s;
    std::string str="Artyom 1 CRITICAL";
    StrToPat(str,p);
    push(s, p);

    std::cout<<s.top->data.name<<' '<<s.top->data.time;

    return 0;
}