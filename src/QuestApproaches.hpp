#pragma once
#include "resonance/Core.hpp"
#include <cmath>

namespace resonance::quest_approach {
// Positive values are native transition IDs. Only the two objectives on
// either side of Amelia's conversation use this route.
constexpr int local=-1,climb=-2,descend=-3;
constexpr int waterfall(int area,bool returning) {
    switch(area) {
    case 0:return returning?11:12;
    case 1:case 2:case 5:return returning?13:climb;
    case 3:return returning?descend:1;
    case 6:return returning?14:local;
    default:return local;
    }
}
inline int factory_warp(Vec3 p) {
    const auto plaza=std::hypot(p.x-10598,p.y-912);
    const auto shops=std::hypot(p.x-17628,p.y-4805);
    const auto house=std::hypot(p.x-16620,p.y+4948);
    if(plaza<=shops&&plaza<=house)return 7;
    return shops<=house?8:13;
}
}
