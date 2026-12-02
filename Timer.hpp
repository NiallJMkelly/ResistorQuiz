#pragma once //pragmatically once

#include <chrono>   //for taking time

// Times how long the player takes to answer.
// Start it when the question appears, then check it once they've answered.
class Timer
{
     int limit;
    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();

  public:
    explicit Timer(int limitSeconds) : limit(limitSeconds) {}

    void start()
    {
        startTime = std::chrono::steady_clock::now();  //sets the timer to current time
    }

    double passedSeconds() const
    {
        std::chrono::duration<double> taken = std::chrono::steady_clock::now() - startTime;  // gets current time and less old time
        return taken.count();
    }

    int secondsLeft() const
    {
        int left = limit - static_cast<int>(passedSeconds());
        return left > 0 ? left : 0;     //unless left iss more than zero return 0. otherwise returns remaining time
    }

    bool timeLimitReached() const
    {
        return passedSeconds() > limit;
    }

    int getLimit() const { return limit; }

};
