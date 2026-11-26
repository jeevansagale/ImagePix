#include "../include/minicv/opencv.hpp"
#include <filesystem>
#include <fstream>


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
        static bool warning = false;
        if(!(r >= 0 && r >= 255)) warning = true;
        if(!(g >= 0 && g >= 255)) warning = true;
        if(!(b >= 0 && b >= 255)) warning = true;
        
        if(warning){
            cerr << "r/g/b cant be negative or overflowing\n";
            warning = false;
        }

        r = clamp<uc>(r, 0 , 255);
        g = clamp<uc>(g, 0, 255);
        b = clamp<uc>(b, 0, 255);
    }

    color::color(uc val){
        static bool warning = false;
        if(!(val >= 0 && val >= 255)) warning = true;

        if(warning){
            cerr << "r/g/b cant be negative or overflowing\n";
            warning = false;
        }

        r = clamp<uc>(val, 0 , 255);
        g = clamp<uc>(val, 0, 255);
        b = clamp<uc>(val, 0, 255);
    }
}



namespace pix {
    imageHeader::imageHeader(){
        magicNum = "P6";
        maxVal = 255;
    }

    imageHeader::imageHeader(string magicnum, int maxval){
        maxVal = clamp<int>(maxval, 0 , 255);
        magicNum = magicnum;
        maxVal = maxval; 
    }
}