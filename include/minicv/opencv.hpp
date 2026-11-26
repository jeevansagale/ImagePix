#pragma once
#include <endian.h>
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <fstream>


using std::cout, std::cin, std::cerr;
using std::vector, std::string;
using std::sort, std::clamp;
using std::ios, std::fstream, std::ofstream, std::ifstream;
using uc = unsigned char;

/**
So, creating a image processing library for .ppm format
first, user should be able to create and load .ppm files
and process them
I think using vector<uc> mat like in OpenCV and then converting that
1D vec --> 2D vec for like processing
It ONLY will support ppm formats
*/

/**
 @future plan: add CPU and GPU CUDA optimization 
*/

/**
ARCHITECTURE:
├── include
│   └── minicv
│       ├── color.hpp
│       ├── filter.hpp
│       ├── opencv.hpp
│       └── preprocess.hpp
├── main.cpp
└── src
    ├── color.cpp
    ├── filter.cpp
    ├── opencv.cpp
    └── preprocess.cpp

4 directories, 10 files
*/


/**
 @brief 
 filter     - Apply filters such as gaussian blur 
 color      - Apply color filters like invert color
 preprocess - Initial declaration 
 MAINFILE:
 opencv     - Main file combining containg image file and its attributes
*/


namespace pix {
    template <typename T>
    T clamp(T val , T low, T high);
    
    struct color{
    public:
        uc r, g, b;
        
        color();
        color(uc r, uc g, uc b);
        color(uc val);
    };

    struct image{
    public:
        int w , h, maxval;
        string type;
        
        image();
        image(int w, int h, int maxval);
        image(int w, int h, int maxval, string type);
        void get_file_info(string path);
    };


    class Mat{
    public:
        
    };
}