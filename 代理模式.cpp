//
// Created by zhangxiaoji on 2026/9/14.
//
//代理模式:为其他对象提供一种代理以控制对这个对象的访问
//用途:在访问对象时进行一些控制,一个对象在不同的地址空间提供局部代表，隐藏一个对象存在于不同地址空间的事实
//第二种用途是虚拟代理，根据需要创建开销很大的对象，通过它来存放实例化需要很长时间的真实对象
//第三种用途是安全代理，用来控制真实对象的访问权限
//第四种用途是智能代理,调用真实对象时，代理处理另外的事情
//代理模式符合开闭原则：对扩展开放，对修改封闭
#include<iostream>
#include<string>
#include<memory>
#include<windows.h>
//示例：追求者和被追求者
class Behavior{
public:
    virtual void GiveDolls(){
        std::cout<<"送洋娃娃"<<std::endl;
    }
    virtual void GiveRose(){
        std::cout<<"送玫瑰花"<<std::endl;
    }
    virtual void GivePresent(){
        std::cout<<"送礼物"<<std::endl;
    }
};

class SchoolGirl{
private:
    std::string name;
public:
    void set(std::string name){
        this->name=name;
    }
    std::string get(){
        return name;
    }
};

class Pursuit:public Behavior{
private:
    std::string name;
    SchoolGirl sg;
public:
    Pursuit(std::string name,SchoolGirl sg):name(name){
        this->sg=sg;
    }
    void GiveDolls()override{
        std::cout<<name<<"送洋娃娃"<<sg.get()<<std::endl;
    }
    void GiveRose()override{
        std::cout<<name<<"送玫瑰花"<<sg.get()<<std::endl;
    }
    void GivePresent()override{
        std::cout<<name<<"送礼物"<<sg.get()<<std::endl;
    }
};
class Proxy:public Behavior{
    std::unique_ptr<Pursuit>gg;
public:
    Proxy(SchoolGirl sg):gg(std::make_unique<Pursuit>("小明",sg)){};
    void GiveDolls(){
        gg->GiveDolls();
    }
    void GiveRose() {
        gg->GiveRose();
    }
    void GivePresent(){
        gg->GivePresent();
    }
};
int main(){
    SetConsoleOutputCP(65001);
    SchoolGirl sg;
    sg.set("小红");
    Proxy p(sg);
    p.GiveDolls();
    p.GiveRose();
    p.GivePresent();
}