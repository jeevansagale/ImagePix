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


// Image initlization
namespace pix {
    image::image(){
        h = w = maxval = 0;
        type = "P6";
    }

    image::image(int w, int h, int maxval){
        static bool warning = true;

        if(w < 0) w = 0;
        else w = w;

        if(h < 0) h = 0;
        else h = h;

        if(maxval < 0) maxval = 0;
        else maxval = maxval;

        if(warning){
            cerr << "Heigh/Width/Maxval can't be negative\n";
            warning = false;
        }
        
        type = "P6";
    }

    // Default type is P6 so user can change it to P3
    image::image(int w, int h, int maxval, string type){
        static bool check = false;
        
        if(w < 0) {check = true; w = 0;}
        else w = w;

        if(h < 0) {check = true; h = 0;}
        else h = h;

        if(maxval < 0) {check = true; maxval = 0;}
        else maxval = maxval;

        if(check){
            cerr << "Heigh/Width/Maxval can't be negative\n";
            check = false;
        }

        if(type != "P3" && type != "P6") throw std::invalid_argument("This format isn't allowed[Other P formats are under development]\n");
        else type = type;
    }

    void image::get_file_info(string path){
        fstream file(path, ios::in);
        file >> type;
        file >> w >> h;
        file >> maxval;

        file.get();
    }
}


namespace pix {
    
}