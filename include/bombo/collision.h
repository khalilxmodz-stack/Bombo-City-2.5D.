#ifndef BOMBO_COLLISION_H
#define BOMBO_COLLISION_H
#ifdef __cplusplus
extern "C" {
#endif
int bc_circle_aabb(float cx, float cy, float radius,
                   float left, float top, float right, float bottom);
float bc_clampf(float value, float minimum, float maximum);
#ifdef __cplusplus
}
#endif
#endif
