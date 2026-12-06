#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include "general_filter.hpp"
#include "FIR.hpp"
#include "IIR.hpp"
#include "windows.hpp"
#include "w_hamming.hpp"
#include "w_hanning.hpp"
#include "w_blackman.hpp"
#include "w_rectangle.hpp"

int main(){
    std::vector<double> input = {
    0.0000,  0.1476,  0.3348,  0.5477,  0.7597,  0.9288,  1.0000,  0.9163,  0.6406,  0.1858,
    -0.3584, -0.8220, -0.9993, -0.7477, -0.1108,  0.6191,  0.9968,  0.7045, -0.1316, -0.8869,
    -0.8660,  0.0016,  0.8891,  0.7879, -0.2730, -0.9979, -0.3545,  0.8172,  0.7318, -0.5547,
    -0.8910,  0.3890,  0.9313, -0.3812, -0.8985,  0.5336,  0.7543, -0.7924, -0.4010,  0.9923,
    -0.2079, -0.8321,  0.8477,  0.0905, -0.9118,  0.8315, -0.0147, -0.7879,  0.9773, -0.5014,
    -0.2588,  0.8435, -0.9916,  0.7097, -0.1812, -0.3706,  0.7811, -0.9795,  0.9750, -0.8220
    };

    m_s::FIR fir1(15, 0.4, true);
    std::vector<double>output = fir1(input);
    for(int i =0; i<input.size(); i++){
        std::cout<<output[i]<<", ";
    }
}