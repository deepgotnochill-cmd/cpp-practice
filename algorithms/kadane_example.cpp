#include <algorithm>
#include <vector>
#include <cassert>

long long maxSubarray(const std::vector<int>& a) {
    if (a.empty()) return 0;

    long long current = a[0], best = a[0];

    for (size_t i = 1; i < a.size(); ++i) {
        current = std::max((long long)a[i], current + a[i]);
        best = std::max(best, current);
    }
    return best;
}

int main() {
    assert(maxSubarray({-2,1,-3,4,-1,2,1,-5,4}) == 6);
    assert(maxSubarray({-5,-2,-8}) == -2);
    assert(maxSubarray({7}) == 7);
    assert(maxSubarray({}) == 0);
}
