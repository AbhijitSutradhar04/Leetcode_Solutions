class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int insertPos = 0;

        // Move all non-zero elements to the front in their original order
        for (int i = 0; i < nums.size(); ++i) {
            if (nums[i] != 0) {
                nums[insertPos++] = nums[i];
            }
        }

        // Fill the remaining trailing positions with 0
        while (insertPos < nums.size()) {
            nums[insertPos++] = 0;
        }
    }
};