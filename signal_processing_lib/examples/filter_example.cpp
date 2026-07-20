#include <iostream>

#include "filters/moving_average.hpp"
#include "filters/low_pass.hpp"
#include "filters/median_filter.hpp"

int main()
{
    signal_processing::MovingAverage<float> moving_average(5);

    std::cout << "Moving Average Filter\n";

    float samples[] = {10, 12, 15, 18, 20};

    for (float sample : samples)
    {
        std::cout
            << "Input: " << sample
            << " Output: "
            << moving_average.update(sample, 0.005)
            << std::endl;
    }

    return 0;
}