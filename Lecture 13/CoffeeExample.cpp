#include<bits/stdc++.h>
using namespace std;
// Decorator desing patter example 
class ICoffee{
    public:
    virtual string getDesc()=0;
    virtual int getPrice()=0;
    virtual ~ICoffee() = default;
};

class Expresso:public ICoffee{
    public:
    string getDesc()override{
        return" [ Expresso ] ";
    }
    int getPrice()override{
        return 100;
    }
};
class Cappucino:public ICoffee{
    public:
    string getDesc() override{
        return "[ Cappucino ]";
    }
    int getPrice()override{
        return 150;
    }
};
class Latte:public ICoffee{
    public:
    string getDesc() override{
        return "[ Latte ]";
    }
    int getPrice()override{
        return 200;
    }
};

class IDecorator:public ICoffee{
    public:
    unique_ptr<ICoffee> base;
    IDecorator(unique_ptr<ICoffee> base) {
        this->base = move(base);
    }
    virtual ~IDecorator() = default;
};
class MilkAddOn:public IDecorator{
    public:
    MilkAddOn(unique_ptr<ICoffee> base) : IDecorator(move(base)){

    }
    string getDesc(){
        return base->getDesc() + " + AddOn Milk ";
    }
    int getPrice(){
        return  base->getPrice()+40;
    }
};
class CaramelAddOn:public IDecorator{
    public:
    CaramelAddOn(unique_ptr<ICoffee> base) : IDecorator(move(base)){}
    string getDesc(){
        return  base->getDesc() + " + AddOn Caramel ";
    }
    int getPrice(){
        return base->getPrice()+60;
    }
};

class WhippedCreamAddOn:public IDecorator{
    public:
    WhippedCreamAddOn(unique_ptr<ICoffee> base):IDecorator(move(base)){}
    string getDesc(){
        return  base->getDesc() + " + AddOn WhippedCream";
    }
    int getPrice(){
        return base->getPrice()+100;
    }
};

class CoffeeFactory{
    public:
    static unique_ptr<ICoffee> getBaseCoffee(int base){
        switch (base)
        {
        case 1:
            return make_unique<Expresso>();
        case 2:
            return make_unique<Cappucino>();
        default:
            return make_unique<Latte>();
        }
    }
};
class AddonFactory{
    public:
    static unique_ptr<ICoffee>getAddOn(int choice,unique_ptr<ICoffee> base){
        switch (choice)
        {
        case 1:
            return make_unique<MilkAddOn>(move(base));
        case 2: 
            return make_unique<CaramelAddOn>(move(base));
        case 3:
            return make_unique<WhippedCreamAddOn>(move(base));
        default:
            return nullptr;
        }
    }
};
void client(){
    cout<<"Choose Your Base"<<endl;
    int ch ;
    cout<<"1: Espresso \n 2: Cappucino \n 3:Latte " <<endl;
    cin>>ch;
    unique_ptr<ICoffee> coffee = CoffeeFactory::getBaseCoffee(ch);
    unordered_set<int> addOns;
    while(true){
        int addOnCh;
        cout<<"\n choose AddOns \n 1: Milk \n 2: Caramel \n 3: whippedCream \n 4: No AddOn \n";
        cin>>addOnCh;
        if (addOns.count(addOnCh)) {
            cout<<"Can Add One Add Only One Time "<<endl;
            continue;
        }
        addOns.insert(addOnCh);
        if (addOnCh>=4 || addOnCh < 1) break;
        coffee = AddonFactory::getAddOn(addOnCh,move(coffee));
    }
    while(true){
        int ch;
        cout<<"\n 1: get Description \n 2: get price \n else : exit \n ";
        cin>>ch;
        switch (ch)
        {
        case 1:
            cout<< coffee->getDesc() <<endl;
            break;
        case 2: 
            cout<<"Total : "<<coffee->getPrice()<<endl;;
            break;
        default:
            return;
        }
    }
}

int main(){
    client();
}