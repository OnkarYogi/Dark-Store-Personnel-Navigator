#include "Knapsack.h"
#include <algorithm>

void Knapsack::solve(const std::vector<Order>& orders,
                     double capacity,
                     std::vector<Order>& loaded,
                     std::vector<Order>& deferred)
{
    int n = (int)orders.size();

    // Multiply by 10 to handle 0.5 kg steps as integers
    int cap = (int)(capacity * 10);

    // dp[i][j] = max profit with first i items and capacity j
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(cap + 1, 0));

    // Fill the DP table
    for (int i = 1; i <= n; i++) {
        int w = (int)(orders[i - 1].weight * 10);
        int p = orders[i - 1].profit;
        for (int j = 0; j <= cap; j++) {
            dp[i][j] = dp[i - 1][j]; // don't pick item i
            if (j >= w)
                dp[i][j] = std::max(dp[i][j], dp[i - 1][j - w] + p);
        }
    }

    // Trace back to find which items were selected
    std::vector<bool> selected(n, false);
    int j = cap;
    for (int i = n; i >= 1; i--) {
        if (dp[i][j] != dp[i - 1][j]) {
            selected[i - 1] = true;
            j -= (int)(orders[i - 1].weight * 10);
        }
    }

    // Split into loaded and deferred
    loaded.clear();
    deferred.clear();
    for (int i = 0; i < n; i++) {
        if (selected[i])
            loaded.push_back(orders[i]);
        else
            deferred.push_back(orders[i]);
    }
}