#pragma once
#include <cstddef>
#include <cstdint>

// Borrowed views are valid only during submit on the engine thread. The caller
// supplies a private, zeroed RGBA canvas. Return true only after completion.
// No engine objects, texture pointers or output memory may escape the callback.
namespace krmotion {
struct Texture {
    const std::uint8_t *pixels;
    int width, height, pitch;
    std::uint64_t version; // zero means writable storage escaped, never cache across batches
};
struct Triangle {
    int left, top, right, bottom;
    int texture, opacity;
    double edge[3], dx[3], dy[3], u[3], v[3];
    bool topLeft[3];
    std::int64_t stepU, stepV;
    double scaleU = 1, scaleV = 1;
};
// Optional synchronous copy for a window-only image, never the logical target.
struct DisplaySink {
    void *context;
    void (*copy)(void *, const std::uint8_t *);
};
struct Batch {
    const Texture *textures;
    std::size_t textureCount;
    const Triangle *triangles;
    std::size_t triangleCount;
    int width, height, pitch;
    DisplaySink display{};
};
using Submit = bool (*)(void *, const Batch &, std::uint8_t *);
struct Backend {
    void *context;
    Submit submit;
};
} // namespace krmotion

// Install on the dedicated engine thread for the lifetime of a single session.
extern "C" void kr_motion_set_backend(krmotion::Backend backend) noexcept;
