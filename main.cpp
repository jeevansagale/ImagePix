#include "include/minicv/opencv.hpp"
using namespace pix;

int main(){
    pix::Mat img;
    img.open_file("furina.ppm");

    cout << img.path<< "\n";
    cout << img.c << "\n";
}