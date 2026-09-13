//
// Created by zhangxiaoji on 2026/9/13.
//
#include<iostream>
#include<memory>
using namespace std;
//示例：商场收费
//策略模式：定义一系列算法，将每一个算法封装起来，并让他们可以相互替换，本模式让算法独立于使用算法的客户而变化
//策略模式优点：1.算法可以自由切换，2.避免使用多重条件语句，3.扩展性良好
//策略模式符合开闭原则：对扩展开放，对修改封闭
class CashSuper{
public:
    virtual double acceptCash(double money)=0;
    virtual ~CashSuper()=default;
};
class CashNormal:public CashSuper{
public:
    double acceptCash(double money) override{
        return money;
    }
};

class CashReturn:public CashSuper{
private:
    double moneyCondition;
    double moneyReturn;
public:
    CashReturn(double mc,double mr):moneyCondition(mc),moneyReturn(mr){}
    double acceptCash(double money) override{
        if(money>=moneyCondition){
            return money-moneyReturn;
        }else {
            return money;
        }
    }
};

class CashDebate:public CashSuper{
private:
    double moneyDebate;
public:
    CashDebate(double md):moneyDebate(md){}
    double acceptCash(double money) override{
        return money*moneyDebate;
    }
};

class CashContext{
private:
    unique_ptr<CashSuper>cs;
public:
    //传入具体的收费策略
    CashContext(string type){
        if(type=="正常收费"){
            cs=make_unique<CashNormal>();
        }else if(type=="满300返100"){
            cs=make_unique<CashReturn>(300,100);
        }else if(type=="打八折"){
            cs=make_unique<CashDebate>(0.8);
        }
    }
    double getResult(double money){
        return cs->acceptCash(money);
    }
};
int main(){
    CashContext* cc=new CashContext("满300返100");
    cout<<cc->getResult(400)<<endl;
    delete cc;
    return 0;
}
