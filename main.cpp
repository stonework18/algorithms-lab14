#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace chrono;
struct KnapsackResult {
    int maxValue;
    vector<int> selectedItems;
};
KnapsackResult knapsack1D(int W, const vector<int>& weights, 
    const vector<int>& values, vector<vector<int>>& dpHistory) {
    int n = weights.size();
    vector<int> dp(W + 1, 0); 
    dpHistory.clear(); 
    dpHistory.push_back(dp);
    for (int i = 0; i < n; ++i) { 
        for (int w = W; w >= weights[i]; --w) { 
            dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
        } dpHistory.push_back(dp); 
    }
    KnapsackResult result;
    result.maxValue = dp[W];

    int w = W;
    for (int i = n; i > 0; --i) {
        if (dpHistory[i][w] != dpHistory[i - 1][w]) {
            result.selectedItems.push_back(i - 1); 
            w -= weights[i - 1];
        } 
    } reverse(result.selectedItems.begin(), 
        result.selectedItems.end());
    return result;
} 
int lcsRecursive(const string& X, 
    const string& Y, int i, int j) {
    if (i == 0 || j == 0) return 0;
    if (X[i - 1] == Y[j - 1]) return 1 + 
        lcsRecursive(X, Y, i - 1, j - 1);
    else 
        return max(lcsRecursive(X, Y, i - 1, j), 
            lcsRecursive(X, Y, i, j - 1));
} 
int lcsMemo(const string& X, const string& Y,
    int i, int j, vector<vector<int>>& memo) {
    if (i == 0 || j == 0) return 0; 
    if (memo[i][j] != -1) return memo[i][j]; 
    if (X[i - 1] == Y[j - 1]) { 
        memo[i][j] = 1 + lcsMemo(X, Y, i - 1, j - 1, memo);
    } 
    else {
        memo[i][j] = max(lcsMemo(X, Y, i - 1, j, memo),
            lcsMemo(X, Y, i, j - 1, memo));
    } return memo[i][j];
}
string getLCSFromMemo(const string& X, const string& Y,
    int i, int j, const vector<vector<int>>& memo) {
    string lcs;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs = X[i - 1] + lcs;
            --i; --j;
        }
        else if (memo[i - 1][j] > memo[i][j - 1]) {
            --i;
        }
        else {
            --j;
        }
    } return lcs;
}
int lcsTable(const string& X, const string& Y, vector<vector<int>>& dp) {
    int m = X.length();
    int n = Y.length();
    dp.assign(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    } return dp[m][n];
}
void printTable(const vector<vector<int>>& table) {
    cout << "   ";
    for (size_t j=0;j<table[0].size(); j++)
        cout << setw(4) << j << " ";
    cout << endl;
    for (size_t i = 0; i < table.size(); ++i) {
        cout << setw(4) << i << " ";
        for (size_t j = 0; j < table[i].size(); ++j)
            cout << setw(4) << table[i][j] << " ";
        cout << endl;
    }
}

int main() {

    cout << "1D optimization + recovery\n";

    int N, W;
    cout << "The number of items: "; cin >> N;
    cout << "Backpack capacity: "; cin >> W;

    vector<int> weights(N), values(N);
    for (int i = 0; i < N; ++i) {
        cout << "Subject " << i << ":"; 
        cout << "\n  Weight = "; cin >> weights[i];
        cout << "  Value = "; cin >> values[i];
    }

    vector<vector<int>> dpHistory;
    KnapsackResult knap = knapsack1D(W, weights, values, dpHistory);

    cout << "\nMaximum cost: " << knap.maxValue << endl;
    cout << "Selected items (indexes): ";
    for (int idx : knap.selectedItems) cout << idx << " ";
    cout << endl;

    int totalWeight = 0;
    for (int idx : knap.selectedItems) totalWeight += weights[idx];
    cout << "The weight of the selected items: " << totalWeight << " (from " << W << ")\n";

    cout << "\nDP table (statuses after each item):\n";
    cout << "     ";
    for (int w = 0; w <= W; ++w) cout << setw(4) << w << " ";
    cout << endl;
    for (size_t i = 0; i < dpHistory.size(); ++i) {
        cout << setw(4) << i << " ";
        for (int w = 0; w <= W; ++w)
            cout << setw(4) << dpHistory[i][w] << " ";
        cout << endl;
    }

    cout << "\nLCS (recursion + memoization)\n";
    string X, Y;
    cout << "Line X: "; cin >> X;
    cout << "Line Y: "; cin >> Y;

    int m = X.length(), n = Y.length();
    vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));
    int lenMemo = lcsMemo(X, Y, m, n, memo);
    string lcsStr = getLCSFromMemo(X, Y, m, n, memo);

    cout << "\nLCS length (memorization): " << lenMemo << endl;
    cout << "LCS: " << lcsStr << endl;

    return 0;
}
