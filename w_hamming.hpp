#pragma once
#include "windows.hpp"
#include <cmath>
namespace m_s{

/*******************************************//**
*  \brief hamming-type window class, inheriting from Windows class
***********************************************/
template<typename T>
class W_hamming : public Windows<T>{
    public:

    /*******************************************//**
    *  \brief basic constructor
    ***********************************************/
    W_hamming() : Windows<T>(){}

    /*******************************************//**
    *  \brief parametrised contructor
    *  \brief w() - building the window automaticly, when constructing an object
    ***********************************************/
    W_hamming(int n) : Windows<T>(n){
        w();
    }

    /*******************************************//**
    *  \brief function cotructing a hamming window, overriding the virtual method
    *  \brief there is a condition that block dividing by 0, if N==1, then the only window coefficient is 1
    *  \brief for-loop is used to calculate the coefficients
    ***********************************************/
    void w() override{

        if (this->N == 1){
            this->w_coeffs[0] = 1;
            return;
        }
        constexpr double alfa = 0.538; /**< constant */
        constexpr double beta = 0.462; /**< constant */
        const double pi = std::acos(-1.0); /**< constant */

        for(int n=0; n<this->N; n++){
            this->w_coeffs[n]= alfa - beta*std::cos(2*pi*n/(this->N-1));
        }
    }
};
}