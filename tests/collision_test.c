#include <assert.h>
#include "bombo/collision.h"

int main(void) {
    assert(bc_circle_aabb(5.0f, 5.0f, 2.0f, 0.0f, 0.0f, 10.0f, 10.0f));
    assert(bc_circle_aabb(-0.5f, 5.0f, 1.0f, 0.0f, 0.0f, 10.0f, 10.0f));
    assert(!bc_circle_aabb(-5.0f, 5.0f, 1.0f, 0.0f, 0.0f, 10.0f, 10.0f));
    assert(bc_clampf(15.0f, 0.0f, 10.0f) == 10.0f);
    assert(bc_clampf(-2.0f, 0.0f, 10.0f) == 0.0f);
    return 0;
}
