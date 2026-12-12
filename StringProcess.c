#include <string.h>
#include "StringProcess.h"

static u8 stoi_success = 0;

u8  is_number_ch( char _ch ) {
    return _ch >= '0' && _ch <= '9';
}

u8  ch_to_number( char _ch ) {
    if( !is_number_ch( _ch ) ) return 255;
    return (u8)(_ch - '0');
}

i32 stoi( const char* _str ) {
    i32 length = strlen( _str );
    if( length == 0 ) return 0;
    u8  is_negative = 0;
    if( _str[0] == '-' ) {
        if( length == 1 ) {
            stoi_success = 1;
            return 0;
        }
        else {
            is_negative = 1;
            length -= 1;
        }
    }
    if( length > 10 ) {
        stoi_success = 2;
        if( _str[0] == '-' ) {
            return  INT32_MIN;
        }
        else return INT32_MAX;
    }
    i32 result = 0;
    for( int i = is_negative ? 1 : 0; i < length; ++i ) {
        if(  result > INT32_MAX / 10 ) {
            stoi_success = 2;
            return INT32_MAX;
        }
        if( -result < INT32_MIN / 10 ) {
            stoi_success = 2;
            return INT32_MIN;
        }
        result *= 10;
        u8 num =  ch_to_number( _str[i] );
        if( num == 255 ) {
            stoi_success = 0;
            return 0;
        }
        else result += num;
    }
    stoi_success = 1;
    if( is_negative ) result *= -1;
    return result;
}

/* Returns 0 : Unable to convert */
/* Returns 1 : Converted successfully */
/* Returns 2 : Upperflow or downflow */
u8  get_stoi_success( void ) {
    return stoi_success;
}