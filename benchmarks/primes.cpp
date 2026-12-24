#include <cstdio>
static bool prime(int n) {
    if (n < 2) return false;
    for (int d = 2; d <= n / d; ++d)
        if (n % d == 0) return false;
    return true;
}
int main() {
    int count = 0;
    for (int n = 0; n < 1000000; ++n)
        if (prime(n)) ++count;
    std::printf("%d\n", count);
}
