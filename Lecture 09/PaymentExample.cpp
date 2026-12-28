#include<bits/stdc++.h>
using namespace std;

// using simple factory method 

class Payment{
    public:
    virtual void pay(double amount)=0;
    virtual ~Payment() = default;
};


class CreditCard:public Payment{
    public:
    void pay(double amount) override{
        cout<<"paying with credit card  (amount :" <<amount<<")"<<endl;
    }
};
 

class UPI:public Payment{
    public:
    void pay(double amount) override{
        cout<<"paying with UPI card (amount :" <<amount<<")"<<endl;
    }
};


enum class PaymentType{
    CreditCard = 1,
    UPI=2
};
class PaymentFactory{
    public:
    unique_ptr<Payment> createPayment(PaymentType type){
        switch (type)
        {
        case PaymentType::CreditCard:
            return make_unique<CreditCard>();
        case PaymentType::UPI:
            return make_unique<UPI>();
        default:
            return nullptr;
        }
    }
};
PaymentType getMethod(){
    int type ;
    cin>>type;
    if (type==1) return PaymentType::CreditCard;
    else if (type ==2 ) return PaymentType::UPI;
}
void client(PaymentFactory& factory){
    PaymentType type ;
    cout<<"select payment method "<<endl;
    cout<<"1:CreditCard"<<endl;
    cout<<"2:UPI"<<endl;
    type = getMethod();
    auto payment = factory.createPayment(type);
    payment->pay(500);
}
int main(){
    PaymentFactory factory ;
    client(factory);
}