#include <span>
#include <cstdio>
#include <vector>

static bool prime(int n, std::span<const int> divisors) {
    for (int i = 0; i < static_cast<int>(divisors.size()); ++i) {
        int d = divisors[i];
        if (d * d > n) break;
        if (n % d == 0) return false;
    }
    return true;
}
int main() {
    std::vector<int> divisors(1000, 0);
    int size = 0, count = 0;
    for (int n = 2; n < 1000000; ++n) {
        if (prime(n, std::span(divisors).first(size))) {
            if (n <= 1000) divisors[size++] = n;
            ++count;
        }
    }
    std::printf("%d\n", count);
}
