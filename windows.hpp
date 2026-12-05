#pragma once
#include <stdexcept>
#include <vector>

namespace m_s{

/*******************************************//**
*  \brief class representing basic functions of a time-window
***********************************************/
template<typename T>
class Windows{
    protected:

    int N; /**< the number of coefficients */
    std::vector<T> w_coeffs; /**< vector of coefficients */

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
    int getSize() const{
        return N;
    }

    /*******************************************//**
    *  \brief setter for size of the window, with a condition blocking negative coefficients-vector sizes
    ***********************************************/
    void setSize(int n){
        if (n <= 0){
            throw std::invalid_argument("The size of a window must be greater than 0!");
        }
        N = n;
        w_coeffs.resize(N,0);
        w();
    }

    /*******************************************//**
    *  \brief getter for the coefficients
    ***********************************************/
    const std::vector<T>& getCoeffs() const{
        return w_coeffs;
    }

    /*******************************************//**
    *  \brief operator for checking what coefficient is at each index
    ***********************************************/
    T operator[](int index) const{
        if(index<0 || index>=N){
            throw std::out_of_range("Index out of range!");
        }
        return w_coeffs[index];
    }

    /*******************************************//**
    *  \brief operator for checking if two windows are equal
    ***********************************************/
    bool operator==(const Windows<T>& other) const{
        return N==other.N && w_coeffs==other.w_coeffs;
    }

    /*******************************************//**
    *  \brief operator for checking if two windows are unequal
    ***********************************************/
    bool operator!=(const Windows<T>& other) const{
        return N!=other.N || w_coeffs!=other.w_coeffs;
    }

    /*******************************************//**
    *  \brief operator for using the window in  filter
    ***********************************************/
    std::vector<T> operator*(const std::vector<T>& other) const{
        if(N!=other.size()){
            throw std::invalid_argument("The size of a window must be the same as size of the signal vector!");
        }

    /*******************************************//**
    *  \brief method for multiplying window and filter coefficients
    ***********************************************/
    std::vector<T> win_out (N);
        for(int n=0; n<N; n++){
            win_out[n] = w_coeffs[n]*other[n];
        }
        return win_out;
    }
};
}