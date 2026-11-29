#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>


using std::cout, std::cin, std::cerr;
using std::vector, std::string;
using std::invalid_argument, std::overflow_error, std::underflow_error, std::runtime_error;
using std::ios, std::fstream, std::ofstream, std::ifstream;


// Explicit custom errors for pix library
// Invalid image format
class invalid_image_format: public runtime_error{
public:
    explicit invalid_image_format(const string &msg): runtime_error(msg){}
};


// Invalid image type
class invalid_image_type: public runtime_error{
public:
    explicit invalid_image_type(const string &msg): runtime_error(msg){}
};


// File reading error
class error_opening_file: public runtime_error{
public:
    explicit error_opening_file(const string &msg): runtime_error(msg){}
};


// wrong input channels
class invalid_image_channel: public invalid_argument{
public:
    explicit invalid_image_channel(const string &msg): invalid_argument(msg){}
};

