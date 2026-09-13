//
// Created by zhangxiaoji on 2026/9/13.
//
#include<iostream>
#include<string>
#include<memory>
#include<windows.h>

class ICanShow{
public:
    virtual void show() = 0;
    virtual ~ICanShow() = default;
};

class Person:public ICanShow{
private:
    std::string name;
    int age;
public:
    Person(std::string n,int a):name(n),age(a){}
    void show(){
        std::cout<<"装饰的是 "<<name<<std::endl;
    }
};

//服饰类
class Finery:public ICanShow{
protected:
    ICanShow *component=nullptr;
public:
    //Finery(Person *p):component(p){};


    void Decorate(ICanShow *p){
        component=p;
    }

    void show() override{
        if(component!=nullptr){
            component->show();
        }
    }
};

//具体服饰类
class TShirts:public Finery{
public:
    void show()override{
        std::cout<<"大Tshirt"<<std::endl;
        Finery::show();
    }
};

class BigTouser:public Finery{
public:
    void show()override{
        std::cout<<"大Touser"<<std::endl;
        Finery::show();
    }
};

int main(){
    SetConsoleOutputCP(65001);
    auto p = std::make_unique<Person>("张三", 20);
    auto f1 = std::make_unique<BigTouser>();
    auto f2 = std::make_unique<TShirts>();

    f1->Decorate(p.get());
    f2->Decorate(f1.get());
    f2->show();
    return 0;
};