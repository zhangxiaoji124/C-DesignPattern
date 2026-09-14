//
// Created by zhangxiaoji on 2026/9/14.
//
//工厂方法模式与简单工厂模式的区别:简单工厂模式中，工厂类负责所有产品的创建，而工厂方法模式中，工厂类只负责创建一种产品，而具体的产品创建由子类完成。
#include<iostream>
#include<string>
#include<memory>
#include<windows.h>
using namespace std;
class Leifeng {
public:
    void Sweep(){
        std::cout<<"扫地"<<std::endl;
    }
    void Wash(){
        std::cout<<"洗衣服"<<std::endl;
    }
    void Carry(){
        std::cout<<"搬重物"<<std::endl;
    }
};
class Student:public Leifeng {
};
class Volunteer:public Leifeng {

};
class simpleFactory{
public:
     virtual ~simpleFactory(){}
     virtual shared_ptr<Leifeng>createLeifeng()=0;
};
class StudentFactory:simpleFactory{
private:
    string name;
public:
    shared_ptr<Leifeng> createLeifeng() override{
        return make_shared<Student>();
    }
};

class VolunteerFactory:simpleFactory{
private:
    string name;
public:
    shared_ptr<Leifeng> createLeifeng() {
        return make_shared<Volunteer>();
    }
};
int main(){
    SetConsoleOutputCP(65001);
    shared_ptr<Leifeng>student1=StudentFactory().createLeifeng();
    cout<<"student1作为大学生做的事情:"<<endl;
    student1->Sweep();
    student1->Wash();
    shared_ptr<Leifeng>student2=VolunteerFactory().createLeifeng();
    cout<<"student2作为志愿者做的事情:"<<endl;
    student2->Sweep();
    student2->Wash();
    return 0;
}