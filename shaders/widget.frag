// Copyright (c) 2026 Mikhail Grushinskiy

#version 450

// Coverage from signed distances in framebuffer pixels. The software renderer
// in src/graphics/software_renderer.cpp evaluates the same expressions.

layout(location = 0) in vec2 local;
layout(location = 1) flat in vec4 shapeA;
layout(location = 2) flat in vec4 shapeB;
layout(location = 3) flat in vec4 fillColor;
layout(location = 4) flat in vec4 strokeColor;
layout(location = 5) flat in uint shapeKind;

layout(location = 0) out vec4 outputColor; // Premultiplied.

layout(set = 0, binding = 0) uniform sampler2D atlas;

float cover(float inside) { return clamp(inside + 0.5, 0.0, 1.0); }

vec4 premultiply(vec4 color) { return vec4(color.rgb * color.a, color.a); }

float edge(vec2 p, vec2 from, vec2 to) {
    vec2 along = to - from, offset = p - from;
    return (along.x * offset.y - along.y * offset.x) / length(along);
}

void main() {
    vec4 color = premultiply(fillColor);
    float coverage;
    if (shapeKind == 4u) {
        float field = textureLod(atlas, local / vec2(textureSize(atlas, 0)), 0.0).r;
        coverage = cover((field - 0.5) * shapeB.x);
    } else if (shapeKind == 0u) {
        vec2 q = abs(local) - shapeA.xy + shapeB.x;
        float inside = shapeB.x - min(max(q.x, q.y), 0.0) - length(max(q, 0.0));
        coverage = min(cover(inside), cover(local.y + shapeA.y - shapeB.z));
        if (shapeB.y > 0.0) color = mix(premultiply(strokeColor), color, cover(inside - shapeB.y));
    } else if (shapeKind == 1u) {
        float distance = length(vec2(max(abs(local.x) - shapeA.x, 0.0), local.y));
        coverage = min(cover(shapeA.y - distance), 2.0 * shapeA.y);
    } else if (shapeKind == 2u || shapeKind == 3u) {
        vec2 p = vec2(abs(local.x), local.y);
        vec2 end = shapeB.zw; // Sine and cosine of half the sweep.
        bool beyond = end.y * p.x > end.x * p.y;
        float radial = abs(length(p) - shapeA.z);
        if (shapeKind == 2u) {
            coverage = cover(shapeA.w - (beyond ? length(p - end * shapeA.z) : radial));
        } else {
            // On the far side of the centre from its end, the arc has no edge nearby.
            float cut = end.y < 0.0 && p.y > 0.0 ? 1.0 : end.x * p.y - end.y * p.x;
            coverage = cover(shapeA.w - radial) * cover(cut);
        }
        coverage = min(coverage, 2.0 * shapeA.w);
    } else if (shapeKind == 5u) {
        coverage = cover(min(edge(local, shapeA.xy, shapeA.zw),
                             min(edge(local, shapeA.zw, shapeB.xy), edge(local, shapeB.xy, shapeA.xy))));
    } else {
        coverage = cover(shapeA.z - length(local));
        float side; // Share of the second color.
        if (shapeKind == 6u) {
            side = cover(dot(local, shapeB.xy) - shapeA.w);
        } else {
            float chord = sqrt(max(shapeA.z * shapeA.z - local.y * local.y, 0.0001));
            float slope = shapeA.w * local.y / chord;
            side = 1.0 - cover((local.x * shapeB.x - shapeA.w * chord) / sqrt(1.0 + slope * slope));
        }
        color = mix(color, premultiply(strokeColor), side);
    }
    outputColor = color * coverage;
}
