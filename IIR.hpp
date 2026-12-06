#pragma once
#include <vector>
#include "general_filter.hpp"
#include <stdexcept>
#include <cmath>
#include <complex>

namespace m_s{

/*******************************************//**
* \brief class made for building IIR type filters, inherits from general_filter
***********************************************/
template <typename T>
class IIR : public General_filter<T>{
    private:

    T sigma1; /**< deviation in the passband */
    T sigma2; /**< deviation in the stopband */
    T fc; /**< normalised, end frequency in the passband */
    T fr; /**< normalosed, begin frequency in the stopband */
    std::vector<T> alfa; /**< coefficients in the numerator */
    std::vector<T> beta; /**< coefficients in the denominator */
    bool isLowPass; /**< choice beetween lowpass and highpass filter */
    
    public:

    /*******************************************//**
    * \brief basic constructor
    ***********************************************/
    IIR() : sigma1(0), sigma2(0), fc(0), fr(0), isLowPass(true) {}

    /*******************************************//**
    * \brief parametrised constructor, with ready coefficients
    ***********************************************/
    IIR(const std::vector<T>& alfa_r, const std::vector<T>& beta_r) : alfa(alfa_r), beta(beta_r){
        if(alfa_r.empty() || beta_r.empty()){
            throw std::invalid_argument("coefficients vector can not be empty!");
        }
        sigma1 = 0;
        sigma2 = 0;
        fc = 0;
        fr = 0;
        isLowPass = true;
    }

    /*******************************************//**
    * \brief parametrised constructor
    ***********************************************/
    IIR(T sigma11, T sigma21, T fc1, T fr1, bool pass) : sigma1(sigma11), sigma2(sigma21), fc(fc1), fr(fr1), isLowPass(pass){
        if(sigma11<=0 || sigma11>=1){
            throw std::out_of_range("deviation in the passband must be between 0 and 1");
        }
        else if(sigma21<=0 || sigma21>=1-sigma11){
            throw std::out_of_range("deviation in the stopband must be between 0 and 1 - deviation in the passband");
        }
        else if(fc1<=0 || fc1>=0.5 || fr1<=0 || fr1>=0.5){
            throw std::out_of_range("normalised frequency must be beetween 0 and 0.5!");
        }
        else if((pass && fc1>=fr1) || (!pass && fc1 <= fr1)){
            throw std::invalid_argument("wrong assumptions about frequencies and isLowPass!");
        }
        calc_coeffs();
    }

    /*******************************************//**
    * \brief getter for deviation in the passband
    ***********************************************/
    T getSigma1(){
        return sigma1;
    }

    /*******************************************//**
    * \brief getter for deviation in the blockband
    ***********************************************/
    T getSigma2(){
        return sigma2;
    }

    /*******************************************//**
    * \brief getter for normalised, end frequency in the passband
    ***********************************************/
    T getFc(){
        return fc;
    }

    /*******************************************//**
    * \brief getter for normalised, begin frequency in the blockband
    ***********************************************/
    T getFs(){
        return fr;
    }

    /*******************************************//**
    * \brief getter for the choice of lowpass and highpass
    ***********************************************/
    bool getIsLowPass(){
        return isLowPass;
    }

    /*******************************************//**
    * \brief setter deviation in the passband
    ***********************************************/
    void setSigma1(T sigma11){
        if(sigma11<=0 || sigma11>=1){
            throw std::out_of_range("deviation in the passband must be between 0 and 1");
        }
        sigma1 = sigma11;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief setter for deviation in the blockband
    ***********************************************/
    void setSigma2(T sigma21){
        if(sigma21<=0 || sigma21>=1-sigma1){
            throw std::out_of_range("deviation in the stopband must be between 0 and 1 - deviation in the passband");
        }
        sigma2 = sigma21;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief setter for end frequency in the passband
    ***********************************************/
    void setFc(T fc1){
        if(fc1<=0 || fc1>=0.5){
            throw std::out_of_range("normalised frequency must be beetween 0 and 0.5!");
        }
        else if((isLowPass && fc1>=fr) || (!isLowPass && fc1 <= fr)){
            throw std::invalid_argument("wrong assumptions about frequencies and isLowPass!");
        }
        fc = fc1;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief setter for begin frequency in the blockband
    ***********************************************/
    void setFr(T fr1){
        if(fr1<=0 || fr1>=0.5){
            throw std::out_of_range("normalised frequency must be beetween 0 and 0.5!");
        }
        else if((isLowPass && fc>=fr1) || (!isLowPass && fc <= fr1)){
            throw std::invalid_argument("wrong assumptions about frequencies and isLowPass!");
        }
        fr = fr1;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief setter the choice beetween lowpass and highpass
    ***********************************************/
    void setIsLowPass(bool pass){
        if((pass && fc>=fr) || (!pass && fc <= fr)){
            throw std::invalid_argument("wrong assumptions about frequencies and isLowPass!");
        }
        isLowPass = pass;
        calc_coeffs();
    }

    /*******************************************//**
    * \brief calculating coefficients
    * \brief minimalising order of the filter basen on deviations and cutoff freaquencies
    * \brief calculating analog poles
    * \brief calculating bilinear transformation
    ***********************************************/
    void calc_coeffs(){
        double epsilon = std::sqrt(-1.0 + 1.0/std::pow(1.0-sigma1,2.0));
        const double pi = std::acos(-1.0);
        const double omega_c = std::tan(pi*fc);
        const double omega_r = std::tan(pi*fr);
        
        int N = std::ceil(std::log(std::sqrt(1/std::pow(sigma2,2.0)-1.0)/epsilon)/std::abs(std::log(omega_r/omega_c))); /**< minimalising order of the filter */
    
        double phi; /**< phase of the normalised poles */
        std::vector<std::complex<double>> p (N); /**< normalised poles */

        for(int n = 0; n<N; n++){
            phi = pi*(0.5 + (2.0*n+1.0)/2.0/N);
            p[n] = std::complex<double>(std::cos(phi), std::sin(phi));
        }
        std::vector<std::complex<double>> s (N); /**< normalised poles scaled to the cutoff freaquency */
        if(isLowPass == true){
        const double omega0 = omega_c*pow(epsilon, -1.0/N);
            for(int i = 0; i<N; i++){
                s[i] = omega0*p[i];
            }
        }
        else{
        const double omega0 = omega_c*pow(epsilon, 1.0/N);
            for(int i = 0; i<N; i++){
                s[i] = omega0/p[i];
            }
        }

        std::vector<std::complex<double>> z (N); /**<digital, normalised poles */

        for(int k=0; k<N; k++){
            z[k] = (1.0 + s[k])/(1.0 - s[k]);
        }

        std::vector<std::complex<double>> denominator = {1.0}; /**<denominator of the h vector, strarts with neutral element */
        for(int k = 0; k<N; k++){
            std::vector<std::complex<double>> next_element(denominator.size() + 1, 0.0);
            for (int i = 0; i < denominator.size(); i++){
                next_element[i] += denominator[i];
                next_element[i+1] -= denominator[i] * z[k];
            }
            denominator = next_element;
        }

        beta.resize(N+1);
        for (int i = 0; i<=N; i++){
            beta[i] = denominator[i].real(); /**<the coeeficients have no imaginary part but this conversion is nessesary */
        }

        std::vector<double> numerator = {1.0}; /**<numerator of the h vector, strarts with neutral element */
        double LowPass; /**for LowPass, all the zeros must be in z = -1 and for HighPass in z = 1 */
        if(isLowPass){
            LowPass = 1;
        }
        else{
            LowPass = -1;
        }
        for(int k = 0; k<N; k++){
            std::vector<double> next_element(numerator.size() + 1, 0.0);
            for (int i = 0; i < numerator.size(); i++){
                next_element[i] += numerator[i];
                next_element[i+1] += numerator[i] * LowPass;
            }
            numerator = next_element;
        }

        double sum_beta = 0;
        double k;
        for(int i =0; i<=N; i++){
            sum_beta += std::pow(LowPass, i)*beta[i];
        }

        k = sum_beta/std::pow(2,N); /**<scaling parameter (amplification must be 1) */

        alfa.resize(N+1);
        for (int i = 0; i<=N; i++){
            alfa[i] = numerator[i]*k;
        }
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

        if(alfa.empty()||beta.empty()){
            throw std::invalid_argument("Coefficients vector must not be empty!");
        }

        if(beta[0]==T(0)){
            throw std::invalid_argument("First coefficient of the denominator can not be zero!");
        }

        this->input = other;
        this->output.assign(this->input.size(), T(0));

        for(int n = 0; n<this->input.size(); n++){
            for(int i = 0; i<alfa.size(); i++){
                if(n >= i){
                    this->output[n] += alfa[i]*this->input[n-i];
                }
            }
            this->output[n]*=1/beta[0];
        }

        for(int n = 0; n<this->input.size(); n++){
            for(int m = 1; m<beta.size(); m++){
                if(n>=m){
                this->output[n] -= 1/beta[0]*beta[m]*this->output[n-m];
                }
            }
        }
        return this ->output;
    }
};
}