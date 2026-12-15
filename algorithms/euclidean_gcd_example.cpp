#include <cassert>

unsigned long long gcd(unsigned long long a,
                       unsigned long long b) {
    while (b != 0) {
        auto remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

int main() {
    assert(gcd(48,18) == 6);
    assert(gcd(17,13) == 1);
    assert(gcd(0,10) == 10);
    assert(gcd(10,0) == 10);
    assert(gcd(0,0) == 0);
}
