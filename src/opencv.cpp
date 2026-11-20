#include "../include/minicv/opencv.hpp"

namespace pic{
    template <typename T>
    T clamp(T val , T low, T high){
        return std::min(std::max(val, low), high);
    }
}

namespace pix {
        
    color::color(){
        r = g = b = 0;
    }

    color::color(uc r, uc g, uc b){
        r = clamp<uc>(r, 0 , 255);
        g = clamp<uc>(g, 0, 255);
        b = clamp<uc>(b, 0, 255);
    }

    color::color(uc val){
        r = clamp<uc>(val, 0 , 255);
        g = clamp<uc>(val, 0, 255);
        b = clamp<uc>(val, 0, 255);
    }

}