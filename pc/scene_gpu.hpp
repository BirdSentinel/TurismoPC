#pragma once
#include "gpu_backend.hpp"
#include <vector>

namespace turismo {
// std430 input/output records shared with scene.comp. Each mesh has its
// own normalized camera matrix and clip planes.
struct SceneMatrix {
    int rotation[9], translation[3], planes[12];
    int near_z, focal, cx, cy, min_x, min_y, max_x, max_y;
    int camera[3], backface, flip, clip, pad[2];
    double affine[12], scale;
    unsigned limit, bias;
};
struct ScenePoint { int x,y,z; unsigned mesh; };
struct SceneFace { unsigned vertex[4], mesh, count, flags, pad; };
struct SceneVertex { int x,y,z; unsigned xy; double precise[3]; };
struct SceneResult {
    unsigned culled, clip_mask, count, cuts;
    // A clipped polygon references original corners 0..3, then the
    // intersections in creation order. Compact weights preserve PS1 rounding.
    unsigned corners[10], edges[12];
};
static_assert(sizeof(SceneMatrix)==272 && sizeof(ScenePoint)==16 && sizeof(SceneFace)==32);
static_assert(sizeof(SceneVertex)==40 && sizeof(SceneResult)==104);
struct SceneBatch {
    std::vector<SceneMatrix> matrices;
    std::vector<ScenePoint> points;
    std::vector<SceneFace> faces;
    std::vector<SceneVertex> vertices;
    std::vector<SceneResult> results;
    std::vector<unsigned> keys, order;
};
struct SceneCompute {
    virtual bool scene_enabled() const noexcept = 0;
    virtual void transform_scene(SceneBatch&) = 0;
protected:
    ~SceneCompute() = default;
};
inline SceneCompute* scene_compute() {
    auto* backend = gpu_raster_enabled() ? dynamic_cast<SceneCompute*>(gpu_backend()) : nullptr;
    return backend && backend->scene_enabled() ? backend : nullptr;
}
}
