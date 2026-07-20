#ifndef FILTER_FACTORY_HPP
#define FILTER_FACTORY_HPP

#include "filter_base.hpp"
#include "moving_average.hpp"
#include "low_pass.hpp"
#include "median_filter.hpp"

#include <memory>
#include <string>
#include <stdexcept>

namespace signal_processing
{

template<typename T>
class FilterFactory
{
public:

    static std::unique_ptr<FilterBase<T>>
    create(const std::string& filter_name)
    {
        if(filter_name=="moving_average")
        {
            return std::make_unique<MovingAverage<T>>(10);
        }

        if(filter_name=="low_pass")
        {
            return std::make_unique<LowPass<T>>(5.0);
        }

        if(filter_name=="median")
        {
            return std::make_unique<MedianFilter<T>>(5);
        }

        throw std::runtime_error("Unknown filter");
    }

};

}

#endif