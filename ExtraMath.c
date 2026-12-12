#include "ExtraMath.h"

float       lerp( float a, float b, float t ) {
    return (1.0f - t)*a + t*b;
}

float smoothstep( float x ) {
    return 3 * x*x - 2 * x*x*x;
}
