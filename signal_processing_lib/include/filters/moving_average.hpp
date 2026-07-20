#ifndef MOVING_AVERAGE_HPP
#define MOVING_AVERAGE_HPP

#include "filter_base.hpp"

#include <vector>
#include <cstddef>
#include <cstdint>

namespace signal_processing
{

template<typename T>
class MovingAverage : public FilterBase<T>
{
public:
    explicit MovingAverage(std::size_t window_size);

    T update(const T& sample, double dt) override;

    void reset() override;

private:

    std::vector<T> buffer_;

    std::size_t window_size_;

    std::size_t index_;

    std::size_t count_;

    int64_t sum_;
};

} // namespace signal_processing

#endif