#ifndef MOVING_AVERAGE_HPP
#define MOVING_AVERAGE_HPP

#include "filter_base.hpp"

#include <vector>
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <stdexcept>

namespace signal_processing
{

template<typename T>
class MovingAverage : public FilterBase<T>
{
public:
    explicit MovingAverage(std::size_t window_size)
        : buffer_(window_size, T{}),
          window_size_(window_size),
          index_(0),
          count_(0),
          sum_(0)
    {
        if (window_size == 0)
        {
            throw std::invalid_argument("Window size must be greater than zero");
        }
    }

    T update(const T& sample, double /*dt*/) override
    {
        if (count_ < window_size_)
        {
            buffer_[index_] = sample;
            sum_ += sample;
            count_++;
        }
        else
        {
            sum_ -= buffer_[index_];
            buffer_[index_] = sample;
            sum_ += sample;
        }

        index_ = (index_ + 1) % window_size_;

        return static_cast<T>(sum_ / static_cast<int64_t>(count_));
    }

    void reset() override
    {
        std::fill(buffer_.begin(), buffer_.end(), T{});

        sum_ = 0;
        count_ = 0;
        index_ = 0;
    }

private:
    std::vector<T> buffer_;

    std::size_t window_size_;

    std::size_t index_;

    std::size_t count_;

    int64_t sum_;
};

} // namespace signal_processing

#endif // MOVING_AVERAGE_HPP