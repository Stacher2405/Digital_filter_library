#include <vector>
namespace ms{

/*******************************************//**
*  \brief class representing basic functions of a digital filter
***********************************************/
template<typename T>

class GeneralFilter{
    public:
    
        /*******************************************//**
        * \param x represents input
        * \param y represents output
        ***********************************************/
        std::vector<T> x;
        std::vector<T> y;

        /*******************************************//**
        *\brief virtual, basic constructor
        ***********************************************/
        virtual T General_Filter()=0;

        /*******************************************//**
        *\brief reset function, fills all samples vectors with zeroses
        ***********************************************/
        void reset(x,y){
            in.fill(0);
            out.fill(0);
        }
        
        /*******************************************//**
        *\brief virtual destructor
        ***********************************************/
        virtual ~GeneralFilter() {};
};
}