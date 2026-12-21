#include "renderer.hpp"
#include "world.hpp"
#include "mesher.hpp"
#include <GLES3/gl3.h>
#include <android/log.h>
#include <cmath>
#include <cstdint>

#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "VoxelEngine", __VA_ARGS__)

namespace voxel {
static GLuint program = 0, vbo = 0, ibo = 0;
static GLsizei indexCount = 0;
static int screenW = 1, screenH = 1;
static float yaw = 0.7f, pitch = -0.45f;

static const char* vertexShader = R"(#version 300 es
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aColor;
uniform mat4 uMvp;
out vec3 vColor;
void main() { gl_Position = uMvp * vec4(aPos, 1.0); vColor = aColor; }
)";
static const char* fragmentShader = R"(#version 300 es
precision mediump float;
in vec3 vColor;
out vec4 frag;
void main() { frag = vec4(vColor, 1.0); }
)";

static GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        LOGE("Shader compilation failed: %s", log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

static void matMul(float* out, const float* a, const float* b) {
    for (int c = 0; c < 4; ++c) for (int r = 0; r < 4; ++r) {
        out[c * 4 + r] = 0;
        for (int k = 0; k < 4; ++k) out[c * 4 + r] += a[k * 4 + r] * b[c * 4 + k];
    }
}

static void perspective(float* m, float fov, float aspect, float nearPlane, float farPlane) {
    for (int i = 0; i < 16; ++i) m[i] = 0;
    const float t = 1.0f / std::tan(fov / 2.0f);
    m[0] = t / aspect; m[5] = t;
    m[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
    m[11] = -1.0f;
    m[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
}

static void lookAt(float* m, float ex, float ey, float ez, float cx, float cy, float cz) {
    float fx = cx - ex, fy = cy - ey, fz = cz - ez;
    const float fl = std::sqrt(fx * fx + fy * fy + fz * fz);
    fx /= fl; fy /= fl; fz /= fl;
    float sx = -fz, sy = 0, sz = fx;
    const float sl = std::sqrt(sx * sx + sz * sz);
    sx /= sl; sz /= sl;
    const float ux = sy * fz - sz * fy;
    const float uy = sz * fx - sx * fz;
    const float uz = sx * fy - sy * fx;
    float a[16] = {
        sx, ux, -fx, 0, sy, uy, -fy, 0,
        sz, uz, -fz, 0, 0, 0, 0, 1
    };
    a[12] = -(sx * ex + sy * ey + sz * ez);
    a[13] = -(ux * ex + uy * ey + uz * ez);
    a[14] = fx * ex + fy * ey + fz * ez;
    for (int i = 0; i < 16; ++i) m[i] = a[i];
}

void rendererCreate() {
    const GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShader);
    const GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader);
    if (!vs || !fs) return;

    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        LOGE("Program link failed: %s", log);
        glDeleteProgram(program);
        program = 0;
        return;
    }

    World world(0xC0FFEEu);
    Chunk chunk = world.generateChunk(0, 0);
    Mesh mesh = buildVisibleFaceMesh(chunk);
    indexCount = static_cast<GLsizei>(mesh.indices.size());

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(mesh.vertices.size() * sizeof(Vertex)),
        mesh.vertices.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(mesh.indices.size() * sizeof(std::uint32_t)),
        mesh.indices.data(), GL_STATIC_DRAW);

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.48f, 0.72f, 0.91f, 1.0f);
}

void rendererResize(int width, int height) {
    screenW = width;
    screenH = height;
    glViewport(0, 0, width, height);
}

void rendererLook(float dx, float dy) {
    yaw += dx * 0.004f;
    pitch = std::fmax(-1.45f, std::fmin(1.45f, pitch + dy * 0.004f));
}

void rendererDraw() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!program || !indexCount) return;

    const float dirX = std::cos(pitch) * std::cos(yaw);
    const float dirY = std::sin(pitch);
    const float dirZ = std::cos(pitch) * std::sin(yaw);

    float view[16], projection[16], mvp[16];
    lookAt(view, 24, 37, 48, 24 + dirX, 37 + dirY, 48 + dirZ);
    perspective(projection, 1.05f, static_cast<float>(screenW) / screenH, 0.1f, 180.0f);
    matMul(mvp, projection, view);

    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "uMvp"), 1, GL_FALSE, mvp);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(3 * sizeof(float)));
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
}
}
