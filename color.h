#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"
#include "rtweekend.h"
#include "interval.h"
#include <array>


using color = vec3;

std::array<unsigned char, 3> color_to_bytes(const color& pixel_color) {
    auto r = pixel_color.x();
    auto g = pixel_color.y();
    auto b = pixel_color.z();

    // Translate [0,1] to [0,255]
    static const interval intensity(0.000, 0.999);
    int rbyte = int(256 * intensity.clamp(r));
    int gbyte = int(256 * intensity.clamp(g));
    int bbyte = int(256 * intensity.clamp(b));

    //Write out the pixel color componenets;
    return { static_cast<unsigned char>(rbyte), static_cast<unsigned char>(gbyte), static_cast<unsigned char>(bbyte) };
}

void write_color(std::ostream& out, const color& pixel_color) {
    std::array<unsigned char, 3> written_color = color_to_bytes(pixel_color);

    //Write out the pixel color componenets;
    out << written_color[0] << ' ' << written_color[1] << ' ' << written_color[2] << '\n';
}



#endif