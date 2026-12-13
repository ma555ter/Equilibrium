#include <stdio.h>
#include <math.h>

typedef struct { double x, y, z; } Vec3;

Vec3 cross(Vec3 a, Vec3 b) {
    return (Vec3){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

int main(void) {
    FILE *fp = fopen("equilibrium_trace.csv", "w");
    if (!fp) return 1;
    fprintf(fp, "step,time,roll_rad,pitch_rad,torque_norm\n");

    double m1 = 1.25, m2 = 1.20;
    double L = 1.0, I = 2.5, damping = 1.8, g = 9.81;
    double roll = 0.25, pitch = -0.15;
    double w_roll = 0.0, w_pitch = 0.0, dt = 0.01;

    for (int step = 0; step <= 1000; step++) {
        double t = step * dt;
        Vec3 r1 = { -L * cos(roll),  L * sin(roll),  0.15 * cos(pitch) };
        Vec3 r2 = {  L * cos(roll), -L * sin(roll), -0.10 * cos(pitch) };
        Vec3 f1 = { 0.0, -m1 * g, 0.0 };
        Vec3 f2 = { 0.0, -m2 * g, 0.0 };

        Vec3 tau1 = cross(r1, f1);
        Vec3 tau2 = cross(r2, f2);

        double tau_z = (tau1.z + tau2.z) - 4.5 * sin(roll) - damping * w_roll;
        double tau_x = (tau1.x + tau2.x) - 3.2 * sin(pitch) - damping * w_pitch;

        w_roll  += (tau_z / I) * dt;
        w_pitch += (tau_x / I) * dt;
        roll    += w_roll * dt;
        pitch   += w_pitch * dt;

        double tau_norm = sqrt(tau_x * tau_x + tau_z * tau_z);
        fprintf(fp, "%d,%.3f,%.6f,%.6f,%.6f\n", step, t, roll, pitch, tau_norm);
    }

    fclose(fp);
    printf("Simulation complete. Trace saved to equilibrium_trace.csv\n");
    return 0;
}
