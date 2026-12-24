#include <cstdio>
#include <vector>
int main() {
    std::vector<int> stack;
    int distance = 0;
    for (int i = 0; i < 1000000; ++i) {
        int x = i * 997 % 65521;
        while (!stack.empty() && stack.back() * 997 % 65521 <= x) {
            distance += i - stack.back();
            stack.pop_back();
        }
        stack.push_back(i);
    }
    std::printf("%d\n", distance);
}
