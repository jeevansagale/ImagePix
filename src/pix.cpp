#include "../include/minicv/pix.hpp"

const array<string, 7> extensions ={
    ".pbm", ".pgm", ".ppm",
    ".pam", ".pnm", ".pfm"
};

// Utility functions
namespace pix {
    
    size_t Mat::getHeight() { return height; }
    size_t Mat::getWidth()  { return width;  }
    
    int Mat::getChannels() { return channels; }
    int Mat::getMaxValue() { return maxValue; }
    int Mat::getBitDepth() { return bitDepth; }

    uint16_t& Mat::at(size_t x, size_t y, int c) {
        return data[(y * width + x) * channels + c];
    }
}


// Constructor defination
namespace pix{

    // Defult constructor
    Mat::Mat(){
        height = width = 0;
        channels = bitDepth = maxValue = 0;
        data.resize(width * height * channels, 0);
    }


    // Defult for P6 
    Mat::Mat(size_t x, size_t y){
        if(x < 0 || y < 0) throw invalid_dimension("Dimensions can't be wrong\n");
        width = x;
        height = y;
        channels = DEFAULT_CHANNEL;
        bitDepth = DEAULT_BITDEPTH;
        maxValue = DEFAULT_MAXVALUE;
        data.resize(width * height * channels, 0);
    }


    // General constructor
    Mat::Mat(size_t x, size_t y, int c, int m){
        if(x < 0 || y < 0) throw invalid_dimension("Dimensions can't be wrong\n");
        if(c < 0) throw invalid_channel("Channels can't be negative\n");
        if(m < 0) throw invalid_maxValue("MaxValue can't be negative\n");
        width = x;
        height = y;
        channels = c;
        maxValue = m;
        bitDepth = ceil(log2(m + 1));
        data.resize(width * height * channels, 0);
    }

    // General constructor
    Mat::Mat(size_t x, size_t y, int c, int m, int b){
        if(x < 0 || y < 0) throw invalid_dimension("Dimensions can't be wrong\n");
        if(c < 0) throw invalid_channel("Channels can't be negative\n");
        if(m < 0) throw invalid_maxValue("MaxValue can't be negative\n");
        if(b < 0) throw invalid_bitDepth("Bit-Depth can't be negative\n");
        width = x;
        height = y;
        channels = c;
        maxValue = m;
        bitDepth = b;
        data.resize(width * height * channels, 0);
    }
}


// Image read and write
namespace pix{

    // READ image 
    Mat read_image(string path){
        ifstream file(path, ios::in | ios::binary);
        size_t x = 0, y = 0;
        int c = 0, m = 0;

        if(!file.is_open()) throw image_not_found("Image not found\n");
        if(!check_extension(path)) throw invalid_image_format("Only Netpbm formats allowed [convert the images]\n");
        
        string magic_number;
        file >> magic_number;

        file >> x >> y;

        if(magic_number == "P3" || magic_number == "P6"){
            c = 3;
        } else { c = 1; }

        if(magic_number == "P1" || magic_number == "P4"){
            m = 0;
        } else {
            file >> m;
            if(file.peek() == '\r') file.get();
            if(file.peek() == '\n') file.get();
        }

        Mat mat(x, y, c, m);

        if(magic_number == "P1" || magic_number == "P2"){
            for(size_t Y = 0; Y < y; Y++){
                for(size_t X = 0; X < x; X++){
                    ui16 bitmap;
                    file >> bitmap;

                    size_t index = (Y * x + X) * c;    
                    mat.data[index] = (magic_number == "P1") ? 1 - bitmap : bitmap;
                }
            }
        } else if(magic_number == "P3"){
            for(size_t Y = 0; Y < y; Y++){
                for(size_t X = 0; X < x; X++){
                    ui16 r, g, b;
                    file >> r >> g >> b;

                    size_t index = (Y * x + X) * c;    
                    mat.data[index    ] = r; 
                    mat.data[index + 1] = g; 
                    mat.data[index + 2] = b; 
                }
            }
        // Used chat gpt, i couldn't even fathom even this, I wrote it like, seeing and writing, 
        // I haven't done bit manipulation yet, i know the & and >>, like what they do. But they are like, idk. Sorry
        } else if(magic_number == "P4") {
            for(size_t Y = 0; Y < y; Y++){
                for(size_t byte = 0; byte < (x + 7)/ 8; byte++){
                    ui8 bits;
                    file.read(reinterpret_cast<char*>(&bits), 1);

                    for(size_t bit = 0; bit < 8 && byte * 8 + bit < x; bit++){
                        size_t X = byte * 8 + bit;
                        mat.data[Y * x + X] = (bits >> (7 - bit)) & 1;
                    }
                }
            }
        } else if(magic_number == "P5"){
            if(m < 256){
                for(auto &pixel : mat.data){
                    ui8 value;
                    file.read(reinterpret_cast<char*>(&value), 1);
                    pixel = value;
                }
            } else {
                for(auto &pixel : mat.data){
                    ui8 bytes[2];
                    file.read(reinterpret_cast<char*>(bytes), 2);
                    pixel = (bytes[0] << 8) | bytes[1];
                }
            }
        } else if(magic_number == "P6"){
            if(m < 256){
                for(auto& pixel : mat.data){
                    ui8 value;
                    file.read(reinterpret_cast<char*>(&value), 1);
                    pixel = value;
                }
            } else {
                for(auto& pixel : mat.data){
                    ui8 bytes[2];
                    file.read(reinterpret_cast<char*>(bytes), 2);
                    pixel = (bytes[0] << 8) | bytes[1];
                }
            }
        }

        file.close();
        return mat;
    }

    // WRITE IMAGE [EARLIER IMPLEMENTATION FOR P6 only]
    Mat write_image(string path, Mat &mat){
        ofstream file(path, ios::out | ios::binary);
        file.write(reinterpret_cast<char*>(mat.data.data()), mat.data.size() * sizeof(ui8));
        file.close();
        return mat;
    }



    void write_image_to_file(string path, Mat &mat){
        ofstream file(path, ios::out | ios::binary);
        
        file << "P5" << "\n";
        file << mat.getWidth() << " " << mat.getHeight() << "\n";
        file << 255 << "\n";

        file.write(reinterpret_cast<char*>(mat.data.data()), mat.getWidth() * mat.getHeight() * 3);

        file.close();
    }
    
}