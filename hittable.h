#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"

class hitRecord {
    public:
        point3 p;
        vec3 normal;
        double t;
};

class hittable {
    public:
        virtual ~hittable() = default;

        virtual bool hit(const ray& r, double rayTMin, double rayTMax, hitRecord& rec) const = 0;
};

#endif