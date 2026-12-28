#include<iostream>
#include<bits/stdc++.h>
using namespace std;

class Singleton {
private:
    static Singleton* instance;

    Singleton(int x) {
        ostringstream oss;
        oss<<x<<" created an instance of singleton classs "<<endl;
        cout<<oss.str();
    }

public:
    static Singleton* getInstance(int x) {
        if(instance == nullptr) {
            instance = new Singleton(x);
        }
        return instance;
    }
};

// Initialize static member
Singleton* Singleton::instance = nullptr;

int main() {
    vector<thread> threads;
    for (int i = 0 ;i < 5;i++){
        thread t1([](int x){
            Singleton::getInstance(x);
        },i);
        threads.push_back(move(t1));
    }
    for (auto& t : threads){
        t.join();
    }
}