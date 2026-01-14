#version 330 core
layout(local_size_x = 128) in;

struct Particle {
    vec4 pos;
    vec4 vel;
};

layout(std430, binding = 0) buffer ParticleBuffer { Particle particles[]; };

void main() {
    uint id = gl_GlobalInvocationID.x;
    particles[id].pos.xyz += particles[id].vel.xyz;
    particles[id].vel.xyz *= 0.98; // Friction
}