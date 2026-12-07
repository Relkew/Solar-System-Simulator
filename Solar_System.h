#ifndef PROJECT_3_SOLAR_SYSTEM_H
#define PROJECT_3_SOLAR_SYSTEM_H

#include <cmath>
#include <string>
#include <vector>

struct Vec3 {
    double x, y, z;

    Vec3 operator+(const Vec3& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    Vec3 operator-(const Vec3& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    Vec3 operator*(double s) const {
        return {x * s, y * s, z * s};
    }

    Vec3 operator/(double s) const {
        return {x / s, y / s, z / s};
    }
};

class Solar_System
{
private:
    double M_Sun;
    double M_Jupiter;
    double M_Earth;
    double t;
    double time_step;
    bool logging;

    Vec3 Earth_pos {1.0, 0.0, 0.0};
    Vec3 Earth_vel {0.0, -2*M_PI, 0.0};
    Vec3 Earth_acc {0.0, 0.0, 0.0};

    Vec3 Jupiter_pos {5.2, 0.0, 0.0};
    Vec3 Jupiter_vel {0.0, -0.876897*M_PI, 0.0};
    Vec3 Jupiter_acc {0.0, 0.0, 0.0};

    Vec3 gravity(const Vec3& pos, double M); // optional, still valid
    Vec3 gravity_between(const Vec3& pos_target,
                         const Vec3& pos_source,
                         double mass_source); // <-- mass_source is double

public:
    // enable_logging = false skips the per-step history vectors (use for live visualization)
    Solar_System(double Mass_Sun, double Mass_Jupiter, double Mass_Earth, double time,
                 bool enable_logging = true);

    double get_time() const;
    Vec3 get_Earth_pos() const   { return Earth_pos; }
    Vec3 get_Jupiter_pos() const { return Jupiter_pos; }
    void update();

    std::vector<double> time_log;
    std::vector<double> Earth_log_x;
    std::vector<double> Earth_log_y;
    std::vector<double> Earth_log_z;
    std::vector<double> Jupiter_log_x;
    std::vector<double> Jupiter_log_y;
    std::vector<double> Jupiter_log_z;

    void record_state();                 // you can leave unimplemented if unused
    void write_txt(const std::string&);  // same
    void write_csv(const std::string& filename);
};

#endif // PROJECT_3_SOLAR_SYSTEM_H