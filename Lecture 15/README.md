# what is command pattern ? 
a behavioral design pattern that turns a request or action into a standalone object (encapsulates the request )
basically we have an object and send request to that object to do something , so we are here trying to encapsulate that request (not the reciever object also not the sending object )as an object thereby letting you parameterize other object with different request queue or log request or support redo/undo operation

This object contains everything needed to perform the action—such as the target object, the method to call, and the required parameters. By wrapping requests as objects, you separate the code that triggers an operation from the code that executes it.


## where ? 
Whenever a problem mentions “undo,” “transaction history,” “replay,” or “queue of operations,” Command is the pattern. Payment wallets, text editors, and task schedulers all benefit from it.