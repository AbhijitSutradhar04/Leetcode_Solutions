class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        stack<int> st;

        // 1. Subtract the sum of all subarray minimums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] >= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                
                long long count = (long long)(mid - left) * (right - mid);
                totalSum -= nums[mid] * count;
            }
            st.push(i);
        }

        // Clear stack for the next pass
        while (!st.empty()) st.pop();

        // 2. Add the sum of all subarray maximums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] <= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                
                long long count = (long long)(mid - left) * (right - mid);
                totalSum += nums[mid] * count;
            }
            st.push(i);
        }

        return totalSum;
    }
};