#pragma once
#include <iostream>

#include <random>

class RandomNumberGenerator{
  private:
    int firstBand, secondBand, thirdBand, multiplierBand;

  public:
    RandomNumberGenerator()
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::uniform_int_distribution<> digitRange(0, 9);  
        std::uniform_int_distribution<> firstDigitRange(1,9); //black isnt normally the first band so the first can be excluded
        std::uniform_int_distribution<> multiplierRange(0, 6); //not going up to 10 because the numbers would be outrageously large

        firstBand = firstDigitRange(gen);
        secondBand= digitRange(gen);
        thirdBand = digitRange(gen);
        multiplierBand = multiplierRange(gen);
    }

    int getTotal(int difficulty)
    {  
       int value = (firstBand*10) + secondBand;//add the significant values
        if (difficulty == 4)
         {
          value *= 10;
          value += thirdBand;
         }
         
        for (int i = 0; i < multiplierBand; i++)   // easier in my head to do a for loop after getting a multiplier value between 1 and 6
        {
            //value *= 10; // some change
            value = value * 10;
        }

        return value;
    }

    int getFirstBand()
    {
        return firstBand;
    }

    int getSecondBand()
    {
        return secondBand;
    }
    int getThirdBand()
    {
       return thirdBand;
    }

    int getMultiplierBand()
    {
        return multiplierBand;
    }
};

