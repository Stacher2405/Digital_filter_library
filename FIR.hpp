#include <vector>
#include "general_filter.hpp"

namespace m_S{
class FIR_filter : public general_filter{
    public:
    int order;
    T fg;
    std::vector<T> h;
};
}