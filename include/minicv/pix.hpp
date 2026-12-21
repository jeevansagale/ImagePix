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
#include <cmath>
#include <filesystem>
#include <array>
#include "../error.hpp"


// The library's default will be P6. 
#define DEFAULT_TYPE "P6"
#define DEFAULT_CHANNEL 3
#define DEFAULT_MAXVALUE 255
#define DEAULT_BITDEPTH 8


using std::cout, std::cin, std::cerr;
using std::vector, std::string;
using std::sort, std::max, std::min;
using std::invalid_argument, std::overflow_error, std::underflow_error, std::runtime_error;
using std::ios, std::fstream, std::ofstream, std::ifstream;
using std::ceil, std::log2;
using std::filesystem::path;
using std::array;
using ui8 = uint8_t;
using ui16 = uint16_t;
using ui32 = uint32_t;


// ALLOWED EXTENSIONS
extern const array<string, 7> extensions;


namespace pix {
    struct Mat{
    private: 
        size_t height, width;

        int channels;
        int maxValue;
        int bitDepth;

    public:
        vector<ui16> data;
        size_t getHeight();
        size_t getWidth();

        int getChannels();
        int getMaxValue();
        int getBitDepth();

        uint16_t& at(size_t x, size_t y, int c);

        Mat();                                        // Defualt for write_image containg DEFAULT_TYPE and DEFAULT_MAXVAL
        Mat(size_t x, size_t y);                      // Define size for width and height for Defualt             
        Mat(size_t x, size_t y, int c, int m);        // Define size for width and height with channels and maxval.
        Mat(size_t x, size_t y, int c, int m, int b); // Full defination
    }; 

    Mat read_image(string path);

    Mat write_image(string path, Mat &mat);
    void write_image_to_file(string path, Mat &mat);
    
}


template <typename T>
T clamp(T val, T lo, T hi){
    return min(max(val, lo) , hi);
}


template <typename T = bool>
bool check_extension(string path){
    string extension = std::filesystem::path(path).extension();
    return find(extensions.begin() , extensions.end(), extension);
}