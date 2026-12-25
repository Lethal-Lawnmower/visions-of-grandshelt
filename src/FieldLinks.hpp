#pragma once
#include "resonance/PickupStep.hpp"
#include <algorithm>
#include <optional>
#include <span>
#include <vector>

// Directed edges join separate walkable surfaces. A door goes to its own
// transition point. Never infer a return trip by reversing a one-way door.
namespace resonance::field_links {
struct Link {
    PickupStep step;
    int enter, leave;
};
template<class Walk>
PickupStep next(std::span<const Link> links,int from,int goal,int ladder,Walk walk) {
    if(from<0||(goal<0&&ladder<0)||links.empty())return {};
    if(ladder<0&&walk(from,goal))return {};
    // Breadth first by number of manual actions. Each landing is expanded
    // at most once. A selected ladder can be approached from either end.
    struct Visit {int floor; PickupStep first;};
    std::vector<Visit> queue{{from,{}}};
    for(std::size_t cursor=0;cursor<queue.size();++cursor) {
        const auto [here,first]=queue[cursor];
        if(ladder<0&&cursor&&walk(here,goal))return first;
        if(ladder>=0) {
            for(const auto& link:links)
                if(link.step.kind==PickupStep::Kind::Ladder&&link.step.id==ladder&&
                   link.enter>=0&&walk(here,link.enter))return cursor?first:link.step;
        }
        for(const auto& link:links) {
            if(link.enter<0||link.leave<0||link.enter==link.leave||
               std::any_of(queue.begin(),queue.end(),[&](const Visit& v){return v.floor==link.leave;}))continue;
            if(walk(here,link.enter))queue.push_back({link.leave,cursor?first:link.step});
        }
    }
    return {};
}
}
