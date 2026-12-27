#include<bits/stdc++.h>
using namespace std;


class Button{
    public:
    virtual void click() = 0;
    virtual ~Button() = default;
};
class CheckBox {
    public:
    virtual void check()=0;
    virtual ~CheckBox() = default;
};

class MacButton:public Button{
    public:
    void click() override{
        cout<<"clicked mac button "<<endl;
    }
};

class WindowButton:public Button{
    public:
    void click()override{
        cout<<"clicked windows button"<<endl;
    }
};

class MacCheckBox : public CheckBox{
    public:
    void check()override{
        cout<<"mac checkbox marked "<<endl;
    }
};
class WindowsCheckBox : public CheckBox{
    public:
    void check()override{
        cout<<"windows checkbox marked "<<endl;
    }
};

class UiFactory{
    public:
    virtual unique_ptr<Button> getButton() = 0;
    virtual unique_ptr<CheckBox> getCheckBox() = 0;
    virtual ~UiFactory() = default;
};

class MacUIFactory:public UiFactory{
    public:
    unique_ptr<Button> getButton()override{
        return make_unique<MacButton>();
    }
    unique_ptr<CheckBox> getCheckBox() override{
        return make_unique<MacCheckBox>();
    }
};
class WindowsUiFacotry: public UiFactory{
    public:
    unique_ptr<Button> getButton()override{
        return make_unique<WindowButton>();
    }
    unique_ptr<CheckBox> getCheckBox() override{
        return make_unique<WindowsCheckBox>();
    }
};
unique_ptr<UiFactory> getOSType(){
    int ch ;
    cout<<"which Os Are you Using "<<endl;
    cout<<"1: Mac "<<endl<<"2: Windows"<<endl;
    while (true)
    {
        cin>>ch;
        switch (ch)
        {
        case 1 :
            return make_unique<MacUIFactory>();
        case 2: 
            return make_unique<WindowsUiFacotry>();
        default:
            cout<<"enter valid choice "<<endl;
        }
    }
}

void client( ){
    unique_ptr<UiFactory> factory = getOSType();
    unique_ptr<Button> btn = factory->getButton();
    unique_ptr<CheckBox> chkbox = factory->getCheckBox();
    while(true){
        int ch;
        cout<<"do action "<<endl;
        cout<<"1: click button "<<endl <<"2: toggle check box "<<endl;
        cin>>ch;
        switch (ch)
        {
        case 1:
            btn->click();
            break;
        case 2:
            chkbox->check();
            break;
        default:
            cout<<"Not a valid action exiting .......";
            return;
        }
    }
}
int main(){
    client();
}