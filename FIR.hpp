#include <vector>
#include "general_filter.hpp"

class FIR_filter : public general_filter{
    public:
    int order;
    T fg;
    std::vector<T> h;
};