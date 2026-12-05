#pragma once
#include "windows.hpp"
namespace m_s{

/*******************************************//**
*  \brief rectangle-type window class, inheriting from Windows class
***********************************************/
template<typename T>
class W_rectangle : public Windows<T>{
    public:

    /*******************************************//**
    *  \brief basic constructor
    ***********************************************/
    W_rectangle() : Windows<T>(){}

    /*******************************************//**
    *  \brief parametrised contructor
    *  \brief w() - building the window automaticly, when constructing an object
    ***********************************************/
    W_rectangle(int n) : Windows<T>(n){
        w();
    }

    /*******************************************//**
    *  \brief function cotructing a rectangular window, overriding the virtual method
    *  \brief for-loop is used to calculate the coefficients
    ***********************************************/
    void w() override{
        for(int n=0; n<this->N; n++){
                this->w_coeffs[n]=1;
            }
        }
};
}
