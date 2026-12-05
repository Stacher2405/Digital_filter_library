#pragma once
#include <vector>
#include <stdexcept>
#include <algorithm>
namespace m_s{

/*******************************************//**
*  \brief class representing basic functions of a digital filter
***********************************************/
template<typename T>

class General_filter{
    protected:
        std::vector<T> input; /**< input vector */
        std::vector<T> output; /**< output vector */

    public:

    /*******************************************//**
    *\brief basic constructor
    ***********************************************/
    General_Filter() : input(0), output(0){};

    /*******************************************//**
    *\brief parametrised constructor
    ***********************************************/
    General_Filter(std::vector<T> x, std::vector<T> y) : input(x), output(y){};

    /*******************************************//**
    *\brief reset function, fills all samples vectors with zeroses
    ***********************************************/
    void reset(x,y){
        std::fill(input.begin(), input.end(), 0);
        std::fill(output.begin(), output.end(), 0);
    }
        
    /*******************************************//**
    *\brief virtual destructor
    ***********************************************/
    virtual ~GeneralFilter() {};

    virtual void h() = 0;
};
}