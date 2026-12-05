#include <vector>
namespace ms{

/*******************************************//**
*  \brief class representing basic functions of a digital filter
***********************************************/
template<typename T>

class GeneralFilter{
    public:
        std::vector<T> x; /**< input vector */
        std::vector<T> y; /**< output vector */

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