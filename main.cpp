#include <iostream>
#include "include/minicv/pix.hpp"
#include "include/minicv/filter.hpp"
using std::cout;

int main(){
    pix::Mat image = pix::read_image("input.ppm");
    // pix::Mat out = image;
    pix::Mat out(image.getWidth(), image.getHeight(), 1, 255);
    pix::Mat2Grayscale(image, out);
    pix::write_image_to_file("output.pgm", out);
}