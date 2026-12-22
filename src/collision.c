#include "bombo/collision.h"

int bc_circle_aabb(float cx, float cy, float radius,
                   float left, float top, float right, float bottom) {
    const float closest_x = bc_clampf(cx, left, right);
    const float closest_y = bc_clampf(cy, top, bottom);
    const float dx = cx - closest_x;
    const float dy = cy - closest_y;
    return (dx * dx + dy * dy) < (radius * radius);
}

float bc_clampf(float value, float minimum, float maximum) {
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}
