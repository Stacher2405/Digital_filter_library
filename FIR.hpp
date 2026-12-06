#pragma once
#include <vector>
#include "general_filter.hpp"
#include <stdexcept>
#include <cmath>
#include "windows.hpp"

namespace m_s{

/*******************************************//**
* \brief class made for building FIR type filters, inherits from general_filter
***********************************************/
template <typename T>
class FIR : public General_filter<T>{
    private:
    int order; /**< order of the filter */
    T fn; /**<normalised cutoff-freaquency */
    std::vector<T> h; /**< filter's coefficients vector */
    bool isLowPass; /**< choice beetween low-pass and high-pass filter */

    public:

    /*******************************************//**
    * \brief basic constructor
    ***********************************************/
    FIR() : order(0), fn(0), isLowPass(true){};

    /*******************************************//**
    * \brief parametrised contructor, for making a filter with already calculated coefficients
    ***********************************************/
    FIR(const std::vector<T>& coeffs) : h(coeffs){
        if(coeffs.empty()){
            throw std::invalid_argument("coefficients vector must not be empty");
        }
        order = coeffs.size() - 1;
        fn = 0;
        isLowPass = true;
    }

    /*******************************************//**
    * \brief parametrised contructor for building FIR filters from scratch
    * \brief inproper normalised freaquecies are blocked
    * \brief negative order is blocked
    * \brief making and high-pass filter with odd order is blocked
    ***********************************************/
    FIR(int m, T f, bool pass) : order(m), fn(f), isLowPass(pass){
        if(f<=0 || f>=0.5){
            throw std::out_of_range("normalised frequency must be between 0 and 0.5!");
        }
        else if(m<=0){
            throw std::invalid_argument("order must be positive!");
        }
        else if(!pass && m%2!=0){
            throw std::invalid_argument("High-pass FIR filer must have an even order!");
        }
        calc_coeffs();
    }

    /*******************************************//**
    * \brief parametrised contructor for building FIR filters with a time window
    ***********************************************/
    FIR(int m, T f, bool pass, const Windows<T>& window) : FIR(m, f, pass) {
        h = window * h;
    }

    /*******************************************//**
    * \brief getter for normalised frequency
    ***********************************************/
    T getFn() const{
        return fn;
    }

    /*******************************************//**
    * \brief getter for order
    ***********************************************/
    int getOrder() const{
        return order;
    }

    /*******************************************//**
    * \brief getter for the kind of FIR filter (true - LowPass, flase - HighPass)
    ***********************************************/
    bool getIsLowPass() const{
        return isLowPass;
    }

    std::vector<T> getCoeffs() const{
        return h;
    }

    /*******************************************//**
    * \brief setter for the normalised frequency
    ***********************************************/
    void setFn(T f){
        if(f<=0 || f>=0.5){
            throw std::out_of_range("normalised frequency must be between 0 and 0.5!");
        }
        fn = f;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief setter for the order
    ***********************************************/
    void setOrder(int m){
        if(m<=0){
            throw std::invalid_argument("order must be positive!");
        }
        if(isLowPass == false && m%2!=0){
            throw std::invalid_argument("High-pass FIR filer must have an even order!");
        }
        order = m;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief setter for the kind of FIR filter (true - LowPass, flase - HighPass)
    ***********************************************/
    void setIsLowPass(bool pass){
        if(!pass && order%2!=0){
            throw std::invalid_argument("High-pass FIR filer must have an even order!");
        }
        isLowPass = pass;
        calc_coeffs();
    }

     /*******************************************//**
    * \brief method used for building low-pass or high-pass filters using a window method
    * \brief h vector is resised, so the data do not go on the hip
    * \brief every coefficient is calculated in for loop
    ***********************************************/
    void calc_coeffs(){
        if(fn<=0 || fn>=0.5){
            throw std::out_of_range("normalised frequency must be between 0 and 0.5!");
        }
        else if(order<=0){
            throw std::invalid_argument("order must be positive!");
        }
        h.resize(order +1);
        const double pi = std::acos(-1.0);
        double M = double(order)/2.0;
        if(isLowPass){
            for(int n=0; n<=order; n++){
                double m = n - M;
                if(n==M && order%2==0){
                    h[n]=2*fn;
                }
                else{
                    h[n] = std::sin(2*pi*fn*m)/pi/m;
                }
            }
        }
        else if(!isLowPass && order%2==0){
            for(int n=0; n<=order; n++){
                double m = n - M;
                if(n==M){
                    h[n]= 1 - 2*fn;
                }
                else{
                    h[n] = -std::sin(2*pi*fn*m)/pi/m;
                }
            }
        }
    }

    /*******************************************//**
    *  \brief method used for applying the window to a filter
    ***********************************************/
    void applyWindow(const Windows<T>& window){
        h = window*h;
    }

    /*******************************************//**
    *  \brief operator for checking what coefficient is at each index
    ***********************************************/
    T operator[](int index) const{
        if(index<0 || index>order){
            throw std::out_of_range("Index out of range!");
        }
        return h[index];
    }

    /*******************************************//**
    *  \brief operator for checking if two h vectors are equal
    ***********************************************/
    bool operator==(const FIR<T>& other) const{
        return order==other.order && h==other.h;
    }

    /*******************************************//**
    *  \brief operator for checking if h vectors are unequal
    ***********************************************/
    bool operator!=(const FIR<T>& other) const{
        return order!=other.order || h!=other.h;
    }

    /*******************************************//**
    *  \brief filtering function
    *  \brief it takes the input from parent class
    *  \brief it checks if the input and h vectors are not empty
    ***********************************************/
    std::vector<T> filter(const std::vector<T>& other) override{
        if(other.empty()){
            throw std::invalid_argument("Input vector must not be empty!");
        }

        if(h.empty()){
            throw std::invalid_argument("Coefficients vector must not be empty!");
        }

        this->input = other;
        this->output.assign(this->input.size() + order, T(0));

        for(int n = 0; n<this->output.size(); n++){
            for(int t = 0; t<this->input.size(); t++){
                if(n-t>=0 && n-t<=order){
                    this->output[n] += this->input[t]*h[n-t];
                }
            }
        }
        return this ->output;
    }
};
}