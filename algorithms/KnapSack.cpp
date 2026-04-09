// ============================================================
//  algorithms/Knapsack.cpp
// ============================================================
#include "Knapsack.h"
#include <algorithm>

void runKnapsack(const std::vector<Order>& orders,
                 double                    capacity,
                 std::vector<Order>&       loaded,
                 std::vector<Order>&       deferred)
{
    int n   = static_cast<int>(orders.size());
    int cap = static_cast<int>(capacity * 10); // scale for 0.5 kg resolution

    // dp[i][j] = max profit using first i items with capacity j*0.1 kg
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(cap + 1, 0));

    for (int i = 1; i <= n; i++) {
        int w = static_cast<int>(orders[i - 1].weight * 10);
        int p = orders[i - 1].profit;
        for (int j = 0; j <= cap; j++) {
            dp[i][j] = dp[i - 1][j];           // skip item i
            if (j >= w)
                dp[i][j] = std::max(dp[i][j], dp[i - 1][j - w] + p);
        }
    }

    // Traceback to find which items were selected
    std::vector<bool> selected(n, false);
    int j = cap;
    for (int i = n; i >= 1; i--) {
        if (dp[i][j] != dp[i - 1][j]) {
            selected[i - 1] = true;
            j -= static_cast<int>(orders[i - 1].weight * 10);
        }
    }

    loaded.clear();
    deferred.clear();
    for (int i = 0; i < n; i++) {
        if (selected[i]) loaded.push_back(orders[i]);
        else             deferred.push_back(orders[i]);
    }
}