/**
    Library for processing and 
    performing operation on
    NETPBM Image format family
*/

/** Core Header 
    Image input, output, read, write
    DEFAULT: Type - P6 | maxval - 255
*/


#pragma once
#include <cstdint>
#include <endian.h>
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <fstream>
#include "../error.hpp"

#define DEFAULT_TYPE "P6"
#define DEFAULT_MAXVAL 255

using std::cout, std::cin, std::cerr;
using std::vector, std::string;
using std::sort, std::max, std::min;
using std::invalid_argument, std::overflow_error, std::underflow_error, std::runtime_error;
using std::ios, std::fstream, std::ofstream, std::ifstream;
using ui8 = uint8_t;
using ui16 = uint16_t;
using ui32 = uint32_t;



namespace pix {
    
    // Common image header
    struct Mat{
    public:
        ui32 width, height, maxval;
        string type;
        vector<ui8> data;

        Mat();
        Mat(ui32 w, ui32 h, ui32 maxval, string type);
        Mat(ui32 w, ui32 h, string type);
        Mat(ui32 w, ui32 h);
    };

    Mat imread(string src);
}


template <typename T>
T clamp(T val, T lo, T hi){
    return min(max(val, lo) , hi);
}