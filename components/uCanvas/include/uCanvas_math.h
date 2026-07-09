#ifndef UCANVAS_MATH_H
#define UCANVAS_MATH_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Axis-aligned bounding box used by the dirty-rect merge logic
 *        in the scene renderer.
 *
 * (x, y) is the top-left corner, (w, h) is the width/height in pixels.
 */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
} uCanvas_Rect_t;

/**
 * @brief Determine whether two rectangles overlap (i.e. share a
 *        non-zero-area intersection).
 *
 * Rectangles that merely touch edge-to-edge (zero-area intersection)
 * are NOT considered overlapping, since merging them into a single
 * dirty rect would waste render bandwidth for no benefit.
 *
 * @param a First rectangle.
 * @param b Second rectangle.
 * @return true if the rectangles have a positive-area intersection,
 *         false otherwise (including edge-touching or fully disjoint).
 */
bool uCanvas_RectOverlap(const uCanvas_Rect_t *a, const uCanvas_Rect_t *b);

#ifdef __cplusplus
}
#endif

#endif /* UCANVAS_MATH_H */
