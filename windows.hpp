#pragma once
#include <stdexcept>
#include <vector>

namespace m_s{

template<typename T>

/*******************************************//**
*  \brief class representing basic functions of a time-window
***********************************************/
class Windows{
    protected:

    /*******************************************//**
    *  \param N represents the number of coefficients
    *  \param w_coeffs represents the vector of coefficients
    ***********************************************/
    int N;
    std::vector<T> w_coeffs;

    public:

    /*******************************************//**
    *  \brief basic constructor
    ***********************************************/
    Windows() : N(0){}

    /*******************************************//**
    *  \brief parametrised contructor, with a condidion blocking negative coefficients-vector sizes
    ***********************************************/
    Windows(int n) : N(n){
        if (n <= 0){
            throw std::invalid_argument("The size of a window must be greater than 0!");
        }
        w_coeffs.resize(N,0);
    }

    /*******************************************//**
    *  \brief virtual function for building specific types of windows
    ***********************************************/
    virtual void w() = 0;

    /*******************************************//**
    *  \brief virtual destructor
    ***********************************************/
    virtual ~Windows(){}

    /*******************************************//**
    *  \brief getter for size of the window
    ***********************************************/
    int getSize(){
        return N;
    }

    /*******************************************//**
    *  \brief setter for size of the window, with a condition blocking negative coefficients-vector sizes
    ***********************************************/
    int setSize(int n){
        if (n <= 0){
            throw std::invalid_argument("The size of a window must be greater than 0!");
        }
        N = n;
        w_coeffs.resize(N,0)
        w();
    }

    /*******************************************//**
    *  \brief getter for the coefficients
    ***********************************************/
    std::vector<T> getCoeffs() const{
        return w_coeffs;
    }

    /*******************************************//**
    *  \brief operator co
    ***********************************************/
    T operator[](int index) const{
        if(index<0 && index>N){
            throw std::out_of_range("Index out of range!");
        }
        return w_coeffs[index];
    }

    bool operator==(const Windows<T>& other) const{
        return N==other.N && w_coeffs==other.w_coeffs;
    }

    bool operator!=(const Windows<T>& other) const{
        return N!=other.N || w_coeffs!=other.w_coeffs;
    }
};
}