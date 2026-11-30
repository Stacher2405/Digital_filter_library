#pragma once
#include "windows.hpp"
#include <cmath>
namespace m_s{

template<typename T>

class W_hanning : public Windows<T>{
    public:
    W_hanning() : Windows<T>(){}

    W_hanning(int n) : Windows<T>(n){
        w();
    }

    void w() override{

        if (this->N == 1){
            this->w_coeffs[0] = 1;
            return;
        }

        double pi = std::acos(-1.0);

        for(int n=0; n<this->N; n++){
            this->w_coeffs[n]= 0.5*(1.0-std::cos(2.0*pi*n/(this->N-1)));
        }
    }
};
}