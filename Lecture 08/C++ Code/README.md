The Strategy design pattern says that you should define a family of algorithms, encapsulate each one into a separate Behaviour class, and make them interchangeable. This allows the algorithm to vary independently from the clients that use it, letting you swap behaviors dynamically at runtime without altering existing code.

mulitple algorithms single behaviour problems


for each algoritm/behaviour fuction we create different class so that we can decide at run time which algorithm is to be used


example : in the robot example instead to giving walkable behaviour to robot we created seperate class for it and now if we want to extend the feature we don't need to change the code so this supports open close pronciple as well


Now if in future we want to intoduce any new kind to behavior like fastTalk,slowTalk we can simply create a concrete implementation for talking behaviour class

key components

Strategy Interface: A common interface that all concrete algorithms must implement. This guarantees that strategies are interchangeable. In this example - Behaviours Interfaces - (talkable,walkable,flyable)

Concrete Strategies: Separate classes that encapsulate the specific, actual logic of each algorithm example : concrete Implementation (Talkable - normalTalk,Notalk) (Walkable - Normalwalk,Nowalk ) (flyable - NormalFly,Nofly)

Context: The class that utilizes a strategy. Instead of implementing the algorithm itself, it delegates the work to a linked strategy object

In this Example: RobotClass just delegates the work to linked strategy object example - Robot class with (new NoTalk(),new NormalWalk(),new NormalFly()) now delegates talk() to NoTalk class , walk() to NormalWalk class and fly() to NormalFly class


Why and When to Use It

The primary purpose of the Strategy pattern is to extract "what varies" from "what stays the same". It saves your codebase from massive, messy conditional statements (like large if-else or switch blocks) by moving behavior out into distinct classes. It is ideal when:

You have multiple ways to do a task and need to select one dynamically at runtime.(multiple algorithms single behaviour)
You want to add new behaviors easily without modifying existing code, adhering to the Open/Closed Principle.
You need to hide the complex, internal data or dependencies of algorithms from the rest of your program.


Real World Example

Strategy Interface: PaymentStrategy with a pay() method.Concrete Strategies: CreditCardPayment, PayPalPayment, and UPIPayment classes. Context: ShoppingCart takes a PaymentStrategy object and delegates the payment process to it. Depending on the user's selection at runtime, the shopping cart swaps the active strategy dynamically