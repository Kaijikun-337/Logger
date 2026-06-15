#include <ctime>
#include <fstream>
#include <mutex>
#include <string>

enum LogLevels { INFO, ERROR, WARNING };

class Logger {
   private:
    std::ofstream fileWrite;
    std::mutex mt;
    Logger () : fileWrite ( "Log.txt", std::ios::app ) {}

   public:
    Logger ( const Logger& ) = delete;
    Logger& operator= ( const Logger& ) = delete;

    static Logger& getInstance () {
        static Logger instance;
        return instance;
    }

    void log ( LogLevels log, const std::string& message ) {
        std::lock_guard<std::mutex> guard ( mt );
        const char* logNum[] = { "INFO", "ERROR", "WARNING" };
        time_t now = time ( nullptr );
        std::string timeStr = ctime ( &now );
        timeStr.pop_back ();
        fileWrite << "[" << timeStr << "] [" << logNum[ log ] << "] " << message << '\n';
    }

    ~Logger () { fileWrite.close (); }
};