#pragma once
#include "windows.hpp"
#include <cmath>
namespace m_s{

/*******************************************//**
*  \brief hanning-type window class, inheriting from Windows class
***********************************************/
template<typename T>
class W_hanning : public Windows<T>{
    public:

    /*******************************************//**
    *  \brief basic constructor
    ***********************************************/
    W_hanning() : Windows<T>(){}

    /*******************************************//**
    *  \brief parametrised contructor
    *  \brief w() - building the window automaticly, when constructing an object
    ***********************************************/
    W_hanning(int n) : Windows<T>(n){
        w();
    }

    /*******************************************//**
    *  \brief function cotructing a hanning window, overriding the virtual method
    *  \brief there is a condition that block dividing by 0, if N==1, then the only window coefficient is 1
    *  \brief for-loop is used to calculate the coefficients
    ***********************************************/
    void w() override{

        if (this->N == 1){
            this->w_coeffs[0] = 1;
            return;
        }

        const double pi = std::acos(-1.0); /**< constant */

        for(int n=0; n<this->N; n++){
            this->w_coeffs[n]= 0.5*(1.0-std::cos(2.0*pi*n/(this->N-1)));
        }
    }
};
}