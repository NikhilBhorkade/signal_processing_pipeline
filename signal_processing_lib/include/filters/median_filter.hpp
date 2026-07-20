#ifndef MEDIAN_FILTER_HPP
#define MEDIAN_FILTER_HPP

#include "filter_base.hpp"

#include <vector>
#include <algorithm>
#include <stdexcept>

namespace signal_processing
{

template<typename T>
class MedianFilter : public FilterBase<T>
{
public:

    explicit MedianFilter(std::size_t window_size)
        : buffer_(window_size),
          window_size_(window_size),
          index_(0),
          count_(0)
    {
        if (window_size == 0)
        {
            throw std::invalid_argument("Window size must be greater than zero");
        }
    }

    T update(const T& sample, double /*dt*/) override
    {
        buffer_[index_] = sample;

        index_ = (index_ + 1) % window_size_;

        if (count_ < window_size_)
            count_++;

        std::vector<T> temp(buffer_.begin(),
                            buffer_.begin() + count_);

        std::sort(temp.begin(), temp.end());

        return temp[count_ / 2];
    }

    void reset() override
    {
        std::fill(buffer_.begin(),
                  buffer_.end(),
                  T{});

        index_ = 0;
        count_ = 0;
    }

private:

    std::vector<T> buffer_;

    std::size_t window_size_;

    std::size_t index_;

    std::size_t count_;
};

}

#endif