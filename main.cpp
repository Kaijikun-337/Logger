#include <iostream>
#include <thread>

#include "Logger.h"

void threadWork ( int threadId ) {
    Logger& logger = Logger::getInstance ();
    logger.log ( INFO, "Thread " + std::to_string ( threadId ) + " started" );
    logger.log ( WARNING, "Thread " + std::to_string ( threadId ) + " working" );
    logger.log ( ERROR, "Thread " + std::to_string ( threadId ) + " done" );
}

int main () {
    std::thread t1 ( threadWork, 1 );
    std::thread t2 ( threadWork, 2 );
    std::thread t3 ( threadWork, 3 );

    t1.join ();
    t2.join ();
    t3.join ();

    return 0;
}