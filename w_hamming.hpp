#pragma once
#include "windows.hpp"
#include <cmath>
namespace m_s{

template<typename T>

class W_hamming : public Windows<T>{
    public:
    W_hamming() : Windows<T>(){}

    W_hamming(int n) : Windows<T>(n){
        w();
    }

    void w() override{

        if (this->N == 1){
            this->w_coeffs[0] = 1;
            return;
        }
        double alfa = 0.538;
        double beta = 0.462;
        double pi = std::acos(-1.0);

        for(int n=0; n<this->N; n++){
            this->w_coeffs[n]= alfa - beta*std::cos(2*pi*n/(this->N-1));
        }
    }
};
}