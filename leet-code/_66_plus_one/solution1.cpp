#include <cmath>
#include <iostream>
#include <vector>

// my solution, not the best one but it works
class Solution1
{
  public:
    std::vector<int> run(std::vector<int> &digits)
    {
      int exp = digits.size() - 1;
      int digitsNum{};

      // constraints
      if (digits.size() < 1 || digits.size() > 100)
      {
        return {};
      }

      for (auto d : digits)
      {
        // constraints
        if (d < 0 || d > 9)
        {
          return {};
        }
        digitsNum += (d * std::pow(10, exp));
        exp--;
      }

      std::cout << "digitsNum " << digitsNum << std::endl;
      int resultNum = digitsNum + 1;
      std::cout << "resultNum " << resultNum << std::endl;

      std::vector<int> result{};
      while (resultNum > 0)
      {
        int digit = resultNum % 10;
        result.insert(result.begin(), digit);
        resultNum /= 10;
      }
      return result;
    }
};
