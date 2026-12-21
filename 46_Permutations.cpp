/* 46. Permutations (Medium / Array - Backtracking)
Given an array nums of distinct integers, return all the possible permutations.
You can return the answer in any order.

Test Cases provided by LeetCode platform
    Example 1:
        Input: nums = [1,2,3]
        Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]

    Example 2:
        Input: nums = [0,1]
        Output: [[0,1],[1,0]]

    Example 3:
        Input: nums = [1]
        Output: [[1]]

Constraints:
    1 <= nums.length <= 6

    -10 <= nums[i] <= 10

    All the integers of nums are unique.
*/

#include <stdexcept> // std::invalid_argument
#include <utility>   //std::swap
#include <vector>    // std::vector

class Solution {
public:
  std::vector<std::vector<int>> permute(std::vector<int> &nums) {
    validate(nums);
    std::vector<std::vector<int>> output;
    output.push_back({nums[0]});

    for (std::size_t i = 1; i < nums.size(); i++) {
      for (int j = output.size() - 1; j >= 0; j--) {
        output[j].push_back(nums[i]);
        output.push_back(output[j]);
        for (std::size_t c = output[j].size() - 1; c > 0; c--) {
          if (c != output[j].size() - 1)
            output.push_back(output.back());
          std::swap(output.back()[c], output.back()[c - 1]);
        }
      }
    }
    return output;
  }

private:
  static void validate(const std::vector<int> &nums) {
    if (nums.empty()) {
      throw std::invalid_argument("nums length must be >= 1");
    }
  }
};

/*
Local Test Main (C++23, add #include <print>, compile with clang++ -std=c++23):

int main() {
  std::vector<int> testcase1 = {1, 2, 3};
  std::println("{}", testcase1);
  std::println("{}", Solution().permute(testcase1));
}
*/
