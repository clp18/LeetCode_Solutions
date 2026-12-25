/* 200. Number of Islands (Medium /
Array - Depth-First Search - Breadth-First Search - Union-Find - Matrix)
Given an m x n 2D binary grid grid which represents a map of '1's (land) and
'0's (water), return the number of islands.

An island is surrounded by water and is formed by connecting adjacent lands
horizontally or vertically. You may assume all four edges of the grid are all
surrounded by water.



Example 1:
    Input: grid = [
    ["1","1","1","1","0"],
    ["1","1","0","1","0"],
    ["1","1","0","0","0"],
    ["0","0","0","0","0"]
    ]

    Output: 1

Example 2:
    Input: grid = [
    ["1","1","0","0","0"],
    ["1","1","0","0","0"],
    ["0","0","1","0","0"],
    ["0","0","0","1","1"]
    ]

    Output: 3


Constraints:
    m == grid.length
    n == grid[i].length
    1 <= m, n <= 300
    grid[i][j] is '0' or '1' // Developer Note: char not int
*/

#include <stack>   // std::stack
#include <utility> // std::pair
#include <vector>  // std::vector

class Solution_Recursion {
public:
  int numIslands(std::vector<std::vector<char>> &grid) {
    // validate constrating in production code
    int numIslands = 0;

    // Sink Island inplace
    for (size_t row = 0; row < grid.size(); row++) {
      for (size_t col = 0; col < grid[row].size(); col++) {
        if (grid[row][col] == land) {
          numIslands++;
          sinkIsland(grid, row, col);
        }
      }
    }
    return numIslands;
  }

private:
  static constexpr char water = '0';
  static constexpr char land = '1';

  static void sinkIsland(std::vector<std::vector<char>> &grid,
                         const size_t current_row, const size_t current_col) {
    grid[current_row][current_col] = water;

    // Right
    if ((current_col < grid[current_row].size() - 1) &&
        grid[current_row][current_col + 1] == land) {
      sinkIsland(grid, current_row, current_col + 1);
    }
    // Down
    if ((current_row < grid.size() - 1) &&
        grid[current_row + 1][current_col] == land) {
      sinkIsland(grid, current_row + 1, current_col);
    }
    // Left
    if ((current_col != 0) && grid[current_row][current_col - 1] == land) {
      sinkIsland(grid, current_row, current_col - 1);
    }
    // Up
    if ((current_row != 0) && grid[current_row - 1][current_col] == land) {
      sinkIsland(grid, current_row - 1, current_col);
    }
  }
};

class Solution_Heap {
public:
  int numIslands(std::vector<std::vector<char>> &grid) {
    int numIslands = 0;
    // Sink Island inplace
    for (size_t row = 0; row < grid.size(); row++) {
      for (size_t col = 0; col < grid[row].size(); col++) {
        if (grid[row][col] == land) {
          numIslands++;
          sinkIsland(grid, row, col);
        }
      }
    }
    return numIslands;
  }

private:
  static constexpr char water = '0';
  static constexpr char land = '1';
  static void sinkIsland(std::vector<std::vector<char>> &grid,
                         size_t current_row, size_t current_col) {
    std::stack<std::pair<std::size_t, std::size_t>> island;
    island.push({current_row, current_col});
    grid[current_row][current_col] = water;

    while (!island.empty()) {
      const auto [row, col] = island.top();
      island.pop();

      // Right
      if ((col < grid[row].size() - 1) && grid[row][col + 1] == land) {
        island.push({row, col + 1});
        grid[row][col + 1] = water;
      }
      // Down
      if ((row < grid.size() - 1) && grid[row + 1][col] == land) {
        island.push({row + 1, col});
        grid[row + 1][col] = water;
      }
      // Left
      if ((col != 0) && grid[row][col - 1] == land) {
        island.push({row, col - 1});
        grid[row][col - 1] = water;
      }
      // Up
      if ((row != 0) && grid[row - 1][col] == land) {
        island.push({row - 1, col});
        grid[row - 1][col] = water;
      }
    }
  }
};

/*
Local Test Main
#include <iostream> // std::cout

int main() {
  std::vector<std::vector<char>> test1 = {{'1', '1', '1', '1', '0'},
                                          {'1', '1', '0', '1', '0'},
                                          {'1', '1', '0', '0', '0'},
                                          {'0', '0', '0', '0', '0'}};
  std::cout << Solution_Recursion().numIslands(test1) << "\n";

  std::vector<std::vector<char>> test2 = {{'1', '1', '0', '0', '0'},
                                          {'1', '1', '0', '0', '0'},
                                          {'0', '0', '1', '0', '0'},
                                          {'0', '0', '0', '1', '1'}};
  std::cout << Solution_Recursion().numIslands(test2) << "\n";

  std::vector<std::vector<char>> testX = {{'0', '1', '0', '1', '0'},
                                          {'1', '1', '0', '0', '0'},
                                          {'0', '0', '1', '0', '1'},
                                          {'1', '0', '1', '1', '1'}};
  std::cout << Solution_Recursion().numIslands(testX) << "\n";

  // Reset the test cases since the Solutions overwrite the test matrix input
  test1 = {{'1', '1', '1', '1', '0'},
           {'1', '1', '0', '1', '0'},
           {'1', '1', '0', '0', '0'},
           {'0', '0', '0', '0', '0'}};
  std::cout << Solution_Heap().numIslands(test1) << "\n";

  test2 = {{'1', '1', '0', '0', '0'},
           {'1', '1', '0', '0', '0'},
           {'0', '0', '1', '0', '0'},
           {'0', '0', '0', '1', '1'}};
  std::cout << Solution_Heap().numIslands(test2) << "\n";

  testX = {{'0', '1', '0', '1', '0'},
           {'1', '1', '0', '0', '0'},
           {'0', '0', '1', '0', '1'},
           {'1', '0', '1', '1', '1'}};
  std::cout << Solution_Heap().numIslands(testX) << "\n";
}
*/
