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
        std::cerr << "Cannot open sensor_log.csv" << std::endl;
        return 1;
    }

    std::ofstream output("../../dataset/filtered_output.csv");

    output << "timestamp_s,raw_signal,filtered_signal\n";

    signal_processing::MovingAverage<double> filter(10);

    std::string line;

    // Skip CSV header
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

        double value = std::stod(accel);

        double filtered = filter.update(value, 0.005);

        output << timestamp << ","
               << value << ","
               << filtered << "\n";
    }

    input.close();
    output.close();

    std::cout << "Filtering complete." << std::endl;
    std::cout << "Output saved to dataset/filtered_output.csv" << std::endl;

    return 0;
}