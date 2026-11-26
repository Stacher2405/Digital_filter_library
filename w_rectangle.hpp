#include <cmath>
#include "windows.hpp"

class W_rectangle : public Windows{
    public:
    T center;

    W_rectangle(const Windows &w, T c) : width(w), center(c){};

    std::array<T,n> w() override{
        for(int n=0; n<width; n++){
            if(abs(n-center)<=width/2){
                w_coeff[n]=1;
            }
            else{
                w_coeff[n]=0;
            }
        }
    }
};