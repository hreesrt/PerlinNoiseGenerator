#include "Utilities.h"

u64 pos_to_idx( u64 w, u64 h, u64 x, u64 y ) {
    if( x < 0 || x >= w || y < 0 || y >= h ) {
        return UINT64_MAX;
    }
    return x + y*w;
}