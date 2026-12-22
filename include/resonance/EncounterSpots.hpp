#pragma once
#include "resonance/Story.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
namespace resonance {
// PR #10. Only remember enemies actually displayed during this save session.
// These are previous encounters, never a prediction about the next fight.
struct EncounterSpots {
    struct Spot {std::string id,enemy;Vec3 position;};
    std::vector<Spot> places;
    std::string save;
    unsigned long long next{};
    void select(std::string_view key,bool continuing=false) {
        if(key.empty()||(!continuing&&key!=save))places.clear();
        save=key;
    }
    void observed(std::string_view enemy,Vec3 p,double scale) {
        if(save.empty()||enemy.empty()||!std::isfinite(scale)||scale<=0||
           !std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))return;
        for(const auto& point:places)if(point.enemy==enemy&&
            std::hypot(point.position.x-p.x,point.position.y-p.y)<25.*scale)return;
        if(places.size()>=48)places.erase(places.begin());
        places.push_back({"fight:"+std::to_string(++next),std::string(enemy),p});
    }
};
}
