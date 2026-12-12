#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "SType.h"
#include "Vector2.h"
#include "Random.h"
#include "ExtraMath.h"
#include "Utilities.h"
#include "StringProcess.h"

#define DEFAULT_MAP_WIDTH       256
#define DEFAULT_MAP_HEIGHT      256
#define DEFAULT_SEED            38792957
#define DEFAULT_TILE_WIDTH      24
#define DEFAULT_FILE_NAME       "noise"
#define MAX_FILE_NAME_LENGTH    128


#define IDLE                      0
#define EXPECTING_WIDTH_ARG       0b00000001
#define EXPECTING_HEIGHT_ARG      0b00000010
#define EXPECTING_TILE_WIDTH_ARG  0b00000100
#define EXPECTING_SEED_ARG        0b00001000
#define EXPECTING_NAME_ARG        0b00010000

int main( int argc, char ** argv ) {
    u8 state = IDLE;
    
    i32 MAP_WIDTH  = DEFAULT_MAP_WIDTH;
    i32 MAP_HEIGHT = DEFAULT_MAP_HEIGHT;
    /* Each tiles' width */
    i32 tile_width = DEFAULT_TILE_WIDTH;
    i32 MAP_SEED   = DEFAULT_SEED;

    char OUTPUT_PATH[MAX_FILE_NAME_LENGTH];
    sprintf( OUTPUT_PATH, "./%s.pgm", DEFAULT_FILE_NAME );

    if( argc > 1 ) for( int i = 1; i < argc; ++i ) {
        if( state == IDLE ) {
            if     ( strcmp( argv[i], "-w" ) == 0 ) {
                state = EXPECTING_WIDTH_ARG;
            } // Image width
            else if( strcmp( argv[i], "-h" ) == 0 ) {
                state = EXPECTING_HEIGHT_ARG;
            } // Image height
            else if( strcmp( argv[i], "-t" ) == 0 ) {
                state = EXPECTING_TILE_WIDTH_ARG;
            } // Tile width
            else if( strcmp( argv[i], "-s" ) == 0 ) {
                state = EXPECTING_SEED_ARG;
            } // Seed
            else if( strcmp( argv[i], "-n" ) == 0 ) {
                state = EXPECTING_NAME_ARG;
            }  // Output name
            else {
                printf( "Failed to generate the perlin noise map for the unknown argument '%s'!\n", argv[i] );
                return -1;
            }
        }
        else {
            if( state == EXPECTING_NAME_ARG ) {
                sprintf( OUTPUT_PATH, "./%s.pgm", argv[i] );
            }
            else {
                i32 cnum = stoi( argv[i] );
                if( !get_stoi_success() ) {
                    printf( "Failed to generate the perlin noise map for the invalid parameter value!\n" );
                    return -2;
                }
                switch ( state )
                {
                    case EXPECTING_WIDTH_ARG: {
                        cnum = abs( cnum );
                        MAP_WIDTH = cnum;
                        break;
                    }
                    case EXPECTING_HEIGHT_ARG: {
                        cnum = abs( cnum );
                        MAP_HEIGHT = cnum;
                        break;
                    }
                    case EXPECTING_TILE_WIDTH_ARG: {
                        cnum = abs( cnum );
                        tile_width = cnum;
                        break;
                    }
                    case EXPECTING_SEED_ARG: {
                        MAP_SEED = cnum;
                        break;
                    }
                    default: {
                        printf( "Failed to generate the perlin noise map for the unkown exception!\n" );
                        break;
                    }
                }
            }
            state = IDLE;
        }
    }

    printf( "The map width  is %d\n", MAP_WIDTH );
    printf( "The map height is %d\n", MAP_HEIGHT );
    printf( "The tile width is %d\n", tile_width );
    printf( "The map  seed  is %d\n", MAP_SEED );
    printf( "The   output   is %s\n", OUTPUT_PATH );
    
    FILE* f = fopen( OUTPUT_PATH, "w+" );
    fprintf( f, "%s\n"   , "P2" );
    fprintf( f, "%d %d\n", MAP_WIDTH, MAP_HEIGHT );
    fprintf( f, "%d\n", 255 );
    
    /* The result perlin noise */
    float* result = (float*)malloc( sizeof(float) * MAP_WIDTH*MAP_HEIGHT );
    memset( result, 0b0, sizeof( float ) * MAP_WIDTH*MAP_HEIGHT );

    i32 horizontal_tiles, vertical_tiles;
    /* Horizontal tiles count */
    horizontal_tiles = MAP_WIDTH  / tile_width;
    /*  Vertical  tiles count */
    vertical_tiles   = MAP_HEIGHT / tile_width;
    if( MAP_WIDTH  % tile_width != 0 ) {
        horizontal_tiles += 1;
    }
    if( MAP_HEIGHT % tile_width != 0 ) {
        vertical_tiles   += 1;
    }

    Vector2** vertex_directions = malloc( sizeof(Vector2*) * (horizontal_tiles + 1) );
    for( int n = 0; n < horizontal_tiles + 1; ++n ) {
        vertex_directions[n] = malloc( sizeof( Vector2 ) * (vertical_tiles + 1) );
    }
    for( int x = 0; x < horizontal_tiles + 1; ++x ) {
        for( int y = 0; y < vertical_tiles + 1; ++y ) {
            float radian = random_float( 0.0f, 2.0f * PIE, MAP_SEED );
            vertex_directions[x][y].x = cosf( radian );
            vertex_directions[x][y].y = sinf( radian );
        }
    }
    
    Vector2** vertex = malloc( sizeof(Vector2*) * (horizontal_tiles + 1) );
    for( int n = 0; n < horizontal_tiles + 1; ++n ) {
        vertex[n] = malloc( sizeof( Vector2 ) * (vertical_tiles + 1) );
    }
    for( int x = 0; x < horizontal_tiles + 1; ++x ) {
        for( int y = 0; y < vertical_tiles + 1; ++y ) {
            vertex[x][y].x = (float)(x * tile_width) - 0.5f;
            vertex[x][y].y = (float)(y * tile_width) - 0.5f;
        }
    }
    
    i32 tile_i = 0, tile_j = 0;
    while( tile_i < horizontal_tiles && tile_j < vertical_tiles ) {
        for( i32 j = tile_j * tile_width; j < tile_j*tile_width + tile_width && j < MAP_HEIGHT; ++j ) {
            for( i32 i = tile_i * tile_width; i < tile_i*tile_width + tile_width && i < MAP_WIDTH; ++i ) {
                u64 index = pos_to_idx( MAP_WIDTH, MAP_HEIGHT, (u64)i, (u64)j );
                if( index != UINT64_MAX ) {
                    Vector2 cpos = {
                        .x = (float)i,
                        .y = (float)j
                    };
                    Vector2 from_tl = vector2_subtract( vertex[tile_i][tile_j]         , cpos );
                    Vector2 from_tr = vector2_subtract( vertex[tile_i + 1][tile_j]     , cpos );
                    Vector2 from_bl = vector2_subtract( vertex[tile_i][tile_j + 1]     , cpos );
                    Vector2 from_br = vector2_subtract( vertex[tile_i + 1][tile_j + 1] , cpos );
                    float dot_tl = dot_product( from_tl, vertex_directions[tile_i][tile_j] );
                    float dot_tr = dot_product( from_tr, vertex_directions[tile_i + 1][tile_j] );
                    float dot_bl = dot_product( from_bl, vertex_directions[tile_i][tile_j + 1] );
                    float dot_br = dot_product( from_br, vertex_directions[tile_i + 1][tile_j + 1] );
                    float horizontal_ratio = (float)(i % tile_width) / (float)tile_width;
                    float   vertical_ratio = (float)(j % tile_width) / (float)tile_width;
                    result[index] = 0.5f + 0.5f * lerp(
                        lerp( dot_tl, dot_tr, smoothstep( horizontal_ratio ) ),
                        lerp( dot_bl, dot_br, smoothstep( horizontal_ratio ) ),
                        smoothstep( vertical_ratio )
                    ) / (float)tile_width;
                }
            }
        }
        if( tile_i + 1 < horizontal_tiles ) ++tile_i;
        else if( tile_i + 1 >= horizontal_tiles ) {
            if ( tile_j + 1 < vertical_tiles ) {
                tile_i = 0;
                ++tile_j;
            }
            else break;
        }
    }

    for( int i = 0; i < MAP_WIDTH*MAP_HEIGHT; ++i ) {
        if( result[i] >= 0.0f ) {
            fprintf( f, "%d\t", (i32)( result[i] * 255.0f ) );
        }
        else fprintf( f, "%d\t", 255 );
        if( (i + 1) % MAP_WIDTH == 0 ) {
            fprintf( f, "%c", '\n' );
        }
    }

    for( int n = 0; n < horizontal_tiles + 1; ++n ) {
        free( vertex[n] );
    }
    free( vertex );

    for( int n = 0; n < horizontal_tiles + 1; ++n ) {
        free( vertex_directions[n] );
    }
    free( vertex_directions );

    free( result );
    fclose( f );
    printf( "Generated successfully!\n" );

    return 0;
}