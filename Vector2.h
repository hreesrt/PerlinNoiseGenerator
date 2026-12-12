#pragma once

typedef struct {
    float x;
    float y;
} Vector2;

float            vector2_length( Vector2 vec );

void         vector2_normalize( Vector2* vec );

Vector2  vector2_get_normalize( Vector2  vec );

/* Returns a - b */
Vector2       vector2_subtract( Vector2 a, Vector2 b );

float              dot_product( Vector2 a, Vector2 b );