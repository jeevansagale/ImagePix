#include "../include/minicv/pix.hpp"
#include <exception>

namespace pix {
    
    Mat::Mat(){
        cout << "Image Default of P6\n";
        width = maxval = height = 0;
        data.resize(width * height * maxval, 0);
    }


    Mat::Mat(ui32 w, ui32 h, string type){
        if(type == "P1" || type == "P4"){
            type = type;
            width = clamp<ui32>(w, 0, 1);
            height = clamp<ui32>(h, 0, 1);
            maxval = 0;
            return;
        }

        else if(type == "P2" || type == "P3" || type == "P4" || type == "P5" || type == "P6"){
            type   = type;
            width  = (static_cast<int>(w) < 0) ? 0 : w;
            height = (static_cast<int>(h) < 0) ? 0 : h;
            maxval = 255; // Default maxval
            return;
        }
        else{
            throw invalid_image_type("Wrong Image Type\n");
        }
    }


    Mat::Mat(ui32 w, ui32 h, ui32 maxval, string type){
        if(type == "P1" || type == "P4"){
            type = type;
            width = clamp<ui32>(w, 0, 1);
            height = clamp<ui32>(h, 0, 1);
            maxval = 0;
            return;
        }

        else if(type == "P2" || type == "P3" || type == "P4" || type == "P5" || type == "P6"){
            type   = type;
            width  = (static_cast<int>(w) < 0) ? 0 : w;
            height = (static_cast<int>(h) < 0) ? 0 : h;
            maxval = (static_cast<int>(maxval) < 0) ? 0 : clamp<ui32>(maxval, 0, 65535);
            return;
        }
        else{
            throw invalid_image_type("Wrong Image Type\n");
        }
    }
    
    Mat::Mat(ui32 w, ui32 h){
        width = clamp<ui32>(w, 0, 1);
        height = clamp<ui32>(h, 0, 1);
        maxval = DEFAULT_MAXVAL;
        type = DEFAULT_TYPE;
    }

    Mat imread(string src){
        Mat res;

        try{
            ifstream file(src, ios::binary | ios::in);

            if(!file.is_open()) throw error_opening_file("Error opening file\n");

            file >> res.type;
            file >> res.width >> res.height;
            if(res.type != "P1" || res.type != "P4")
                file >> res.maxval;
            file.get();
            file.close();
        }

        catch(std::exception &e){
            cout << e.what() << "";
        }

        return res;
    }
    
}