#include<bits/stdc++.h>
using namespace std;
class Device{
    protected:
    bool isOn;
    public:
    Device(){
        this->isOn = false;
    }
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual  ~Device() = default;
};
class Light : public Device{
    public:
    void turnOn() override{
        if (this->isOn){
            cout<<"light Already On"<<endl;
            return;
        }
        this_thread::sleep_for(500ms);
        this->isOn = true;
        cout<<"light Turned On "<<endl;
    }
    void turnOff()override{
        if (!this->isOn){
            cout<<"light Already OFF"<<endl;
            return;
        }
        this_thread::sleep_for(500ms);
        this->isOn = false;
        cout<<"light Truned off "<<endl;
    }
};
class Fan : public Device{
    public:
    void turnOn() override{
        if (this->isOn){
            cout<<"Fan Already On"<<endl;
            return;
        }
        this_thread::sleep_for(500ms);
        this->isOn = true;
        cout<<"Fan Turned On "<<endl;
    }
    void turnOff() override {
        if (!this->isOn){
            cout<<"Fan Already OFF"<<endl;
            return;
        }
        this_thread::sleep_for(500ms);
        this->isOn = false;
        cout<<"Fan Truned off "<<endl;
    }
};

class Ac : public Device{
    public:
    void turnOn()override{
        if (isOn) {
            cout<<"Ac Already On "<<endl;
            return;
        }
        this_thread::sleep_for(500ms);
        this->isOn = true;
        cout<<"AC Turned On "<<endl;
    }
    void turnOff()override{
        if (!isOn){
            cout<<"Ac Already Off"<<endl;
            return;
        }
        this_thread::sleep_for(500ms);
        this->isOn = false;
        cout<<"AC Truned off "<<endl;
    }
};
class Command{
    protected:
    Device* device;
    public:
    Command(Device* device) {
        this->device = device;
    }
    virtual void execute() = 0;
    // virtual void undo() = 0;
    virtual ~Command() =default;
};
// class LightCommand:public Command{
//     public:
//     LightCommand(Device* device) : Command(device) {
    
//     }
//     void execute() override{
//         cout<<"Turning On Light .. .. "<<endl;  // assume each device command is seperate that's why we need to create seperate concrete classes for each device command else we could have directly used base class 
//         this->device->turnOn();
//     }
//     void undo() override{
//         cout<<"Turning Off Light "<<endl;
//         device->turnOff();
//     }
// };
// class FanCommand:public Command{
//     public:
//     FanCommand(Device* device):Command(device){

//     }
//     void execute() override {
//         cout<<"Turning On Fan .. .. "<<endl;
//         device->turnOn();
//     }
//     void undo() override{
//         cout<<"Turning Off  Fan "<<endl;
//         device->turnOff();
//     }
// };
// class AcCommand:public Command{
//     public:
//     AcCommand(Device* device):Command(device){

//     }
//     void execute()override {
//         cout<<"Turning On Ac .. .. "<<endl;
//         device->turnOn();
//     }
//     void undo()override{
//         cout<<"Turning Off Ac"<<endl;
//         device->turnOff();
//     }
// };


// If all device commands work same 
// like there is no difference in commands of fan , ac , light means there is not extra work we need to do for different device
// in this case there is no need of differnt command classes for each class 

class OnCommand:public Command{
    public:
    OnCommand(Device* device):Command(device){}
    void execute()override{
        this->device->turnOn();
    }
};

class OffCommand:public Command{
    public:
    OffCommand(Device* device):Command(device){}
    void execute()override{
        this->device->turnOff();
    }
};

class Remote{
    vector<unique_ptr<Command>> Commands;
    // stack<Command*> history;
    public:
    Remote(int buttons){
        Commands.resize(buttons);
    }
    void addCommand(int idx,unique_ptr<Command> command){
        Commands[idx] = move(command);
    }
    void pressButton(int ch){
        if (ch<0 || ch>=Commands.size() || Commands[ch]==nullptr){
            cout<<"This Button isn't configured "<<endl;
            return;
        }
        Commands[ch]->execute();
        // history.push(Commands[ch].get());
    }
};
void client(Remote* r){
    int ch;
    cout<<"remote buttons are as \n 0: Fan On \n 1: fan Of \n 2: ac On \n 3: ac Off \n 4: Light ON \n 5: light Off  \n else: nothing "<<endl;
    while(true){
        cin>>ch;
        if (ch< 0){
            cout<<"quitting "<<endl;
            return;
        }
        else r->pressButton(ch);
    }
}
int main(){
    Remote remote(6);
    unique_ptr<Device> l1 = make_unique<Light>();
    unique_ptr<Device> f1 = make_unique<Fan>();
    unique_ptr<Device> a1 = make_unique<Ac>();


    unique_ptr<Command> fO= make_unique<OnCommand>(f1.get());
    unique_ptr<Command> fF= make_unique<OffCommand>(f1.get());
    unique_ptr<Command> aO = make_unique<OnCommand>(a1.get());
    unique_ptr<Command> aF = make_unique<OffCommand>(a1.get());
    unique_ptr<Command> LO = make_unique<OnCommand>(l1.get());
    unique_ptr<Command> LF = make_unique<OffCommand>(l1.get());


    remote.addCommand(0,move(fO));      // fan on 
    remote.addCommand(1,move(fF));      // fan off
    remote.addCommand(2,move(aO));      // ac on 
    remote.addCommand(3,move(aF));      // ac off
    remote.addCommand(4,move(LO));      // light on
    remote.addCommand(5,move(LF));      // light off
    client(&remote);
}