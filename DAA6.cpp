#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;
struct Item {
int weight;
int utility;
bool perishable;
};
// Comparator for greedy ratio
bool cmpRatio(const Item &a, const Item &b) {
double r1 = (double)a.utility / a.weight;
double r2 = (double)b.utility / b.weight;
return r1 > r2;
}
// ----------------------
// Dynamic Programming (Optimal 0/1 Knapsack)
// ----------------------
int knapsackDP(const vector<Item>& items, int W, vector<int>& chosenItems) {
int N = items.size();
vector<vector<int>> dp(N + 1, vector<int>(W + 1, 0));
for (int i = 1; i <= N; ++i) {
int wt = items[i - 1].weight;
int val = items[i - 1].utility;
for (int w = 0; w <= W; ++w) {
if (wt <= w)
dp[i][w] = max(dp[i - 1][w], dp[i - 1][w - wt] + val);
else
dp[i][w] = dp[i - 1][w];
}
}
chosenItems.clear();
int w = W;
for (int i = N; i > 0; --i) {
if (dp[i][w] != dp[i - 1][w]) {
chosenItems.push_back(i - 1);
w -= items[i - 1].weight;
}
}
reverse(chosenItems.begin(), chosenItems.end());
return dp[N][W];
}

// ----------------------
// Greedy heuristic using utility/weight ratio
// ----------------------
double knapsackGreedy(const vector<Item>& items, int W, vector<int>& chosenItems) {
double totalUtility = 0.0;
int totalWeight = 0;
chosenItems.clear();
vector<int> indices(items.size());
for (int i = 0; i < (int)items.size(); ++i) indices[i] = i;
sort(indices.begin(), indices.end(), [&](int a, int b) {
return (double)items[a].utility / items[a].weight >
(double)items[b].utility / items[b].weight;
});
for (int i : indices) {
if (totalWeight + items[i].weight <= W) {
totalWeight += items[i].weight;
totalUtility += items[i].utility;
chosenItems.push_back(i);
}
}
cout << "Total weight used (Greedy): " << totalWeight << " / " << W << "\n";
return totalUtility;
}
// ----------------------
// Main Function
// ----------------------
int main() {
int N, W;
cout << "Enter number of item types and truck capacity (weight): ";
cin >> N >> W;
vector<Item> items(N);
cout << "Enter weight, utility and perishable(1=Yes, 0=No) for each item:\n";
for (int i = 0; i < N; ++i) {
int w, u, p;
cin >> w >> u >> p;
items[i] = {w, u, (bool)p};
}
// Copy for greedy approach (boost perishable utilities)
vector<Item> prioritizedItems = items;
for (auto &item : prioritizedItems) {
if (item.perishable)
item.utility = int(item.utility * 1.2); // 20% bonus
}

vector<int> chosenGreedy, chosenDP;
double greedyUtility = knapsackGreedy(prioritizedItems, W, chosenGreedy);
int dpUtility = knapsackDP(items, W, chosenDP);
cout << fixed << setprecision(2);
cout << "\n---------------------------------\n";
cout << "Greedy Approach (with 20% bonus for perishables)\n";
cout << "Total Utility: " << greedyUtility << "\nChosen items (indexes): ";
for (int i : chosenGreedy) cout << i << " ";
cout << "\n";
cout << "\nDynamic Programming (Optimal Solution)\n";
cout << "Total Utility: " << dpUtility << "\nChosen items (indexes): ";
for (int i : chosenDP) cout << i << " ";
cout << "\n---------------------------------\n";
return 0;
}