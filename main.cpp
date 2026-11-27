#include <iostream>
#include "color.h"
#include "vec3.h"


int main() {

    // Image
    auto aspectRatio = 16.0 / 9.0;
    int imageWidth = 400;

    // Calculate Image height and make sure that it is atleast 1
    int imageHeight = int(imageWidth / aspectRatio);
    imageHeight = (imageHeight < 1) ? 1 : imageHeight;

    // Viewport widths less than 1 are ok since they are real valued
    auto viewportHeight = 2.0;
    auto viewportWidth = viewportHeight * (double(imageWidth)/imageHeight);

    // Render
    std::cout << "P3\n" << imageWidth << ' ' << imageHeight << "\n255\n";
    
    for (int j = 0; j < imageHeight; j++) {
        std::clog << "\rScanlines remainging: " << (imageHeight - j) << ' ' << std::flush; 
        for (int i = 0; i < imageWidth; i++) {
            auto pixelColor = color(double(i)/(imageWidth-1), double(j)/(imageHeight-1), 0);
            writeColor(std::cout, pixelColor);
        }

    }

    std::clog << "\rDone.                        \n";
}