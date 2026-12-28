#include<bits/stdc++.h>
using namespace std;
class Observer{
    public:
    string name;
    Observer(string name) {
        this->name = name;
    }
    virtual void getNotification(string stockname , int price) = 0;
};
class MobileApp: public Observer{
    public:
    MobileApp(string name ):Observer(name){
    }
    void getNotification(string stockname,int price){
        cout<<"[MobileApp] "<<name<<" got notified about "<<stockname<<" price changed to "<<price<<endl;
    }
};
class Stock{
    int currPrice;
    string name;
    vector<Observer*> subs;
    public:
    Stock(string name,int price){
        this->currPrice = price;
        this->name = name;
    }
    void addSubs(Observer* subscirber){
        if (find(subs.begin(),subs.end(),subscirber) != subs.end()){
            cout<<"already subscribed "<<endl;
            return;
        }
        subs.push_back(subscirber);
        cout<<subscirber->name<<"  has subscribed to "<<this->name<<endl;
        return;
    }
    void remove(Observer* Observer ){
        if (find(subs.begin(),subs.end(),Observer)==subs.end()){
            cout<<"already not subscribed "<<endl;
            return ;
        }
        auto it = find(subs.begin(),subs.end(),Observer);
        subs.erase(it);
        return;
    }
    void notify(){
        for (auto& subscirbers : this->subs){
            subscirbers->getNotification(this->name,this->currPrice);
        }
    }
    void upatePrice(int newPrice){
        this->currPrice = newPrice;
        this->notify();
    }

};
void appleCode(Stock* apple){
    while(true){
        int ch;
        cout<<"1: update , else : exit"<<endl;
        cin>>ch;
        if (ch==1){
            cout<<"enter new price "<<endl;
            int np; cin>>np;
            apple->upatePrice(np);
        }else return;
    }
}
int main(){
    Observer* aman = new MobileApp("aman");
    Stock* apple = new Stock("Apple",100);
    apple->addSubs(aman);
    appleCode(apple);
}