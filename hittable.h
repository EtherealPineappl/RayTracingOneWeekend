#ifndef HITTABLE_H
#define HITTABLE_H

#include "rtweekend.h"

class hitRecord {
    public:
        point3 p;
        vec3 normal;
        double t;
        bool frontFace;

        void set_face_normal(const ray& r, const vec3& outwardNormal) {
            //The parameter 'outwardNormal' is assumed to have unit length
            frontFace = dot(r.direction(), outwardNormal) < 0;
            normal = frontFace ? outwardNormal : -outwardNormal;
        }
};

class hittable {
    public:
        virtual ~hittable() = default;

        virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;
};

#endif