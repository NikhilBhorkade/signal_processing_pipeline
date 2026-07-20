#ifndef FILTER_BASE_HPP
#define FILTER_BASE_HPP

namespace signal_processing
{

template<typename T>
class FilterBase
{
public:
    virtual ~FilterBase() = default;

    // Process one sample and return the filtered value.
    virtual T update(const T& sample, double dt) = 0;

    // Reset the filter state.
    virtual void reset() = 0;
};

} // namespace signal_processing

#endif // FILTER_BASE_HPP