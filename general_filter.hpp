#include <array>
template<typename T>

class GeneralFilter{
    public:
        std::array<T> in;
        std::array<T> out;

        virtual T Filter()=0;

        void reset(in,out){
            in.fill(0);
            out.fill(0);
        }

        virtual ~GeneralFilter() {};
}