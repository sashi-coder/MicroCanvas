/*
 * Host-native test for uCanvas_RectOverlap().
 *
 * Build (no ESP-IDF toolchain required, plain host compiler):
 *   cc -std=c11 -Wall -Wextra -Werror \
 *      -I components/uCanvas/include \
 *      test/native/test_rect_overlap.c components/uCanvas/uCanvas_math.c \
 *      -o test_rect_overlap
 *   ./test_rect_overlap    # exit code 0 == pass
 */

#include <stdio.h>
#include <stdlib.h>

#include "uCanvas_math.h"

static int g_failures = 0;

static void check(bool got, bool expected, const char *desc)
{
    if (got != expected) {
        fprintf(stderr, "FAIL: %s (expected %s, got %s)\n",
                desc, expected ? "true" : "false", got ? "true" : "false");
        g_failures++;
    } else {
        printf("PASS: %s\n", desc);
    }
}

int main(void)
{
    /* --- Genuinely overlapping rects --- */
    {
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 5, .y = 5, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), true, "overlapping rects (diagonal overlap)");
        check(uCanvas_RectOverlap(&b, &a), true, "overlapping rects are symmetric");
    }
    {
        /* b fully inside a */
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 100, .h = 100 };
        uCanvas_Rect_t b = { .x = 20, .y = 20, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), true, "one rect fully contains the other");
    }
    {
        /* identical rects */
        uCanvas_Rect_t a = { .x = 3, .y = 4, .w = 6, .h = 7 };
        uCanvas_Rect_t b = { .x = 3, .y = 4, .w = 6, .h = 7 };
        check(uCanvas_RectOverlap(&a, &b), true, "identical rects overlap");
    }
    {
        /* overlap by a single pixel */
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 9, .y = 9, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), true, "single-pixel overlap");
    }

    /* --- Edge-touching rects (zero-area intersection) --- */
    {
        /* a's right edge == b's left edge, same y range */
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 10, .y = 0, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), false, "horizontally edge-touching rects do not overlap");
        check(uCanvas_RectOverlap(&b, &a), false, "horizontally edge-touching rects (swapped) do not overlap");
    }
    {
        /* a's bottom edge == b's top edge, same x range */
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 0, .y = 10, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), false, "vertically edge-touching rects do not overlap");
        /* swapped order: a's top edge == b's bottom edge */
        check(uCanvas_RectOverlap(&b, &a), false, "vertically edge-touching rects (swapped) do not overlap");
    }
    {
        /* corner touching only (single point) */
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 10, .y = 10, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), false, "corner-touching rects do not overlap");
    }

    /* --- Fully disjoint rects --- */
    {
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 100, .y = 100, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), false, "fully disjoint rects do not overlap");
    }
    {
        /* one pixel gap past the edge (off-by-one) */
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        uCanvas_Rect_t b = { .x = 11, .y = 0, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), false, "one-pixel gap past the edge does not overlap");
    }
    {
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 5, .h = 5 };
        uCanvas_Rect_t b = { .x = 5, .y = 5, .w = 5, .h = 5 };
        check(uCanvas_RectOverlap(&a, &b), false, "diagonally corner-touching rects do not overlap");
    }
    {
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 0, .h = 0 };
        uCanvas_Rect_t b = { .x = 0, .y = 0, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(&a, &b), false, "zero-area rect never overlaps");
    }

    /* --- NULL-safety --- */
    {
        uCanvas_Rect_t a = { .x = 0, .y = 0, .w = 10, .h = 10 };
        check(uCanvas_RectOverlap(NULL, &a), false, "NULL first pointer does not overlap");
        check(uCanvas_RectOverlap(&a, NULL), false, "NULL second pointer does not overlap");
        check(uCanvas_RectOverlap(NULL, NULL), false, "both pointers NULL does not overlap");
    }

    if (g_failures > 0) {
        fprintf(stderr, "\n%d check(s) FAILED\n", g_failures);
        return EXIT_FAILURE;
    }

    printf("\nAll checks PASSED\n");
    return EXIT_SUCCESS;
}
