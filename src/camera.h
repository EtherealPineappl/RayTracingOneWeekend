#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.h"
#include "material.h"
#include "third_party/stb_image_write.h"

#include <array>
#include <fstream>

class camera {
public:
	double aspect_ratio = 1.0;
	int image_width = 100;
	int samples_per_pixel = 10;
	int max_depth = 10; // Max num of ray bounces

	double vfov = 90; // Vertical view angle (FOV)
	point3 lookfrom = point3(0, 0, 0); // Point camera is looking from
	point3 lookat = point3(0, 0, -1); // Point the camera is looking at
	vec3 vup = vec3(0, 1, 0); // Camera-relative up direction

	double defocus_angle = 0; // Variation angle of rays through each pixel
	double focus_dist = 10; // Distance from camera look from point to plane of perfect focus

	int render(const hittable& world) {

		std::ofstream outFile("render.ppm");
		if (!outFile.is_open()) {
			std::cerr << "Error opening render.ppm" << std::endl;
			return 1;
		}

		initialize();

		outFile << "P3\n" << image_width << ' ' << image_height << "\n255\n";
		std::vector<unsigned char> png_pixels;
		png_pixels.reserve(image_width * image_height * 3);

		for (int j = 0; j < image_height; j++) {
			std::clog << "\rScanlines remainging: " << (image_height - j) << ' ' << std::flush;
			for (int i = 0; i < image_width; i++) {
				color pixel_color(0, 0, 0);
				for (int sample = 0; sample < samples_per_pixel; sample++) {
					ray r = get_ray(i, j);
					pixel_color += ray_color(r, max_depth, world);
				}
				write_color(outFile, pixel_samples_scale * pixel_color);

				std::array<unsigned char, 3> png_color_bytes = color_to_bytes(pixel_samples_scale * pixel_color);
				for (int c : png_color_bytes) {
					png_pixels.push_back(static_cast<unsigned char>(c));
				}
			}

		}

		// To PNG
		stbi_write_png("rendered.png", image_width, image_height, 3, png_pixels.data(), image_width * 3);


		std::clog << "\rDone.                        \n";
		return 0;
	}

private:
	int image_height;
	double pixel_samples_scale;
	point3 camera_center;
	point3 pixel_00_loc;
	vec3 pixel_delta_u;
	vec3 pixel_delta_v;
	vec3 u, v, w; // Camera frame basis vectors
	vec3 defocus_disk_u; // Defocus disk horizontal radius
	vec3 defocus_disk_v; // Defocus disk vertical redius

	void initialize() {
		image_height = int(image_width / aspect_ratio);
		image_height = (image_height < 1) ? 1 : image_height;

		pixel_samples_scale = 1.0 / samples_per_pixel;

		camera_center = lookfrom;

		// Viewport Dimensions
		auto theta = degrees_to_radians(vfov);
		auto h = std::tan(theta / 2);
		auto viewport_height = 2 * h * focus_dist;
		auto viewport_width = viewport_height * (double(image_width) / image_height);

		// Calculate the u, v, w unit basis vectors
		w = unit_vector(lookfrom - lookat);
		u = unit_vector(cross(vup, w));
		v = cross(w, u);

		// Calculate the vectors across the horizontl and down the vertical viewport edges
		vec3 viewport_u = viewport_width * u;
		vec3 viewport_v = viewport_height * -v;

		// Calculate horizontal and vertical delta vectors from pixel to pixel
		pixel_delta_u = viewport_u / image_width;
		pixel_delta_v = viewport_v / image_height;

		// Calculate the location of the upper left pixel
		auto viewport_upper_left = camera_center - (focus_dist * w) - viewport_u / 2 - viewport_v / 2;
		pixel_00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

		// Calculate the camera defocus disk basis vectors
		auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
		defocus_disk_u = u * defocus_radius;
		defocus_disk_v = v * defocus_radius;

	}
	ray get_ray(int i, int j) const {
		auto offset = sample_square();
		auto pixel_sample = pixel_00_loc
			+ ((i + offset.x()) * pixel_delta_u)
			+ ((j + offset.y()) * pixel_delta_v);

		auto ray_origin = (defocus_angle <= 0) ? camera_center : defocus_disk_sample();
		auto ray_direction = pixel_sample - ray_origin;

		return ray(ray_origin, ray_direction);
	}

	vec3 sample_square() const {
		return vec3(random_double() - 0.5, random_double() - 0.5, 0);
	}

	point3 defocus_disk_sample() const {
		auto p = random_in_unit_disk();
		return camera_center + (p[0] * defocus_disk_u) + (p[1] * defocus_disk_v);
	}

	color ray_color(const ray& r, int depth, const hittable& world) const {
		if (depth <= 0) {
			return color(0, 0, 0);
		}

		hit_record rec;

		if (world.hit(r, interval(0.001, infinity), rec)) {
			ray scattered;
			color attenuation;
			if (rec.mat->scatter(r, rec, attenuation, scattered)) {
				return attenuation * ray_color(scattered, depth - 1, world);
			}
			return color(0, 0, 0);
		}

		vec3 unit_direction = unit_vector(r.direction());
		auto a = 0.5 * (unit_direction.y() + 1.0);
		return (1.0 - a) * color(1.0, 1.0, 1.0) + a * color(0.5, 0.7, 1.0);
	}
};

#endif
