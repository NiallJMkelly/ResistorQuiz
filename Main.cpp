#include "randomNumber.h"
#include "Timer.hpp"
#include "AnswerChecker.hpp"
#include "Display.hpp"
#include <windows.h>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <chrono>

 double difficulty = 0;

const int TIME_LIMIT = 60;
const int DELAY_RULES = 5;
const int DELAY_QUESTIONS = 1500;
const int POINTS_PER_CORRECT = 100;
const int BONUS_TIME_AVAILABLE = 10;
const int BONUS_POINTS_PER_SECOND_3_BANDS = 10;
const int BONUS_POINTS_PER_SECOND_4_BANDS = 20;

std::string readAnswer()
{
  std::string line; // input line stores her
  while(true)
  {
    std::cout << "What's the resisitance?? (e.g. 4700 , 4.7k, 4k7): \n";

    if(!std::getline(std::cin,line))
      return "";

    double ignored = 0;
    if (AnswerChecker::Simplify(line,ignored))
      return line;

    std::cout << "Didn't understand that one. Make sure you use a number like 220, 4.7k or 1M9.\n";
  }
}
#ifdef _WIN32
#endif
void discardPendingInput()
{
#ifdef _WIN32
HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
DWORD mode = 0;

if (input != INVALID_HANDLE_VALUE && GetConsoleMode(input, &mode) && !FlushConsoleInputBuffer(input))
   {
    std::cerr << "Could not clear input buffer. Error code 67 69\n";
   }
#endif
  
}
int main()
{
  Display::enableColours();

  do
  {
    std::cout << "Do you want to use 3 or 4 bands?\n";
     if(!(std::cin >> difficulty))
     {
       if(std::cin.eof()) return 0;
       std::cout << "That's not a numerical figure! You fool!\n";
       std::cin.clear();
       std::cin.ignore(20000,'\n');
     }
     else if(difficulty != 3 && difficulty != 4)
     {
       std::cout << "That's not 3 or 4. Kiddo.\n";
     }


  }while(difficulty != 3 && difficulty != 4);

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
  int bands = static_cast<int>(difficulty);

  int bonusPerSecond = (bands == 4) ? BONUS_POINTS_PER_SECOND_4_BANDS : BONUS_POINTS_PER_SECOND_3_BANDS;
  
  int score = 0;
  int correctAnswers = 0;
  int answered =0;
  int question = 0;
  
  Display::clearScreen();
  Display::showRules(TIME_LIMIT,BONUS_TIME_AVAILABLE,bonusPerSecond);
  
  for (int s = DELAY_RULES;s>0;s--){ //couuntdown before the game starts
    std::cout << "\rStaring in " << s << "..." << std::flush;

    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
  Timer gameTimer(TIME_LIMIT);
  gameTimer.start();

  while (!gameTimer.timeLimitReached())
  {
    discardPendingInput();
    question++;
    RandomNumberGenerator resistor;

    Display::clearScreen();
    Display::showQuestion(question,score,gameTimer.secondsLeft(), resistor, bands);

    Timer answerTimer(BONUS_TIME_AVAILABLE);

    answerTimer.start();

    std::string answer = readAnswer();
    if (std::cin.eof()) break;

    if (gameTimer.timeLimitReached()){
      Display::showTooLate();
      break;
    }
    answered++;

    if (AnswerChecker::check(answer, resistor.getTotal(bands)))
    {
      int bonus = answerTimer.secondsLeft() * bonusPerSecond;

      score += POINTS_PER_CORRECT + bonus;

      correctAnswers++;

      Display::showCorrect(POINTS_PER_CORRECT,bonus);

    }
    else
    {
     Display::showWrong(resistor.getTotal(bands));

    }
    std::cout << std::flush;
    std:: this_thread::sleep_for(std::chrono::milliseconds(DELAY_QUESTIONS));
  }
  Display::showGameOver(correctAnswers,answered,score);

  std::this_thread::sleep_for(std::chrono::seconds(10));

  return 0;

}
