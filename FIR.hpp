#include <vector>
#include "general_filter.hpp"

namespace m_S{

/*******************************************//**
* \brief class made for building FIR type filters, inherits from general_filter
***********************************************/
template <typename T>
class FIR_filter : public general_filter{
    public:
    int order; /**< order of the filter */
    T fg; /**< cutoff-freaquency */
    std::vector<T> h; /**< filter's coefficients vector */
};
}