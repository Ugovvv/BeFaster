#include <cstdio>
int main() {
    long long x = 1;
    for (int i = 0; i < 10000000; ++i)
        x = x * 48271 % 2147483647;
    std::printf("%lld\n", x);
}
