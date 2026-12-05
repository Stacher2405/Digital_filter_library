#pragma once
#include "windows.hpp"
#include <cmath>
namespace m_s{

/*******************************************//**
*  \brief blackman-type window class, inheriting from Windows class
***********************************************/
template<typename T>
class W_blackman : public Windows<T>{
    public:

    /*******************************************//**
    *  \brief basic constructor
    ***********************************************/
    W_blackman() : Windows<T>(){}

    /*******************************************//**
    *  \brief parametrised contructor
    *  \brief w() - building the window automaticly, when constructing an object
    ***********************************************/
    W_blackman(int n) : Windows<T>(n){
        w();
    }

    /*******************************************//**
    *  \brief function cotructing a blackman window, overriding the virtual method
    *  \brief there is a condition that block dividing by 0, if N==1, then the only window coefficient is 1
    *  \brief for-loop is used to calculate the coefficients
    ***********************************************/
    void w() override{

        if (this->N == 1){
            this->w_coeffs[0] = 1;
            return;
        }
        constexpr double alfa = 0.16; /**< constant */
        constexpr double alfa0 = (1.0-alfa)/2.0; /**< constant */
        constexpr double alfa1 = 0.5; /**< constant */
        constexpr double alfa2 = alfa/2.0; /**< constant */
        const double pi = std::acos(-1.0); /**< constant */

        for(int n=0; n<this->N; n++){
                this->w_coeffs[n]= alfa0
                - alfa1*std::cos(2.0*pi*n/(this->N-1))
                + alfa2*std::cos(4.0*pi*n/(this->N-1));
        }
    }
};
}