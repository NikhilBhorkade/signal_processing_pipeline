#ifndef LOW_PASS_HPP
#define LOW_PASS_HPP

#include "filter_base.hpp"

#include <cmath>
#include <stdexcept>

namespace signal_processing
{

template<typename T>
class LowPass : public FilterBase<T>
{
public:

    explicit LowPass(double cutoff_frequency)
        : cutoff_frequency_(cutoff_frequency),
          previous_output_(T{}),
          initialized_(false)
    {
        if (cutoff_frequency <= 0.0)
        {
            throw std::invalid_argument("Cutoff frequency must be greater than zero");
        }
    }

    T update(const T& sample, double dt) override
    {
        if (!initialized_)
        {
            previous_output_ = sample;
            initialized_ = true;
            return sample;
        }

        double tau = 1.0 / (2.0 * M_PI * cutoff_frequency_);

        double alpha = dt / (tau + dt);

        previous_output_ =
            static_cast<T>(alpha * sample +
                           (1.0 - alpha) * previous_output_);

        return previous_output_;
    }

    void reset() override
    {
        previous_output_ = T{};
        initialized_ = false;
    }

private:

    double cutoff_frequency_;

    T previous_output_;

    bool initialized_;
};

}

#endif