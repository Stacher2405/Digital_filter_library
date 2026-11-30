#pragma once
#include <stdexcept>
#include <vector>

namespace m_s{

template<typename T>

class Windows{
    protected:
    int N; //number of coefficients
    std::vector<T> w_coeffs;

    public:
    Windows() : N(0){}

    Windows(int n) : N(n){
        if (n <= 0){
            throw std::invalid_argument("The size of a window must be greater than 0!");
        }
        w_coeffs.resize(N,0);
    }

    virtual void w() = 0;

    virtual ~Windows(){}

    int getSize(){
        return N;
    }

    int setSize(int n){
        if (n <= 0){
            throw std::invalid_argument("The size of a window must be greater than 0!");
        }
        N = n;
        w_coeffs.resize(N,0)
        w();
    }

    std::vector<T> getCoeffs() const{
        return w_coeffs;
    }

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