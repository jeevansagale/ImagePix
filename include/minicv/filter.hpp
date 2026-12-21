// Filters like grayscale, blur and idk
#include <cstdint>
#include <endian.h>
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <fstream>
#include <cmath>
#include "pix.hpp"
#include "../error.hpp"


using std::cout, std::cin, std::cerr;
using std::vector, std::string;
using std::sort, std::max, std::min;
using std::invalid_argument, std::overflow_error, std::underflow_error, std::runtime_error;
using std::ios, std::fstream, std::ofstream, std::ifstream;
using std::ceil, std::log2;
using ui8 = uint8_t;
using ui16 = uint16_t;
using ui32 = uint32_t;



namespace pix{
    // Eariler implementation is for P6
    void Mat2Grayscale(Mat &input, Mat &output);
}