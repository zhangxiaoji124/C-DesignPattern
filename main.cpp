//设计模式原则:1.单一职责原则 2.接口隔离原则
// 3。开闭原则:对扩展开放，对修改封闭
// 4。最小知道原则：让用户对我们接口里面的内容知道的越少越好
//学习设计模式：在现有设计模式的基础上扩展代码
//

#include <iostream>
//满足最小知道原则和单一职责原则
class Zooshow{
public:
    Zooshow(int type):_type(type){}
public:
    void show(){
        if(Show0())Playgame();
        Show1();
        Show2();
        Show3();
    }
private:
    void Playgame(){
        std::cout<<"after show(0), playgame"<<std::endl;
    }
    bool Show0(){
        if(_type==1)return true;
        return false;
    }
    void Show1(){
        std::cout<<"show1"<<std::endl;
    }
    void Show2(){
        std::cout<<"show2"<<std::endl;
    }
    void Show3(){
        std::cout<<"show3"<<std::endl;
    }
private:
    int _type;
};
