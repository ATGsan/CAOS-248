#include <iostream>
#include <cstdint>
#include <cmath>


extern "C" int64_t get_root(int64_t x) {
    return static_cast<int64_t>(std::sqrt(x));
}

extern "C" int64_t solve(int64_t a, int64_t b, int64_t c);

int main() {
    int64_t a, b, c; 
    std::cin >> a >> b >> c; 
    int64_t res = solve(a, b, c);
    std::cout << res << std::endl;
    
}

// x^2 - 2x + 1