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

class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> output;
        output.push_back({nums[0]});

        if (nums.size() == 1){
            return output;
        }

        for (int i = 1; i < nums.size(); i++){
            for (int j = output.size()-1; j >= 0; j--){                
                output[j].push_back(nums[i]);
                output.push_back(output[j]);
                for(int c = output[j].size()-1; c > 0; c--){
                    if (c!=output[j].size()-1)
                        output.push_back(output.back());
                    swap(output.back(), c, c-1);                    
                }                                                              
            }
        }
        return output;        
    }

private:
    void swap (vector<int>& perm, int indexA, int indexB){
        // validate indexA and indexB are in ranges
        if (indexA < 0 || indexB < 0 || indexA >= perm.size() || indexB >= perm.size())
            return;

        int temp = perm[indexA];
        perm[indexA] = perm[indexB];
        perm[indexB] = temp;
        return;
    }
};