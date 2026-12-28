// Gravity Lite — WebAssembly physics core (reference source).
// Built into gravity_lite_wasm.h by a hand-assembled encoder (no clang/
// wat2wasm in the audit sandbox); node-validated before shipping.
// Semantics mirror Cyanide/tweaks/gravitylite.h GravityLiteConfig
// (magnitude/bounce/friction/resistance) reduced to the integration core:
// N=8 items fall under gravity, bounce on floorY with bounce*friction
// restitution, air resistance drag, rest epsilon sticks velocity to 0.
// This file is the readable spec of the shipped .wasm bytes and is NOT
// compiled/linked into the app targets.
#include <stdint.h>

#define GL_N 8
static float gl_posv[GL_N];   // @0
static float gl_velv[GL_N];   // @32
static float gl_cfgv[6];      // @64: 0 magnitude 1 bounce 2 friction
                              //      3 resistance 4 floorY 5 restEps

void gl_reset(void) {
    for (int i = 0; i < GL_N; i++) { gl_posv[i] = 600.0f + 40.0f * (float)i; gl_velv[i] = 0.0f; }
    gl_cfgv[0] = 1500.0f; gl_cfgv[1] = 0.55f; gl_cfgv[2] = 0.9f;
    gl_cfgv[3] = 0.05f;   gl_cfgv[4] = 0.0f;  gl_cfgv[5] = 20.0f;
}

void gl_tick(float dt) {
    const float mag = gl_cfgv[0], bounce = gl_cfgv[1], fric = gl_cfgv[2];
    const float resist = gl_cfgv[3], floorY = gl_cfgv[4], rest = gl_cfgv[5];
    for (int i = 0; i < GL_N; i++) {
        float v = gl_velv[i] - mag * dt;
        v *= (1.0f - resist * dt);
        gl_velv[i] = v;
        float p = gl_posv[i] + v * dt;
        if (p < floorY) {
            p = floorY;
            v = -v * bounce * fric;
            if (v < rest && v > -rest) v = 0.0f;
            gl_velv[i] = v;
        }
        gl_posv[i] = p;
    }
}

float gl_pos(int i) { return gl_posv[i]; }
float gl_vel(int i) { return gl_velv[i]; }
int gl_count(void) { return GL_N; }
void gl_set_cfg(int idx, float v) { if (idx >= 0 && idx < 6) gl_cfgv[idx] = v; }
float gl_cfg(int idx) { return gl_cfgv[idx]; }
