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
class overflow_ascii_error: public overflow_error{
public:
    explicit overflow_ascii_error(const string &msg): overflow_error(msg){}
};


class overflow_bin_error: public overflow_error{
public:
    explicit overflow_bin_error(const string &msg): overflow_error(msg){}
};


class underflow_ascii_error: public underflow_error{
public:
    explicit underflow_ascii_error(const string &msg): underflow_error(msg){}
};


class underflow_bin_error: public underflow_error{
public:
    explicit underflow_bin_error(const string &msg): underflow_error(msg){}
};

