#include <stddef.h>

#include "uCanvas_math.h"

/**
 * @brief Test two axis-aligned rectangles for a positive-area overlap.
 *
 * Two rectangles overlap only when they intersect on both axes with a
 * strictly positive-area intersection. Using ">=" (rather than ">") for
 * the separation test is what makes edge-touching rects (e.g. rect A's
 * right edge == rect B's left edge) correctly report "no overlap" -
 * a zero-width/height intersection is not a real overlap and must not
 * trigger a dirty-rect merge.
 */
bool uCanvas_RectOverlap(const uCanvas_Rect_t *a, const uCanvas_Rect_t *b)
{
    if (a == NULL || b == NULL) {
        return false;
    }

    /* If one rectangle starts at/after the other's far edge on either
     * axis, they are separated (or merely touching) on that axis, so
     * they cannot overlap. */
    if (a->x >= b->x + b->w) {
        return false;
    }
    if (b->x >= a->x + a->w) {
        return false;
    }
    if (a->y >= b->y + b->h) {
        return false;
    }
    if (b->y >= a->y + a->h) {
        return false;
    }

    return true;
}
