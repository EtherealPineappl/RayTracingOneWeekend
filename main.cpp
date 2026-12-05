#include "rtweekend.h"
#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"



color ray_color(const ray& r, const hittable& world) {
    hit_record rec;
    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color(1, 1, 1));
    }

}

int main() {

    // Image
    auto aspectRatio = 16.0 / 9.0;
    int imageWidth = 400;

    // Calculate Image height and make sure that it is atleast 1
    int imageHeight = int(imageWidth / aspectRatio);
    imageHeight = (imageHeight < 1) ? 1 : imageHeight;

    // World
    hittable_list world;

    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));

    // Camera
    auto focalLength = 1.0;
    auto viewportHeight = 2.0;
    auto viewportWidth = viewportHeight * (double(imageWidth)/imageHeight);
    auto cameraCenter = point3(0,0,0);

    // Calculate the vectors across the horizontal and down the vertical viewport edges
    auto viewportU = vec3(viewportWidth, 0, 0);
    auto viewportV = vec3(0, -viewportHeight, 0);

    // Calculate horizontal and vertical delta vectors from pixel to pixel
    auto PixelDeltaU = viewportU / imageWidth;
    auto PixelDeltaV = viewportV / imageHeight;

    // Calculate the location of the upper left pixel
    auto viewportUpperLeft = cameraCenter
                            - vec3(0, 0, focalLength) - viewportU/2 - viewportV/2;
    auto pixel00Loc = viewportUpperLeft + 0.5 * (PixelDeltaU + PixelDeltaV);

    // Render
    std::cout << "P3\n" << imageWidth << ' ' << imageHeight << "\n255\n";
    
    for (int j = 0; j < imageHeight; j++) {
        std::clog << "\rScanlines remainging: " << (imageHeight - j) << ' ' << std::flush; 
        for (int i = 0; i < imageWidth; i++) {
            auto pixelCenter = pixel00Loc + (i * PixelDeltaU) + (j * PixelDeltaV);
            auto rayDirection = pixelCenter - cameraCenter;
            ray r(cameraCenter, rayDirection);

            color pixelColor = ray_color(r, world);
            writeColor(std::cout, pixelColor);
        }

    }

    std::clog << "\rDone.                        \n";
}