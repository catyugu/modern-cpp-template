#include "myproject/core.hpp"
#include <array>
#include <chrono>
#include <iostream>

int main()
{
    std::array<myproject::Sample, 1024> samples {};
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const auto x = static_cast<double>(i);
        samples[i] = {x, 2.0 * x + 1.0};
    }

    constexpr int iterations = 1000;
    double checksum = 0.0;
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < iterations; ++i) {
        samples.front().y = 1.0 + i;
        checksum += myproject::fit_line(samples).rmse;
    }
    const std::chrono::duration<double, std::micro> elapsed =
        std::chrono::steady_clock::now() - start;

    std::cout << "fit_line (" << samples.size() << " samples): "
              << elapsed.count() / iterations << " us/fit, checksum = " << checksum << '\n';
}
