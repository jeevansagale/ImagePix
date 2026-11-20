#include "../include/minicv/opencv.hpp"


// Clamping values
namespace pix{
    template <typename T>
    T clamp(T val , T low, T high){
        return std::min(std::max(val, low), high);
    }
}


// Color initialization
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


// Image initlization
namespace pix {
    image::image(){
        h = w = maxval = 0;
        type = "P6";
    }

    image::image(int w, int h, int maxval){
        if(w < 0) w = 0;
        else w = w;

        if(h < 0) h = 0;
        else h = h;
        
        if(maxval < 0) maxval = 0;
        else maxval = maxval;

        type = "P6";
    }

    // Default type is P6 so user can change it to P3
    image::image(int w, int h, int maxval, string type){
        if(w < 0) w = 0;
        else w = w;

        if(h < 0) h = 0;
        else h = h;
        
        if(maxval < 0) maxval = 0;
        else maxval = maxval;
        
        if(type != "P3" && type != "P6") throw std::invalid_argument("This format isn't allowed[Other P formats are under development]\n");
        else type = type;
    }
}