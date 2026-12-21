/*  507. Perfect Number (Easy / MidLevel - Math)
A perfect number is a positive integer that is equal to the sum of its positive
divisors, excluding the number itself. A divisor of an integer x is an integer
that can divide x evenly.

Given an integer `num`, return true if `num` is a perfect number, otherwise
return false.


Example 1:
    Input: num = 28
    Output: true
    Explanation: 28 = 1 + 2 + 4 + 7 + 14
    1, 2, 4, 7, 14 are all divisors of 28

Example 2:
    Input: num = 7
    Output: false

Constraint:
    1 <= num  <= 10^8
*/

class Solution {
public:
  bool checkPerfectNumber(int num) {
    if (num == 1)
      return false;
    int sum = 0;
    // Divisors come in pairs (i, num / i), so only check up to sqrt(num).
    // O(sqrt(n)) time, O(1) space.
    for (int i = 1; i <= num / i; i++) {
      if (num % i == 0) {
        sum += i;
        if (i != 1 && num / i != i) {
          sum += num / i;
        }
      }
    }
    return sum == num;
  }
};

/*
Local Test Main (add #include <iostream>):

int main() {
  int test1 = 28;
  std::cout << std::boolalpha << Solution().checkPerfectNumber(test1) << "\n";

  int testX = 1;
  std::cout << std::boolalpha << Solution().checkPerfectNumber(testX) << "\n";

  return 0;
}
*/