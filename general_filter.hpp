#pragma once
#include <vector>
#include <stdexcept>
#include <algorithm>
namespace m_s{

/*******************************************//**
*  \brief class representing basic functions of a digital filter
***********************************************/
template<typename T>

class General_filter{
    protected:
        std::vector<T> input; /**< input vector */
        std::vector<T> output; /**< output vector */

    public:

    /*******************************************//**
    *\brief basic constructor
    ***********************************************/
    General_filter() : input(0), output(0){}

    /*******************************************//**
    *\brief parametrised constructor
    ***********************************************/
    General_filter(const std::vector<T>& x, const std::vector<T>& y) : input(x), output(y){}
    
    /*******************************************//**
    *\brief getter for input
    ***********************************************/
    const std::vector<T>& getInput() const{
        return input;
    }

    /*******************************************//**
    *\brief getter for output
    ***********************************************/
    const std::vector<T>& getOutput() const{
        return output;
    }

    /*******************************************//**
    *\brief setter for input, that checks if the vector is empty
    ***********************************************/
    void setInput(const std::vector<T>& x){
        if(x.empty()){
            throw std::invalid_argument("Input vector must not be empty!");
        }
        input = x;
    }

    /*******************************************//**
    *\brief reset function, fills all samples vectors with zeroses
    ***********************************************/
    void reset(){
        std::fill(input.begin(), input.end(), 0);
        std::fill(output.begin(), output.end(), 0);
    }
        
    /*******************************************//**
    *\brief virtual destructor
    ***********************************************/
    virtual ~General_filter() {};

    /*******************************************//**
    *\brief virtual filter function
    ***********************************************/
    virtual std::vector<T> filter(const std::vector<T>& other) = 0;

    /*******************************************//**
    *\brief operator that treats filter like a function h(x)
    ***********************************************/
    std::vector<T> operator()(const std::vector<T>& other){
        return filter(other);
    }
};
}