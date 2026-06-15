#include <iostream>
#include <sstream>

enum class Priority{
    EASY,
    MEDIUM,
    HARD,
    CRITICAL
};//

struct Patient{
    std::string name;
    size_t time;
    Priority priority;
};//

template <class T>
struct Node{
    T data;
    Node* next=nullptr; 
};//

template <class T>
struct Stack{
    Node<T>* top=nullptr;
    size_t size=0; 
};//

bool IsHigherPriority(const Patient& p1, const Patient& p2){
    if(p1.priority!=p2.priority)return p1.priority>p2.priority;

    return p1.time<p2.time;
}//

Priority StrToPrior(const std::string& str){
    if(str=="EASY") return Priority::EASY;
    if(str=="MEDIUM") return Priority::MEDIUM;
    if(str=="HARD") return Priority::HARD;
    if(str=="CRITICAL") return Priority::CRITICAL;

}//

std::string PriorToStr(const Priority& prior){
    if(prior==Priority::EASY) return "EASY";
    if(prior==Priority::MEDIUM) return "MEDIUM";
    if(prior==Priority::HARD) return "HARD";
    if(prior==Priority::CRITICAL) return "CRITICAL";
}//

void StrToPat(const std::string& str, Patient& p){
    std::string buff;
    std::stringstream ss(str);
    ss>>p.name>>p.time>>buff;
    p.priority=StrToPrior(buff);
}//

template<class T>
void push(Stack<T>& s,const T& a){
    Node<T>* Newnode=new Node<T>{a,s.top};
    if(s.top!=nullptr){      
        Node<T>* BuffPtr=nullptr;
        while(!IsHigherPriority(a,Newnode->next->data)){
            BuffPtr=Newnode->next;
            Newnode->next=Newnode->next->next;
        }
        BuffPtr->next=Newnode;
    }
    else s.top=Newnode;

    s.size+=1;    
    /* Stack<T> sBuff_.top=s.top;
    Stack<T> _sBuff.top=nullptr;
    while(!IsHigherPriority(a,sBuff_.top->data)){
        _sBuff.top=sBuff_.top;
        sBuff_.top=sBuff_.top.next;
    }
    Node<T>* Newnode=new Node<T>{a,sbuff_.top};
    _sBuff.top->next=Newnode;*/
}

template <class T>
T pop(Stack<T>&s){
    T a=s.top->data;
    Node<T>* ptr=s.top->next;
    delete s.top->data;
    s.top=ptr;
    s.size-=1;
    return a;
}

void PriorSort(size_t n, std::string& str, Stack<Patient> s){
    for(int i=0;i<n;++i){
        Patient p;
        StrToPat(str,p);
        push(s, p);
    }
}

void PatToStr(std::string str,const Patient& p){
    std::stringstream ss(str);
    std::string buff=PriorToStr(p.priority);
    ss<<p.name<<' '<<p.time<<' '<<buff<<'\n';
    
}

void QueueToStr(size_t n, Stack<Patient>& s, std::string& str){
    for(int i=0; i<n;++i){
        PatToStr(str,pop(s));
    }
}

