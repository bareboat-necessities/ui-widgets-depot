// Copyright (c) 2026 Mikhail Grushinskiy

#version 450

// Expands one Primitive into a quad that hugs its shape. See draw_list.hpp.

layout(location = 0) in vec4 a;
layout(location = 1) in vec4 b;
layout(location = 2) in vec4 fill;
layout(location = 3) in vec4 stroke;
layout(location = 4) in uint kind;

layout(location = 0) out vec2 local;
layout(location = 1) flat out vec4 shapeA;
layout(location = 2) flat out vec4 shapeB;
layout(location = 3) flat out vec4 fillColor;
layout(location = 4) flat out vec4 strokeColor;
layout(location = 5) flat out uint shapeKind;

layout(constant_id = 0) const bool srgbTarget = false;
layout(constant_id = 1) const float glyphSpread = 3.0;

layout(push_constant) uniform Transform {
    vec2 scale; // Framebuffer pixels to clip space.
} transform;

vec4 targetColor(vec4 color) {
    if (!srgbTarget) return color;
    vec3 linear = mix(pow((color.rgb + 0.055) / 1.055, vec3(2.4)), color.rgb / 12.92,
                      lessThanEqual(color.rgb, vec3(0.04045)));
    return vec4(linear, color.a);
}

void main() {
    vec2 corner = vec2(gl_VertexIndex & 1, gl_VertexIndex >> 1);
    vec2 side = corner * 2.0 - 1.0;
    vec2 position;
    shapeA = a;
    shapeB = b;
    if (kind == 0u) { // box: local is relative to the centre.
        vec2 halfSize = (a.zw - a.xy) * 0.5;
        local = side * (halfSize + 1.0);
        position = (a.xy + a.zw) * 0.5 + local;
        shapeA = vec4(halfSize, 0.0, 0.0);
    } else if (kind == 1u) { // line: local runs along x from the middle.
        vec2 along = a.zw - a.xy;
        float size = length(along);
        vec2 unit = size > 0.0001 ? along / size : vec2(1.0, 0.0);
        local = side * vec2(size * 0.5 + b.x + 1.0, b.x + 1.0);
        position = (a.xy + a.zw) * 0.5 + unit * local.x + vec2(-unit.y, unit.x) * local.y;
        shapeA = vec4(size * 0.5, b.x, 0.0, 0.0);
    } else if (kind == 2u || kind == 3u) { // arc: local y points at its middle.
        float inner = a.z - a.w, outer = a.z + a.w;
        float cap = kind == 2u ? a.w + 1.0 : 1.0;
        float width = (b.w > 0.0 ? outer * b.z : outer) + cap;
        float low = (b.w > 0.0 ? inner : outer) * b.w - cap;
        local = vec2(side.x * width, mix(low, outer + 1.0, corner.y));
        vec2 up = vec2(b.x, -b.y);
        position = a.xy + up * local.y + vec2(b.y, b.x) * local.x;
    } else if (kind == 4u) { // glyph: local is the atlas position in texels.
        local = mix(b.xy, b.zw, corner);
        position = mix(a.xy, a.zw, corner);
        // Pixels covered by the full range of the distance field.
        shapeB.x = 2.0 * glyphSpread * (a.z - a.x) / (b.z - b.x);
    } else if (kind == 5u) { // triangle: local is the framebuffer position.
        vec2 low = min(min(a.xy, a.zw), b.xy) - 1.0, high = max(max(a.xy, a.zw), b.xy) + 1.0;
        local = mix(low, high, corner);
        position = local;
    } else { // horizon and moon: local is relative to the centre.
        local = side * (a.z + 1.0);
        position = a.xy + local;
    }
    fillColor = targetColor(fill);
    strokeColor = targetColor(stroke);
    shapeKind = kind;
    gl_Position = vec4(position * transform.scale - 1.0, 0.0, 1.0);
}
