#pragma once

#include <cctype>
#include <cmath>
#include <string>

class AnswerChecker
{
  public:
   static bool check(const std::string &input, long long answer) //
          {
            double value = 0; //storage place
            return Simplify(input,value) && std::llround(value) == answer;
          }
   static bool Simplify(const std::string &text, double &result)
  {
    std::string cleanedAnswer;     ///storage place for my answer
    for (char c : text)
    {
      if (std::isspace(static_cast<unsigned char>(c)))
        continue;

      if (c == 'M') // M is for mega so gotta keep
        cleanedAnswer += 'M';
      else
         cleanedAnswer += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    for (const std::string end : {"ohms","ohm","\xCE\xA9","r"})// the random number represent the omega.
    {
      bool endsWithLetter = cleanedAnswer.size() > end.size() && cleanedAnswer.compare(cleanedAnswer.size() - end.size(), end.size(), end) == 0;

      if (endsWithLetter)
      {
        cleanedAnswer.erase(cleanedAnswer.size() - end.size());
        break;
      }
    }
    if (cleanedAnswer.empty())
      return false;

    double SIUnit = 1;
    size_t letterPosition = cleanedAnswer.find_first_of("kmM");
    if (letterPosition != std::string::npos)
    {
     SIUnit = (cleanedAnswer[letterPosition] == 'k') ? 1e3 : 1e6;

      std::string before = cleanedAnswer.substr(0, letterPosition);
      std::string after = cleanedAnswer.substr(letterPosition + 1);

      if (before.empty())
        return false;   /// if someone writes 'k700' we aint accepting that

      bool noDecimal = before.find('.') ==std::string::npos && after.find('.') == std::string::npos;

      if (after.empty())
        cleanedAnswer = before;

      else if (noDecimal)
          cleanedAnswer = before + '.' + after;
      else
        return false;
    }

    if (cleanedAnswer.find_first_not_of("0123456789.") != std::string::npos)
       return false;

    try
    {
      size_t used = 0;

      double value =std::stod(cleanedAnswer, &used);

      if (used != cleanedAnswer.size())
         return false;

      result = value * SIUnit;

      return true;
    }

    catch (...)
    {
      return false;
    }

  }
};  
