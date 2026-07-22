# Thread-Safe Logger

## What it does
* Writes down any logs into Log.txt file with time stamp, log level (e.g., INFO, WARNING, ERROR), and message itself

## How to build

``g++ -std=c++23 -o logger main.cpp -lpthread``

## How to use

### Sample of how to use it, you can find this snippet in main.cpp
``  Logger& logger = Logger::getInstance ();
    logger.log ( INFO, "Thread " + std::to_string ( threadId ) + " started" );
    logger.log ( WARNING, "Thread " + std::to_string ( threadId ) + " working" );
    logger.log ( ERROR, "Thread " + std::to_string ( threadId ) + " done" );``

## Technical highlights

* Why Singleton? --- Singleton guarantees that only one instance will handle the file and only one mutex is created. Thus, making it thread safe. 
* Why mutex + lock_guard --- guarantees no chaos when multiple instances are working with the same resource
* RAII --- ofstream and lock_guard acquire and free resources automatically. 
