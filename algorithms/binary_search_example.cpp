#include <iostream>
#include <vector>
#include <cassert>
using namespace std;

int binarySearch(const vector<int>& arr, int target) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == target)
            return mid;

        if (arr[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

int main() {
    vector<int> arr = {2, 4, 6, 8, 10};

    assert(binarySearch(arr, 6) == 2);
    assert(binarySearch(arr, 2) == 0);
    assert(binarySearch(arr, 10) == 4);
    assert(binarySearch(arr, 7) == -1);
    assert(binarySearch({}, 1) == -1);

    cout << "All tests passed!" << endl;
}
