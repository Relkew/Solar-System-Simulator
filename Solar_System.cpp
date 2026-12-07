#include "Solar_System.h"
#include <iostream>
#include <cmath>
#include <string>
#include <fstream>

Solar_System::Solar_System(double Mass_Sun, double Mass_Jupiter, double Mass_Earth, double time,
                           bool enable_logging)
    : M_Sun(Mass_Sun), M_Jupiter(Mass_Jupiter), M_Earth(Mass_Earth), t(time), logging(enable_logging)
{
    t = 0.0;
    time_step = 0.01;

    if (logging)
    {
        time_log.reserve(1000000);
        Earth_log_x.reserve(1000000);
        Earth_log_y.reserve(1000000);
        Earth_log_z.reserve(1000000);
        Jupiter_log_x.reserve(1000000);
        Jupiter_log_y.reserve(1000000);
        Jupiter_log_z.reserve(1000000);
    }
}

double Solar_System::get_time() const
{
    return t;
}

Vec3 Solar_System::gravity(const Vec3& pos, double M)
{
    const double G = 4 * M_PI * M_PI;

    double r = std::sqrt(pos.x*pos.x + pos.y*pos.y + pos.z*pos.z);
    double factor = -G * M / (r*r*r);

    return {factor * pos.x, factor * pos.y, factor * pos.z};
}

Vec3 Solar_System::gravity_between(const Vec3& pos_target,
                                   const Vec3& pos_source,
                                   double mass_source)
{
    const double G = 4 * M_PI * M_PI;

    Vec3 r {
        pos_target.x - pos_source.x,
        pos_target.y - pos_source.y,
        pos_target.z - pos_source.z
    };

    double dist = std::sqrt(r.x*r.x + r.y*r.y + r.z*r.z);
    double factor = -G * mass_source / (dist*dist*dist);

    return { factor * r.x, factor * r.y, factor * r.z };
}

void Solar_System::update()
{
    double dt = time_step;

    // Earth acceleration = Sun + Jupiter
    Vec3 acc_E_sun     = gravity_between(Earth_pos,   {0.0, 0.0, 0.0}, M_Sun);
    Vec3 acc_E_jupiter = gravity_between(Earth_pos, Jupiter_pos, M_Jupiter);
    Vec3 Earth_acc_new {
        acc_E_sun.x + acc_E_jupiter.x,
        acc_E_sun.y + acc_E_jupiter.y,
        acc_E_sun.z + acc_E_jupiter.z
    };

    // Jupiter acceleration = Sun + Earth
    Vec3 acc_J_sun   = gravity_between(Jupiter_pos, {0.0, 0.0, 0.0}, M_Sun);
    Vec3 acc_J_earth = gravity_between(Jupiter_pos, Earth_pos, M_Earth);
    Vec3 Jupiter_acc_new {
        acc_J_sun.x + acc_J_earth.x,
        acc_J_sun.y + acc_J_earth.y,
        acc_J_sun.z + acc_J_earth.z
    };

    // Position update
    Vec3 Earth_pos_new {
        Earth_pos.x + Earth_vel.x * dt + 0.5 * Earth_acc.x * dt * dt,
        Earth_pos.y + Earth_vel.y * dt + 0.5 * Earth_acc.y * dt * dt,
        Earth_pos.z + Earth_vel.z * dt + 0.5 * Earth_acc.z * dt * dt
    };

    Vec3 Jupiter_pos_new {
        Jupiter_pos.x + Jupiter_vel.x * dt + 0.5 * Jupiter_acc.x * dt * dt,
        Jupiter_pos.y + Jupiter_vel.y * dt + 0.5 * Jupiter_acc.y * dt * dt,
        Jupiter_pos.z + Jupiter_vel.z * dt + 0.5 * Jupiter_acc.z * dt * dt
    };

    // Velocity update
    Earth_vel.x += 0.5 * (Earth_acc.x + Earth_acc_new.x) * dt;
    Earth_vel.y += 0.5 * (Earth_acc.y + Earth_acc_new.y) * dt;
    Earth_vel.z += 0.5 * (Earth_acc.z + Earth_acc_new.z) * dt;

    Jupiter_vel.x += 0.5 * (Jupiter_acc.x + Jupiter_acc_new.x) * dt;
    Jupiter_vel.y += 0.5 * (Jupiter_acc.y + Jupiter_acc_new.y) * dt;
    Jupiter_vel.z += 0.5 * (Jupiter_acc.z + Jupiter_acc_new.z) * dt;

    // Commit
    Earth_pos = Earth_pos_new;
    Earth_acc = Earth_acc_new;

    Jupiter_pos = Jupiter_pos_new;
    Jupiter_acc = Jupiter_acc_new;

    t += dt;


    if (logging)
    {
        time_log.push_back(t);
        Earth_log_x.push_back(Earth_pos.x);
        Earth_log_y.push_back(Earth_pos.y);
        Earth_log_z.push_back(Earth_pos.z);
        Jupiter_log_x.push_back(Jupiter_pos.x);
        Jupiter_log_y.push_back(Jupiter_pos.y);
        Jupiter_log_z.push_back(Jupiter_pos.z);
    }
}

void Solar_System::write_csv(const std::string &filename)
{
    std::ofstream file(filename);

    file << "time,Earth_x,Earth_y,Earth_z,Jupiter_x,Jupiter_y,Jupiter_z\n";

    for (size_t i = 0; i < Earth_log_x.size(); i++)
    {
        file << time_log[i] << ","
             << Earth_log_x[i] << "," << Earth_log_y[i] << "," << Earth_log_z[i] << ","
             << Jupiter_log_x[i] << "," << Jupiter_log_y[i] << "," << Jupiter_log_z[i]
             << std::endl;
    }

    file.close();
}