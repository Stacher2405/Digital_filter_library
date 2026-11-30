#pragma once
#include <stdexcept>
#include "windows.hpp"
#include <cmath>
namespace m_s{

template<typename T>

class W_blackman : public Windows<T>{
    public:
    W_blackman() : Windows<T>(){}

    W_blackman(int n) : Windows<T>(n){
        w();
    }

    void w() override{

        if (this->N == 1){
            this->w_coeffs[0] = 1;
            return;
        }
        double alfa = 0.16;
        double alfa0 = (1.0-alfa)/2.0;
        double alfa1 = 0.5;
        double alfa2 = alfa/2.0;
        double pi = std::acos(-1.0);

        for(int n=0; n<this->N; n++){
                this->w_coeffs[n]= alfa0
                - alfa1*std::cos(2.0*pi*n/(this->N-1))
                + alfa2*std::cos(4.0*pi*n/(this->N-1));
        }
    }
};
}