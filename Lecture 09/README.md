## what is factory pattern ? 

The Factory Pattern is a creational design pattern that provides a way to create objects without exposing the object creation logic directly to the client.

core Idea : Separate object creation from object usage.

### example a notification system 
Without a Factory
```
Notification* notification = null;
if (type == "EMAIL")
    notification = new EmailNotification();
else if (type == "SMS")
    notification = new SMSNotification();
else if (type == "PUSH")
    notification = new PushNotification();

notification->send(message);

```

#### Problems:
- Client knows about concrete classes.
- Object creation logic is coupled to business logic.
- Adding new types requires modifying client code.

With Factory 
``` 
Notification* notification = factory->createNotification(type);
notification->send(message);

```

Now object creation is delegated to a separate component.


## Simple Factory

Simple Factory encapsulates object creation inside a **single factory class**.

It is a commonly used design idiom, although it is not one of the original GoF design patterns.

```
class NotificationFactory {
public:
    static Notification* createNotification(string type) {

        if (type == "EMAIL")
            return new EmailNotification();

        if (type == "SMS")
            return new SMSNotification();

        return nullptr;
    }
};
```

### usage 
```
Notification* notification = NotificationFactory::createNotification("EMAIL");

notification->send("Hello!");
delete notification;

```


### Characteristics
- One factory handles all object creation.
- Factory decides which concrete object to instantiate.
- Usually uses conditional statements or a lookup map.
- Client doesn't directly instantiate concrete classes.


## Factory Method Pattern

Factory Method is a creational design pattern that defines an interface(factory of factory) for creating objects but lets subclasses decide which concrete object to instantiate.

Core idea: Delegate object creation to specialized factory subclasses.

Instead of having one factory responsible for every type, we create a separate factory for each product type.


```
class NotificationFactory {
public:
    virtual Notification* createNotification() = 0;

    void sendNotification(string message) {
        Notification* notification = createNotification();

        notification->send(message);

        delete notification;
    }

    virtual ~NotificationFactory() = default;
};

class EmailFactory : public NotificationFactory {
public:
    Notification* createNotification() override {
        return new EmailNotification();
    }
};

class SMSFactory : public NotificationFactory {
public:
    Notification* createNotification() override {
        return new SMSNotification();
    }
};

```

### usage 
```
    NotificationFactory* factory = new EmailFactory();

    factory->sendNotification("Hello!");

    delete factory;
```


### Why does the parent class have a concrete method? (important)
The parent class can define a common workflow while delegating object creation to subclasses.

ex ; 

sendNotification()      <---- parent do 
       |
       v
createNotification()  <-- Subclass decides
       |
       v
validateMessage()
       |
       v
    send()
       |
       v
logResult()


### benefits 
1. Common workflow is implemented once.
2. Subclasses only provide object creation logic.
3. Avoids duplicating common business logic.
4. Parent controls the overall process.

## TradeOffs b/w simple factory and factory method

**Simple Factory**
Advantages
- Easy to understand and implement.
- Less boilerplate code.
- Fewer classes.
- Centralized object creation.
- Good for small applications with limited product types.

Disadvantages
- Factory becomes responsible for handling every new type.
- Adding new types requires modifying existing factory code.
- Can become difficult to maintain when creation logic grows.
- Can violate the Open/Closed Principle.

**Factory Method**
Advantages
- Follows the Open/Closed Principle more naturally.
- New product types can be introduced through new concrete factories.
- Decouples the client from concrete product creation.
- Supports different object creation strategies.
- Common workflows can be implemented in the parent factory.
Disadvantages
- More classes and inheritance.
- Increased code complexity.
- Can be overengineering for simple use cases.
- Changing creation behavior may require introducing additional factory subclasses.


### Choose Simple Factory when:
- You have a small number of object types.
- Creation logic is straightforward.
- New types are rarely introduced.
- You want to avoid unnecessary abstraction.
### Choose Factory Method when:
- New product types are frequently introduced.
- Different subclasses need different creation strategies.
- You want to extend the system without modifying existing factories.
- Different implementations need a common creation workflow.


## Abstract Factory 
Creates a family of related products through a common factory interface.

ex: You're building a cross-platform GUI application that supports:
- Windows
- macOS
Each operating system has its own family of UI components:
Windows	                        macOS
Windows Button	                Mac Button
Windows Checkbox	            Mac Checkbox
Windows Textbox             	Mac Textbox

define product interfaces
```
class Button {
public:
    virtual void render() = 0;
    virtual ~Button() = default;
};

class Checkbox {
public:
    virtual void render() = 0;
    virtual ~Checkbox() = default;
};
```

 implement concrete products 

 ```
 class WindowsButton : public Button {
public:
    void render() override {
        cout << "Windows Button\n";
    }
};

class MacButton : public Button {
public:
    void render() override {
        cout << "Mac Button\n";
    }
};

class WindowsCheckbox : public Checkbox {
public:
    void render() override {
        cout << "Windows Checkbox\n";
    }
};

class MacCheckbox : public Checkbox {
public:
    void render() override {
        cout << "Mac Checkbox\n";
    }
};
```

Create Abstract Factory 
```
class GUIFactory {
public:
    virtual unique_ptr<Button> createButton() = 0;

    virtual unique_ptr<Checkbox> createCheckbox() = 0;

    virtual ~GUIFactory() = default;
};
```

concrete factories
```
class WindowsFactory : public GUIFactory {
public:
    unique_ptr<Button> createButton() override {
        return make_unique<WindowsButton>();
    }

    unique_ptr<Checkbox> createCheckbox() override {
        return make_unique<WindowsCheckbox>();
    }
};

class MacFactory : public GUIFactory {
public:
    unique_ptr<Button> createButton() override {
        return make_unique<MacButton>();
    }

    unique_ptr<Checkbox> createCheckbox() override {
        return make_unique<MacCheckbox>();
    }
};
```


comparison 


Aspect          	    Factory Method	                    Abstract Factory
Purpose     	        Create one product	                Create families of related products
Main abstraction	    One creation method	                Multiple creation methods
Concrete factory	    Usually creates one product type	Creates multiple related products
Inheritance	            Concrete creators override          Concrete factories implement product creation methods
                        Creation method                                 
Complexity	            Relatively simpler	                More complex
Example	                PDF/Excel exporter	                Windows/macOS UI components


### TradeOffs
                                            Factory Method	                                        Abstract Factory
Adding a new product variant	            Add a new concrete creator	                        Add a new concrete factory
Adding a new product family/member	        Usually straightforward	Requires changing the abstract factory and all concrete factories
Maintaining consistency between related products	    Not its primary purpose	                One of its main benefits
Number of abstractions	                    Fewer	                                            More
Best when	                                One product varies	                            Multiple related products vary together



