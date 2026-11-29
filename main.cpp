#include "include/minicv/pix.hpp"

int main(){
    pix::Mat img = pix::imread("furina.ppm");

    cout << img.height << " " << img.width << "\n";
}