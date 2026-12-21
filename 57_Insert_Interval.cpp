/* 57.Insert Interval (Medium / Array)
You are given an array of non-overlapping intervals intervals where
intervals[i] = [starti, endi] represent the start and the end of the ith
interval and intervals is sorted in ascending order by starti. You are also
given an interval newInterval = [start, end] that represents the start and end
of another interval.

Two intervals are considered overlapping if they share at least one point.

Insert newInterval into intervals such that intervals is still sorted in
ascending order by starti and intervals still does not have any overlapping
intervals (merge overlapping intervals if necessary).

Return intervals after the insertion.

Note: that you don't need to modify intervals in-place. You can make a new array
and return it.

Example 1:
    Input: intervals = [[1,3],[6,9]], newInterval = [2,5]
    Output: [[1,5],[6,9]]

Example 2:
    Input: intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]
    Output: [[1,2],[3,10],[12,16]]
    Explanation: Because the new interval [4,8] overlaps with
    [3,5],[6,7],[8,10].

Constraints:
    0 <= intervals.length <= 10^4

    intervals[i].length == 2

    0 <= starti <= endi <= 10^5

    intervals is sorted by starti in ascending order.

    newInterval.length == 2

    0 <= start <= end <= 10^5
*/

#include <algorithm> // std::max
#include <stdexcept> // std::invalid_argument
#include <string>    // std::to_string
#include <vector>    // std::vector

class Solution {
public:
  std::vector<std::vector<int>> insert(std::vector<std::vector<int>> &intervals,
                                       std::vector<int> &newInterval) {
    validate(intervals, newInterval);

    std::vector<std::vector<int>> result;
    bool newIntervalAdded = false;
    for (std::size_t i = 0; i < intervals.size(); ++i) {
      if (!newIntervalAdded &&
          (newInterval[kStartIndex] <= intervals[i][kStartIndex])) {
        addNewInterval(result, newInterval);
        newIntervalAdded = true;
      }

      if (result.empty()) {
        result.push_back(intervals[i]);
      } else {
        if (intervals[i][kStartIndex] <= result.back()[kEndIndex]) {
          result.back()[kEndIndex] =
              std::max(result.back()[kEndIndex], intervals[i][kEndIndex]);
        } else {
          result.push_back(intervals[i]);
        }
      }
    }

    if (!newIntervalAdded) {
      addNewInterval(result, newInterval);
    }
    return result;
  }

private:
  static constexpr int kStartIndex = 0;
  static constexpr int kEndIndex = 1;
  static constexpr std::size_t kSize = 2;

  // Validate the constraints
  static void validate(const std::vector<std::vector<int>> &intervals,
                       const std::vector<int> &newInterval) {
    // interval validations
    for (std::size_t i = 0; i < intervals.size(); ++i) {
      const auto &iv = intervals[i];
      if (iv.size() != kSize) {
        throw std::invalid_argument("intervals[" + std::to_string(i) +
                                    "] must have exactly " +
                                    std::to_string(kSize) + " values");
      }
      if (iv[kStartIndex] > iv[kEndIndex]) {
        throw std::invalid_argument("intervals[" + std::to_string(i) +
                                    "] has start > end");
      }
    }

    // newInterval validations
    if (newInterval.size() != kSize) {
      throw std::invalid_argument("newInterval length must be " +
                                  std::to_string(kSize));
    }
    if (newInterval[kStartIndex] > newInterval[kEndIndex]) {
      throw std::invalid_argument("newInterval start > end");
    }
  }

  // Add newInterval
  static void addNewInterval(std::vector<std::vector<int>> &result,
                             const std::vector<int> &newInterval) {
    if (result.empty() ||
        (newInterval[kStartIndex] > result.back()[kEndIndex])) {
      result.push_back(newInterval);
    } else {
      result.back()[kEndIndex] =
          std::max(result.back()[kEndIndex], newInterval[kEndIndex]);
    }
  }
};

/* Local Test Main:
#include <iostream>
void printVector(const std::vector<int> &v) {
  std::cout << "[";
  const char *col_sep = "";
  for (const auto &val : v) {
    std::cout << col_sep << val;
    col_sep = ", ";
  }
  std::cout << "]";
  return;
}

void printVectors(const std::vector<std::vector<int>> &v) {
  std::cout << "[";
  const char *row_sep = "";
  for (const auto &row : v) {
    std::cout << row_sep;
    printVector(row);
    row_sep = ", ";
  }
  std::cout << "]\n";
  return;
}

int main() {
  std::vector<std::vector<int>> test2 = {
      {1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
  std::vector<int> test2New = {4, 8};
  printVectors(Solution().insert(test2, test2New));

  std::vector<std::vector<int>> testX = {{1, 5}};
  std::vector<int> testXNew = {6, 8};
  printVectors(Solution().insert(testX, testXNew));
}
*/
