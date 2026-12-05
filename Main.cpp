#include "randomNumber.h"
#include "ResistorColour.hpp"
#include "Timer.hpp"
#include "AnswerChecker.hpp"
#include <iostream>
#include <limits>
#include <string>

 double difficulty = 0;

const int TIME_LIMIT = 60;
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
    if (AnswerChecker::parse(line,ignored))
      return line;

    std::cout << "Didn't understand that one. Make sure you use a number like 220, 4.7k or 1M9.\n";
  }
}
int main()
{

  do
  {
    std::cout << "Do you want to use 3 or 4 bands?\n";
     if(!(std::cin >> difficulty))
     {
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

  std::cout << "\nYou have " << TIME_LIMIT << " seconds.\n" << "Answer within " << BONUS_TIME_AVAILABLE << "s for " << bonusPerSecond << " bonus points per seconds still remaining!\n";

  Timer gameTimer(TIME_LIMIT);
  gameTimer.start();

  while (!gameTimer.timeLimitReached())
  {
    question++;
    RandomNumberGenerator resistor;

    std::cout << "\n Question: " << question << '\n' << " Score: " << score << '\n' << " Time Left: " << gameTimer.secondsLeft() << "s\n";

    std::cout << "Band 1: " << colour::getColour(resistor.getFirstBand()) << '\n';
    std::cout << "Band 2: " << colour::getColour(resistor.getSecondBand()) << '\n';
    
    if (bands ==  4 )
    {
      std::cout << "Band 3: " << colour::getColour(resistor.getThirdBand()) << '\n';

    }
    std::cout << "Multiplier: " << colour::getColour(resistor.getMultiplierBand()) << '\n';

    Timer answerTimer(BONUS_TIME_AVAILABLE);

    answerTimer.start();

    std::string answer = readAnswer();

    if (gameTimer.timeLimitReached()){
      std::cout << "Too late that answer doesnt count\n";
      break;
    }
    answered++;

    if (AnswerChecker::check(answer, resistor.getTotal(bands)))
    {
      int bonus = answerTimer.secondsLeft() * bonusPerSecond;

      score += POINTS_PER_CORRECT + bonus;

      correctAnswers++;

      std::cout << "Correct!\n " << POINTS_PER_CORRECT << " Points +" << bonus << " speed_bonus\n";

    }
    else
    {
      std::cout << "Wrong!!! It was " << resistor.getTotal(bands) << " ohms\n";

    }
  }
  std::cout << "----------\nTime is up!----------\n----------Game Over----------\n";
  std::cout << "Correct Answers : " << correctAnswers << "/" << answered << '\n';
  std::cout << "Final score: " << score << '\n';
  

  return 0;

}
