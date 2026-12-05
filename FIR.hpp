#include <vector>
#include "general_filter.hpp"

namespace m_S{

template <typename T>
/*******************************************//**
* \brief class made for building FIR type filters, inherits from general_filter
***********************************************/
class FIR_filter : public general_filter{
    public:

    /*******************************************//**
    * \param fg represents cutoff-freaquency
    * \param order represents order of the filter
    * \param h represents the coefficients of the filter
    ***********************************************/
    int order;
    T fg;
    std::vector<T> h;
};
}