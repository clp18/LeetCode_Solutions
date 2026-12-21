/* 56. Merge Intervals (Medium / Arrays - Sorting - Quicksort)
Given an array of intervals where intervals[i] = [starti, endi],
merge all overlapping intervals, and return an array of the non-overlapping
intervals that cover all the intervals in the input.

Example 1:
Input: intervals = [[1,3],[2,6],[8,10],[15,18]]
Output: [[1,6],[8,10],[15,18]]
Explanation: Since intervals [1,3] and [2,6] overlap, merge them into [1,6].

Example 2:
Input: intervals = [[1,4],[4,5]]
Output: [[1,5]]
Explanation: Intervals [1,4] and [4,5] are considered overlapping.

Example 3:
Input: intervals = [[4,7],[1,4]]
Output: [[1,7]]
Explanation: Intervals [1,4] and [4,7] are considered overlapping.

Constraints:
1 <= intervals.length <= 10^4
intervals[i].length == 2
0 <= starti <= endi <= 10^4
*/

#include <algorithm> // std::sort, std::max
#include <stdexcept> // std::invalid_argument
#include <string>    // std::to_string
#include <vector>    // std::vector

class Solution {
public:
  std::vector<std::vector<int>>
  merge(std::vector<std::vector<int>> &intervals) {
    validate(intervals);

    std::sort(intervals.begin(), intervals.end());
    std::vector<std::vector<int>> result = {intervals[0]};
    // C++ 20 Ranges -- for (const auto& element : intervals |
    // std::views::drop(1))
    for (std::size_t i = 1; i < intervals.size(); ++i) {
      if (intervals[i][kStartIndex] <= result.back()[kEndIndex]) {
        result.back()[kEndIndex] =
            std::max(result.back()[kEndIndex], intervals[i][kEndIndex]);
      } else {
        result.push_back(intervals[i]);
      }
    }
    return result;
  }

private:
  static constexpr int kStartIndex = 0;
  static constexpr int kEndIndex = 1;
  static constexpr std::size_t kSize = 2;

  // Validate the constraints
  static void validate(const std::vector<std::vector<int>> &intervals) {
    if (intervals.empty()) {
      throw std::invalid_argument("intervals length must be >= 1");
    }

    for (std::size_t i = 0; i < intervals.size(); ++i) {
      const auto &iv = intervals[i];
      if (iv.size() != kSize) {
        throw std::invalid_argument("intervals[" + std::to_string(i) +
                                    "] must have exactly 2 values");
      }
      if (iv[kStartIndex] > iv[kEndIndex]) {
        throw std::invalid_argument("intervals[" + std::to_string(i) +
                                    "] has start > end");
      }
    }
  }
};

/*
Local Test Main (C++23, add #include <print>, compile with clang++ -std=c++23):

int main() {
  std::vector<std::vector<int>> testcase1 = {{1, 3}, {2, 6}, {8, 10}, {15, 18}};
  std::println("{}", testcase1);
  std::println("{}", Solution().merge(testcase1));
}
*/
