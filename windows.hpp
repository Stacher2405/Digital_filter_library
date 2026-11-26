template<typename T>

class Windows{
    public:
    T width;
    T center;

    Windows(T w, T c) : width(w), center(c);

    virtual w(T width, T center) = 0;
    
    virtual ~Windows(){};
}