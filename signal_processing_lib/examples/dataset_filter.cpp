#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include "filters/moving_average.hpp"

int main()
{
    std::ifstream input("../../dataset/sensor_log.csv");

    if (!input.is_open())
    {
        std::cerr << "Failed to open sensor_log.csv\n";
        return 1;
    }

    std::ofstream output("../../dataset/filtered_output.csv");

    if (!output.is_open())
    {
        std::cerr << "Failed to create filtered_output.csv\n";
        return 1;
    }

    output << "timestamp_s,raw_signal,filtered_signal\n";

    signal_processing::MovingAverage<double> filter(10);

    std::string line;

    // Skip header
    std::getline(input, line);

    while (std::getline(input, line))
    {
        std::stringstream ss(line);

        std::string timestamp;
        std::string encoder;
        std::string accel;

        std::getline(ss, timestamp, ',');
        std::getline(ss, encoder, ',');
        std::getline(ss, accel, ',');

        double raw = std::stod(accel);
        double filtered = filter.update(raw, 0.005);

        output << timestamp << ","
               << raw << ","
               << filtered << "\n";
    }

    input.close();
    output.close();

    std::cout << "Filtering complete!" << std::endl;

    return 0;
}
