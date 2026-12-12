#include <math.h>
#include "Vector2.h"

float           vector2_length( Vector2  vec ) {
    return sqrtf( vec.x*vec.x + vec.y*vec.y );
}

void         vector2_normalize( Vector2* vec ) {
    const float len = vector2_length( *vec );
    vec->x /= len;
    vec->y /= len;
}

Vector2  vector2_get_normalize( Vector2  vec ) {
    Vector2 result = vec;
    const float len = vector2_length( vec );
    result.x  /= len;
    result.y  /= len;
    return result;
}

Vector2       vector2_subtract( Vector2 a, Vector2 b ) {
    Vector2 result = {
        .x = a.x - b.x,
        .y = a.y - b.y
    };
    return result;
}

float              dot_product( Vector2 a, Vector2 b ) {
    return a.x*b.x + a.y*b.y;
}