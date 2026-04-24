#include "palette.h"

uint32_t bswap32(uint32_t a) {
    return (( a & 0x000000FF) << 24) |
           ((a & 0x0000FF00) << 8) |
           ((a & 0x00FF0000) >> 8) |
           ((a & 0xFF000000) >> 24);
}

std::vector<uint32_t> color_ramp{
    0xFFCCFFFF,
    0xFFB5F5FF,
    0xFF9DECFF,
    0xFF87E1FE,
    0xFF70D4FE,
    0xFF5ABFFE,
    0xFF49ABFE,
    0xFF4097FD,
    0xFF377CFD,
    0xFF2E5BFC,
    0xFF253DF4,
    0xFF1E21E6,
    0xFF2010D4,
    0xFF2502C0,
    0xFF2600A5,
    0xFF2600A1,
    0xFF260080
};