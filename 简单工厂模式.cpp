//
// Created by zhangxiaoji on 2026/9/13.
//
#include<iostream>
#include<string>
#include<memory>
#include<windows.h>
using namespace std;
//简易计算器实现(工厂模式)
//工厂模式：定义一个用于创建对象的接口，让子类决定实例化哪一个类。工厂方法使一个类的实例化延迟到其子类。
//用途:主要用于创建对象，隐藏对象的创建过程，降低耦合度
//工厂模式符合开闭原则：对扩展开放，对修改封闭
class Operation{
private:
    double _numberA=0, _numberB=0;
public:
    void setNumberA(int val){
        _numberA=val;
        //return _numberA;
    }

    void setNumberB(int val){
        _numberB=val;
        //return _numberB;
    }
    double getNumberA() const{
        return _numberA;
    }
    double getNumberB() const{
        return _numberB;
    }
    virtual double GetResult(){
        double result=0;
        return result;
    }

    virtual ~Operation()=default;
};

class OperationAdd:public Operation{
public:
    double GetResult() override{
        return  getNumberA()+getNumberB();
    }
};

class OperationSub:public Operation{
public:
    double GetResult() override{
        return getNumberA()-getNumberB();
    }
};

class OperationMul:public Operation{
public:
    double GetResult() override{
        return getNumberA()*getNumberB();
    }
};

class OperationDiv:public Operation{
public:
    double GetResult() override{
        if(getNumberB()==0){
            throw std::string("被除数不为0");
        }
        return getNumberA()/getNumberB();
    }
};

class OperationFactory{
public:
    static unique_ptr<Operation>createOperation(const string&op){
        if(op.empty()){
            throw std::string("操作符不能为空");
        }
        switch(op[0]){
            case '+':
                return make_unique<OperationAdd>();
            case '-':
                return make_unique<OperationSub>();
            case'*':
                return make_unique<OperationMul>();
            case'/':
                return make_unique<OperationDiv>();
            default:
                throw std::string("输入错误");
        }
    }
};

int main(){
    SetConsoleOutputCP(65001);
    try {
        unique_ptr<Operation> oper;
        oper = OperationFactory::createOperation("/");
        oper->setNumberA(10.5);
        oper->setNumberB(1.0);
        cout << oper->GetResult() << endl;
    }catch (const std::string&e){
        cerr<<"运算出错: "<<e<<endl;
    }
}











