#pragma once
#include "resonance/Core.hpp"
#include <algorithm>
#include <cmath>
#include <optional>
#include <string_view>

namespace resonance::quest_approach {
// Both outdoor Duggle chests are on the same connected street, although
// the local navigation mesh ends at the rock on the far side of the bridge.
inline int duggle_chest(int id,Vec3 p) {
    if(std::abs(p.z-61.)>25.)return 0;
    if(id==1&&std::hypot(p.x-500.,p.y-1500.)<20.)return 1;
    if(id==2&&std::hypot(p.x-900.,p.y+1400.)<20.)return 2;
    return 0;
}
// Each round has three different triggers but reuses the same three events.
// A caught moogle loses its event independently of the other two.
constexpr int mog_quest(int id) {
    return id>=500&&id<=508?34+(id-500)/3:0;
}
constexpr int mog_number(int id) {
    return mog_quest(id)?1+(id-500)%3:0;
}
constexpr std::string_view mog_tag_event(int id) {
    switch(mog_number(id)) {
    case 1:return "SubEv_C05_MogChase_05_NPC01";
    case 2:return "SubEv_C05_MogChase_05_NPC02";
    case 3:return "SubEv_C05_MogChase_05_NPC03";
    default:return {};
    }
}
constexpr bool active_moogle(int id,std::string_view event) {
    return !event.empty()&&event==mog_tag_event(id);
}

// Feet at observed crossings of the faster patrols. The moogles fly above
// barriers and even dive below the upper terrace. Their instantaneous Z
// cannot tell us which portal the player needs. Only a live prompt can tag.
struct MogCrossing { Vec3 feet; int area; };
constexpr std::optional<MogCrossing> mog_crossing(int id) {
    switch(id) {
    case 503:return MogCrossing{{12380.,0.,402.15},0};
    case 504:return MogCrossing{{20145.,925.,5312.15},3};
    case 505:return MogCrossing{{26025.,5560.,4902.15},3};
    case 506:return MogCrossing{{25128.,664.,4902.15},3};
    case 507:return MogCrossing{{26618.,-1078.,4897.15},3};
    case 508:return MogCrossing{{14655.,4200.,42.15},0};
    default:return {};
    }
}

inline bool at_mog_crossing(Vec3 feet,Vec3 goal) {
    return std::hypot(feet.x-goal.x,feet.y-goal.y)<=45.&&std::abs(feet.z-goal.z)<=42.;
}

// Moogle 1 flies outside both rails, up to seven metres from the centre.
// Sample the bridge opposite its current position, including the ramp.
// The caller still checks each proposed route and live floor.
inline std::optional<Vec3> mog_bridge(int id,Vec3 center,double offset=0.) {
    if(id!=500||!(center.x>=14000.&&center.x<=17150.&&std::abs(center.y-4200.)<=710.))return {};
    const double x=std::clamp(center.x+offset,14500.,16700.);
    const double rise=130.*std::clamp((x-15915.)/375.,0.,1.);
    return Vec3{x,4200.,42.15+rise};
}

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
