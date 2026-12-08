#pragma once
#include "randomNumber.h"
#include "ResistorColour.hpp"
#include <iostream>
#include <array>
#include <string>


#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class Display {
  inline static const std::array<std::string, 10> colourCodes = {
    "\x1b[48;2;0;0;0m", // black
    "\x1b[48;2;139;69;19m", //brown
    "\x1b[48;2;220;20;20m", //red
    "\x1b[48;2;255;140;0m", //orange
    "\x1b[48;2;255;220;0m", //yellow
    "\x1b[48;2;0;160;60m", //green
    "\x1b[48;2;30;90;255m", //blue
    "\x1b[48;2;148;0;211m", //violet
    "\x1b[48;2;128;128;128m", //grey
    "\x1b[48;2;255;255;255m" //white
  };
  inline static const std::string BODY  = "\x1b[48;2;222;196;150m"; //This the beige of the resistor
  inline static const std::string RESET = "\x1b[0m"; // resets terminal colour

public:
  static void enableColours()
  {
    #ifdef _WIN32
           HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
           DWORD mode = 0;
           GetConsoleMode(output,&mode);
           SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    #endif
  }

  static void drawResistor(RandomNumberGenerator &resistor, int bands)
  {
   std::array<int,4> digits ={};
   int count = 0;
   digits[count++] = resistor.getFirstBand();
   digits[count++] = resistor.getSecondBand();
   if (bands == 4)
      {
      digits[count++] = resistor.getThirdBand();
      }
   digits[count++] = resistor.getMultiplierBand();

   for (int row =0; row < 3; row++)
    {
      std::string wire =(row == 1) ? "----" : "    " ;
      std::cout << " " << wire << BODY << " ";

      for(int i =0; i< count; i++)
      {
        if (i == count-1)
          std::cout << " ";

        std::cout << colourCodes.at(digits[i]) << " " << BODY << " ";

      }
      std::cout << RESET << wire << '\n';

    }
  }

  static void showRules(int gameSeconds, int bonusWindow, int bonusPerSecond)
  {
    std::cout << "\n\nYou have " << gameSeconds << " seconds.\n";
    std::cout << "Answer within " << bonusWindow << "s for " << bonusPerSecond << " bonus points per second remaining!\n";
    std::cout << "===============================\n";
  }
  static void showQuestion(int question,int score,int timeLeft,RandomNumberGenerator &resistor,int bands)
  {
    std::cout << "\nQuestion: " << question << "\nScore: " << score << "\nTime left: " << timeLeft << "s\n\n";

    drawResistor(resistor,bands);
    std::cout << '\n';

    std::cout << "Band 1:   " << colour::getColour(resistor.getFirstBand()) << '\n';
    std::cout << "Band 2:   " << colour::getColour(resistor.getSecondBand()) << '\n';
    if (bands == 4)
      std::cout << "Band 3:   " << colour::getColour(resistor.getThirdBand()) << '\n';

    std::cout << "Multiplier:  " << colour::getColour(resistor.getMultiplierBand()) << '\n';
  }
  static void showCorrect(int points, int bonus)
  {
    std::cout << "Correct! +" << points << "\n +" << bonus << " bonus points\n";
  }
  static void showWrong(int total)
  {
    std::cout << "Wrong! It was " << total << " ohms\n";
  }
  static void showTooLate()
  {
    std::cout << "Too late, that one doesn't count. :p \n";
  }
  static void showGameOver(int correctCount,int answered, int score)
  {
    std::cout << "\n========== Game Over ===========\n";
    std::cout << "Correct answers: " <<  correctCount << " / " << answered << '\n';
    std::cout << "Final Score:    " << score << '\n';
    std::cout << "==================================\n";
  }
  static void clearScreen()
  {
    std::cout << "\x1b[2J\x1b[3J\x1b[H" << std::flush; //clear screen
  }
};
