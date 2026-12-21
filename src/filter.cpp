#include "../include/minicv/filter.hpp"

namespace pix{
    // Eariler implementation is for P6
    void Mat2Grayscale(Mat &input, Mat &output){

        for(size_t y = 0; y < input.getHeight(); y++){
            for(size_t x = 0; x < input.getWidth(); x++){
                size_t grayIdx = (y * input.getWidth() + x); 
                size_t rgbIdx  = grayIdx * 3;
                ui8 r = input.data[rgbIdx    ];
                ui8 g = input.data[rgbIdx + 1];
                ui8 b = input.data[rgbIdx + 2];
                
                ui8 gray = 0.299*r + 0.587*g + 0.114*b;
                output.data[grayIdx] = gray;
            }
        }
    }
}