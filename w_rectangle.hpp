#pragma once
#include <stdexcept>
#include <cmath>
#include "windows.hpp"
namespace m_s{

template<typename T>

class W_rectangle : public Windows<T>{

    public:
    W_rectangle() : Windows<T>(){}

    W_rectangle(int n) : Windows<T>(n){
        w();
    }

    void w() override{
        for(int n=0; n<N; n++){
            if(abs(n-(N-1)/2.0)<=N/2){
                w_coeffs[n]=1;
            }
            else{
                w_coeffs[n]=0;
            }
        }
    }
};
}