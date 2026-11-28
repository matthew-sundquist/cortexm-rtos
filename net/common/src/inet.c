
#include <stdint.h>
#include "inet.h"


inline uint16_t htons(uint16_t hs)
{
    return ((hs & 0x00FF) << 8) | ((hs & 0xFF00) >> 8);
}

inline uint16_t ntohs(uint16_t ns)
{
    return ((ns & 0x00FF) << 8) | ((ns & 0xFF00) >> 8);
}
