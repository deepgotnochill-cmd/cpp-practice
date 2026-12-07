
#include <bits/stdc++.h>
using namespace std;

// 1. Kadane's Algorithm
long long maxSubarraySum(const vector<int>& a) {
    long long current = a[0];
    long long best = a[0];

    for (int i = 1; i < a.size(); i++) {
        current = max(1LL * a[i], current + a[i]);
        best = max(best, current);
    }

    return best;
}

// 2. Prefix Sum + Hash Map
long long countSubarrays(const vector<int>& a, long long k) {
    unordered_map<long long, long long> freq;
    freq[0] = 1;

    long long prefix = 0, count = 0;

    for (int x : a) {
        prefix += x;

        if (freq.count(prefix - k))
            count += freq[prefix - k];

        freq[prefix]++;
    }

    return count;
}

// 3. Longest Subarray with Sum K
int longestSubarray(const vector<int>& a, long long k) {
    unordered_map<long long, int> first;
    first[0] = -1;

    long long prefix = 0;
    int longest = 0;

    for (int i = 0; i < a.size(); i++) {
        prefix += a[i];

        if (first.count(prefix - k)) {
            longest = max(longest, i - first[prefix - k]);
        }

        if (!first.count(prefix))
            first[prefix] = i;
    }

    return longest;
}

// 4. Sorting + Two Pointers
int countPairs(vector<int> a, long long k) {
    sort(a.begin(), a.end());

    int left = 0;
    int right = (int)a.size() - 1;
    int count = 0;

    while (left < right) {
        long long sum = 1LL * a[left] + a[right];

        if (sum == k) {
            count++;

            int x = a[left];
            int y = a[right];

            while (left < right && a[left] == x)
                left++;

            while (left < right && a[right] == y)
                right--;
        }
        else if (sum < k) {
            left++;
        }
        else {
            right--;
        }
    }

    return count;
}

// 5. Sliding Window
long long maxWindowSum(const vector<int>& a, int w) {
    long long sum = 0;

    for (int i = 0; i < w; i++)
        sum += a[i];

    long long best = sum;

    for (int i = w; i < a.size(); i++) {
        sum += 1LL * a[i] - a[i - w];
        best = max(best, sum);
    }

    return best;
}

// 6. Frequency Mapping
void printFrequency(const vector<int>& a) {
    map<int, int> freq;

    for (int x : a)
        freq[x]++;

    for (auto [value, count] : freq) {
        cout << value << " -> " << count << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;

    cin >> n >> k;

    if (n <= 0)
        return 0;

    vector<int> a(n);

    for (int &x : a)
        cin >> x;

    cout << "Maximum subarray sum: "
         << maxSubarraySum(a) << '\n';

    cout << "Subarrays with sum K: "
         << countSubarrays(a, k) << '\n';

    cout << "Longest subarray with sum K: "
         << longestSubarray(a, k) << '\n';

    cout << "Distinct pairs with sum K: "
         << countPairs(a, k) << '\n';

    if (n >= 3) {
        cout << "Maximum window sum: "
             << maxWindowSum(a, 3) << '\n';
    }

    cout << "\nElement frequencies:\n";
    printFrequency(a);

    return 0;
}
