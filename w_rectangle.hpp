#pragma once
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
        for(int n=0; n<this->N; n++){
                this->w_coeffs[n]=1;
            }
        }
    }
};
}