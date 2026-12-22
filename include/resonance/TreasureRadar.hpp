#pragma once
#include "resonance/Navigation.hpp"
#include <array>
#include <optional>

namespace resonance {
struct RadarSearch {
    enum class State { Unavailable, Active, Upgrade, Complete };
    State state{};
    int number{};
    const char* region{};
    Vec3 area{};
    bool offshore{};
};

// Optional guide to approximate scan areas, in the order the Enterprise's
// radar searches them. Do not enumerate hidden pickups or their rewards.
template<class ReadFlag>
RadarSearch radar_search(int tier,int progress,ReadFlag flag) {
    struct Area {int step;const char* region;Vec3 centre;bool offshore{};};
    static constexpr std::array<Area,13> areas{{
        {0,"Olderion",{2500,2400,0},true}, {10,"Gronoa",{16200,-16000,0},true},
        {11,"Zoldaad",{-4800,16200,0}}, {12,"Pharm",{1100,-17800,0}},
        {13,"Mysidia",{-19400,-7000,0}}, {14,"Dirnado",{16600,-3000,0},true},
        {20,"Grandshelt",{13900,21100,0}}, {21,"Pharm",{-5300,-21900,0},true},
        {22,"Zoldaad",{-13300,13600,0},true}, {23,"Open sea",{-23900,5300,0}},
        {24,"Pharm",{4600,-9400,0},true}, {30,"Open sea",{-15600,-26400,0}},
        {31,"Open sea",{20600,14500,0}}
    }};
    // The tutorial signal at the crater is a Story objective. Only the
    // optional searches require flag 702 and the matching radar upgrade.
    if((tier!=20&&tier!=30&&tier!=40&&tier!=50)||progress<0||flag(702)!=true)return {};
    if(tier==50&&progress==32&&flag(716)==true)return {RadarSearch::State::Complete};
    if(((tier==20||tier==30)&&progress==14&&flag(708)==true)||
       (tier==40&&progress==23&&flag(712)==true))return {RadarSearch::State::Upgrade};
    if(progress<14?tier>30:progress<23?tier!=40:tier!=50)return {};
    for(int i=static_cast<int>(areas.size())-1;i>=0;--i) {
        const auto& area=areas[i];
        if(progress<area.step)continue;
        if(progress>31||flag(704+i)!=false||(i&&flag(703+i)!=true))return {};
        return {RadarSearch::State::Active,i+1,area.region,area.centre,area.offshore};
    }
    return {};
}
}
