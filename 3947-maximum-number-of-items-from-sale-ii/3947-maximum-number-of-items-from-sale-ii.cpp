class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        long long cheapest = LLONG_MAX;
        int max_factor = 0;

        // 1. Find the cheapest single item and maximum factor value
        for (const auto& item : items) {
            max_factor = max(max_factor, item[0]);
            cheapest = min(cheapest, (long long)item[1]);
        }

        // 2. Count frequencies of each factor
        vector<int> freq(max_factor + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        // 3. Accumulate counts of multiples for each factor: O(M log M)
        for (int i = 1; i <= max_factor; ++i) {
            if (freq[i] > 0) {
                for (int multiple = 2 * i; multiple <= max_factor; multiple += i) {
                    freq[i] += freq[multiple];
                }
            }
        }

        // 4. Collect profitable "Buy 1 Get 1 Free" pairs (where cost <= 2 * cheapest)
        map<long long, long long> cost_count;
        for (const auto& item : items) {
            int factor = item[0];
            long long cost = item[1];
            // Subtract 1 because an item cannot pair with itself (i != j)
            long long free_options = freq[factor] - 1; 

            if (free_options > 0 && cost <= 2 * cheapest) {
                cost_count[cost] += free_options;
            }
        }

        // 5. Greedily buy the cheapest 2-for-1 deals first
        long long total_items = 0;
        long long rem_budget = budget;

        for (const auto& [cost, count] : cost_count) {
            long long can_buy = min(count, rem_budget / cost);
            total_items += 2 * can_buy;
            rem_budget -= can_buy * cost;
        }

        // 6. Spend any remaining budget on the single cheapest item
        total_items += rem_budget / cheapest;

        return (int)total_items;
    }
};