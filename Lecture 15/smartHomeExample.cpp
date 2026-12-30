#include<bits/stdc++.h>
using namespace std;
class Device{
    public:
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual  ~Device() = default;
};
class Light : public Device{
    public:
    void turnOn() override{
        this_thread::sleep_for(500ms);
        cout<<"light Turned On "<<endl;
    }
    void turnOff()override{
        this_thread::sleep_for(500ms);
        cout<<"light Truned off "<<endl;
    }
};
class Fan : public Device{
    public:
    void turnOn() override{
        this_thread::sleep_for(500ms);
        cout<<"Fan Turned On "<<endl;
    }
    void turnOff() override {
        this_thread::sleep_for(500ms);
        cout<<"Fan Truned off "<<endl;
    }
};

class Ac : public Device{
    public:
    void turnOn()override{
        this_thread::sleep_for(500ms);
        cout<<"AC Turned On "<<endl;
    }
    void turnOff()override{
        this_thread::sleep_for(500ms);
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
    virtual void undo() = 0;
    virtual ~Command() =default;
};
class LightCommand:public Command{
    public:
    LightCommand(Device* device) : Command(device) {
    
    }
    void execute() override{
        cout<<"Turning On Light .. .. "<<endl;  // assume each device command is seperate that's why we need to create seperate concrete classes for each device command else we could have directly used base class 
        this->device->turnOn();
    }
    void undo() override{
        cout<<"Turning Off Light "<<endl;
        device->turnOff();
    }
};
class FanCommand:public Command{
    public:
    FanCommand(Device* device):Command(device){

    }
    void execute() override {
        cout<<"Turning On Fan .. .. "<<endl;
        device->turnOn();
    }
    void undo() override{
        cout<<"Turning Off  Fan "<<endl;
        device->turnOff();
    }
};
class AcCommand:public Command{
    public:
    AcCommand(Device* device):Command(device){

    }
    void execute()override {
        cout<<"Turning On Ac .. .. "<<endl;
        device->turnOn();
    }
    void undo()override{
        cout<<"Turning Off Ac"<<endl;
        device->turnOff();
    }
};
class Remote{
    vector<unique_ptr<Command>> Commands;
    stack<Command*> history;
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
        history.push(Commands[ch].get());
    }
    void undoButton(){
        if (history.size()==0) {
            cout<<"Noting to undo "<<endl;
            return;
        }
        history.top()->undo();
        history.pop();
    }
};
void client(Remote* r){
    int ch;
    cout<<"remote buttons are as \n 0: light \n 1: fan \n 2: ac \n 3: undo  \n else: nothing "<<endl;
    while(true){
        cin>>ch;
        if (ch< 0){
            cout<<"quitting "<<endl;
            return;
        }
        if (ch==3){
            r->undoButton();
        }
        else r->pressButton(ch);
    }
}
int main(){
    Remote remote(5);
    unique_ptr<Device> l1 = make_unique<Light>();
    unique_ptr<Device> f1 = make_unique<Fan>();
    unique_ptr<Device> a1 = make_unique<Ac>();
    unique_ptr<Command> lc = make_unique<LightCommand>(l1.get());
    unique_ptr<Command> fc= make_unique<FanCommand>(f1.get());
    unique_ptr<Command> ac = make_unique<AcCommand>(a1.get());
    remote.addCommand(0,move(lc));
    remote.addCommand(1,move(fc));
    remote.addCommand(2,move(ac));
    client(&remote);
}