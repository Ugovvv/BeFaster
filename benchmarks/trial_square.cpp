#include <cstdio>
#include <vector>

static bool prime(int n, const std::vector<int>& divisors, int size) {
    for (int i = 0; i < size; ++i) {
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
        if (prime(n, divisors, size)) {
            if (n <= 1000) divisors[size++] = n;
            ++count;
        }
    }
    std::printf("%d\n", count);
}
