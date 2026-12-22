/* 3. Longest Substring Without Repeating Characters
(Medium / Staff - Hash Tables - String - Sliding Window)

Given a string s, find the length of the longest substring without duplicate
characters.


Example 1:
    Input: s = "abcabcbb"
    Output: 3
    Explanation: The answer is "abc", with the length of 3. Note that "bca" and
    "cab" are also correct answers.

Example 2:
    Input: s = "bbbbb"
    Output: 1
    Explanation: The answer is "b", with the length of 1.

Example 3:
    Input: s = "pwwkew"
    Output: 3
    Explanation: The answer is "wke", with the length of 3.
    Notice that the answer must be a substring, "pwke" is a subsequence and not
    a substring.


Constraints:
    0 <= s.length <= 10^5
    s consists of English letters, digits, symbols and spaces.
*/

#include <algorithm> // std::max
#include <array>     // std::array
#include <string>    // std::string

class Solution {
public:
  int lengthOfLongestSubstring(std::string s) {
    int longestLength = 0;
    std::array<int, 256> found;
    found.fill(-1);
    int previousStartIndex = 0;
    int currentLength = 0;

    const int n = static_cast<int>(s.length());
    for (int i = 0; i < n; i++) {
      const auto c = static_cast<unsigned char>(s[i]);
      if (found[c] != -1 && found[c] >= previousStartIndex) {
        longestLength = std::max(currentLength, longestLength);
        previousStartIndex = found[c] + 1;
        currentLength = i - found[c];
      } else {
        currentLength++;
      }
      found[c] = i;
    }
    longestLength = std::max(currentLength, longestLength);
    return longestLength;
  }
};

/*
Local Test Main
*/
#include <iostream> // std::cout

int main() {
  std::string test1 = "abcabcbb";
  std::cout << Solution().lengthOfLongestSubstring(test1) << "\n";

  std::string test2 = "bbbbb";
  std::cout << Solution().lengthOfLongestSubstring(test2) << "\n";

  std::string test3 = "pwwkew";
  std::cout << Solution().lengthOfLongestSubstring(test3) << "\n";

  std::string test4 = "\t";
  std::cout << Solution().lengthOfLongestSubstring(test4) << "\n";
}
//*/