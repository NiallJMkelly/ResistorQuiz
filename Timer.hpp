#pragma once
#include <chrono> // the time library

class Timer{
    int time_limit; // max time allowed

    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();

    public:
      explicit Timer(int limitSeconds) : time_limit(limitSeconds) {}

      void start()
        {
          startTime = std::chrono::steady_clock::now();
        } // looking up the time again im doing this just for ease of use it checks the time on your device
      double passedSeconds() const
        {
            std::chrono::duration<double> taken = std::chrono::steady_clock::now() - startTime;
            return taken.count();
        } // only way i could think of doing this, taking away new time fro old time
       int secondsLeft() const
        {
          int left = time_limit-static_cast<int>(passedSeconds());
          return left > 0 ? left : 0; //unless its zero or under then ignore
        }
        bool timeLimitReached() const
        {
          return passedSeconds() > time_limit;

        }
        int getTimeLimit() const {return time_limit;}

        

  };
