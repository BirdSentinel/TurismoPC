#pragma once
#include <algorithm>
#include <cstdint>
namespace turismo {
// Native arithmetic for the sky renderer, not a CPU/register interpreter.
// PSX-SPX GTE Division Inaccuracy: integer UNR reciprocal refinement.
struct SkyProjection {std::uint32_t xy;bool error;};
inline unsigned sky_projection_ratio(unsigned h,unsigned z){
    if(h>=z*2)return 0x1ffff;
    unsigned shift=0;while((z<<shift)<0x8000)++shift;
    unsigned d=z<<shift,index=(d-0x7fc0)>>7;
    unsigned entry=std::max(0,int((0x40000/(index+0x100)+1)/2)-0x101);
    unsigned u=entry+0x101;
    d=(0x2000080-d*u)>>8;
    d=(0x80+d*u)>>8;
    return static_cast<unsigned>(std::min<std::uint64_t>(0x1ffff,(std::uint64_t(h<<shift)*d+0x8000)>>16));
}
// Projected screen range of a view. Original: the GTE/GPU signed 11-bit
// range -1024..1023 (a vertex outside it is a projection error). PC frames
// wider or taller than 320x240 (Hor+/Vert+) use wide_screen_range: at a
// wide field of view, projected x grows like tan(angle), so geometry that
// still crosses the screen edge has vertices thousands of columns past it.
// The wide range keeps those vertices exact instead of failing them.
struct ScreenRange {
    int min_x=-1024,min_y=-1024,max_x=1023,max_y=1023;
    bool wide=false; // also clip, rather than drop, sky/billboard polygons that fail projection
};
inline ScreenRange wide_screen_range(int logical_width,int logical_height){
    constexpr int margin=8192; // packets keep 16-bit coordinates
    return {-margin,-margin,logical_width-1+margin,logical_height-1+margin,true};
}
inline SkyProjection project_sky_vertex(int x,int y,int z,int h,int cx,int cy,const ScreenRange& range=ScreenRange{}){
    // y is already transformed with the original negated matrix row.
    bool error=x< -32768 || x>32767 || y< -32768 || y>32767 || z<0 || z>65535;
    unsigned depth=static_cast<unsigned>(std::clamp(z,0,65535));
    error|=unsigned(h)>=depth*2;
    auto ratio=sky_projection_ratio(static_cast<unsigned>(h),depth);
    auto screen=[&](int coordinate,int center,int low,int high){
        std::int64_t mac=std::int64_t(std::clamp(coordinate,-32768,32767))*ratio+std::int64_t(center)*65536;
        error|=mac<INT32_MIN || mac>INT32_MAX;
        auto value=mac>>16;error|=value<low || value>high;
        return static_cast<int>(std::clamp<std::int64_t>(value,low,high));
    };
    int sx=screen(x,cx,range.min_x,range.max_x),sy=screen(y,cy,range.min_y,range.max_y);
    return {std::uint16_t(sx)|(std::uint32_t(std::uint16_t(sy))<<16),error};
}
}
