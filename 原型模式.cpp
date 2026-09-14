//
// Created by zhangxiaoji on 2026/9/14.
//
//原型模式：用原型实例制定创建对象的种类，并且通过拷贝这些原型创建新的对象
//原型模式是一种创建型设计模式，允许复制现有对象，而无需指定其类。
//原型模式通过复制现有对象来创建新对象，而不是通过构造函数。
//示例修改多份简历
#include<iostream>
#include<windows.h>
#include<string>
using namespace std;

//抽象简历类
class IClone{
private:
    string name;
public:
    IClone(){}
    IClone(string n){
        name=n;
    }
    string getName(){
        return name;
    }
    virtual IClone *clone()=0;
};


class Resume:public IClone{
private:
    string name;
    string sex;
    string age;
    string timeArea;
    string company;
public:
    Resume(string name):name(name){}
    void SetPersonalInfo(string sex,string age){
        this->sex=sex;
        this->age=age;
    }
    void SetWorkExp(string timeArea,string company){
        this->timeArea=timeArea;
        this->company=company;
    }
    void Display(){
        cout<<"姓名："<<name<<endl;
        cout<<"性别："<<sex<<endl;
        cout<<"年龄："<<age<<endl;
        cout<<"工作时间："<<timeArea<<endl;
        cout<<"工作单位："<<company<<endl;
    }
    IClone *clone() {
        return new Resume(*this);
    }
};

int main(){
    SetConsoleOutputCP(65001);
    Resume *r1=new Resume("大鸟");
    r1->SetPersonalInfo("男","29");
    r1->SetWorkExp("1998-2000","XX公司");
    r1->Display();
    Resume *r2=(Resume *)r1->clone();
    r2->SetWorkExp("1998-2006","YY公司");
    r2->Display();
    Resume *r3=(Resume *)r1->clone();
    r3->SetWorkExp("1998-2003","ZZ公司");
    r3->Display();
    return 0;
}