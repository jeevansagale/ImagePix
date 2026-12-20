#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>
#include <filesystem>

using std::cout, std::cin, std::cerr;
using std::vector, std::string;
using std::invalid_argument;
using std::overflow_error, std::underflow_error;
using std::runtime_error, std::out_of_range;
using std::ios, std::fstream, std::ofstream, std::ifstream;
using std::filesystem::path;


// Explicit custom errors for pix library
// Invalid image format
class image_not_found: public runtime_error{
public:
    explicit image_not_found(const string &msg): runtime_error(msg){}
};


// Invalid image type
class invalid_image_type: public runtime_error{
public:
    explicit invalid_image_type(const string &msg): runtime_error(msg){}
};


class invalid_image_format: public invalid_argument{
public:
    explicit invalid_image_format(const string &msg): invalid_argument(msg) {} 
};

// File reading error
class error_opening_file: public runtime_error{
public:
    explicit error_opening_file(const string &msg): runtime_error(msg){}
};


// wrong input channels
class overflow_ascii_error: public overflow_error{
public:
    explicit overflow_ascii_error(const string &msg): overflow_error(msg){}
};


// Overflow binary error in data attribute
class overflow_binary_error: public overflow_error{
public:
    explicit overflow_binary_error(const string &msg): overflow_error(msg){}
};


// Underflow Ascii error in data attribute
class underflow_ascii_error: public underflow_error{
public:
    explicit underflow_ascii_error(const string &msg): underflow_error(msg){}
};


// Underflow binary error in data attribute
class underflow_binary_error: public underflow_error{
public:
    explicit underflow_binary_error(const string &msg): underflow_error(msg){}
};



// Wrong dimenstion error due to negative dim
class invalid_dimension: public invalid_argument{
public:
    explicit invalid_dimension(const string &msg): invalid_argument(msg){}
};

// Wrong channel value
class invalid_channel: public invalid_argument{
public:
    explicit invalid_channel(const string &msg): invalid_argument(msg){}
};


// Wrong maxValue
class invalid_maxValue: public invalid_argument{
public:
    explicit invalid_maxValue(const string &msg): invalid_argument(msg){}
};


// Wrong bit depth
class invalid_bitDepth: public invalid_argument{
public:
    explicit invalid_bitDepth(const string &msg): invalid_argument(msg){}
};

class invalid_index: public out_of_range{
public:
    explicit invalid_index(const string &msg): out_of_range(msg) {}
};


