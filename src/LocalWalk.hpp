#pragma once
#include "resonance/ActivationGoal.hpp"
#include <algorithm>
#include <functional>
#include <cmath>
#include <map>
#include <optional>
#include <queue>
#include <tuple>
#include <vector>

namespace resonance::field_links {
// A bounded search for gaps in a baked path. A cell is never evidence of
// support. Only a successful sweep from a reached neighbour can add a node.
// Quantize height separately so a crossing above the path cannot join it.
template<class Step,class Accept>
std::vector<Vec3> local_walk(Vec3 start,Vec3 goal,double spacing,Step step,Accept accept) {
    if(!(spacing>0.))return {};
    struct Node {int x,y,parent; Vec3 feet; double cost;};
    const auto distance=[&](Vec3 p) {return std::hypot(p.x-goal.x,p.y-goal.y,p.z-goal.z);};
    const auto level=[&](Vec3 p) {return int(std::round((p.z-start.z)/spacing));};
    using Key=std::tuple<int,int,int>;
    std::map<Key,int> seen{{{0,0,0},0}};
    std::vector<Node> nodes{{0,0,-1,start,0.}};
    using Rank=std::pair<double,int>;
    std::priority_queue<Rank,std::vector<Rank>,std::greater<Rank>> pending;
    pending.emplace(0.,0);
    constexpr int offsets[][2]={{1,0},{0,1},{-1,0},{0,-1},{1,1},{-1,1},{-1,-1},{1,-1}};
    while(!pending.empty()&&nodes.size()<512) {
        const auto index=pending.top().second;pending.pop();
        const auto n=nodes[index];
        const auto path=[&](Vec3 end) {
            std::vector<Vec3> out;
            if(std::hypot(n.feet.x-end.x,n.feet.y-end.y,n.feet.z-end.z)>.01)out.push_back(end);
            for(int i=index;i>0;i=nodes[i].parent)out.push_back(nodes[i].feet);
            std::reverse(out.begin(),out.end());
            return out;
        };
        if(index&&accept(n.feet))return path(n.feet);
        if(distance(n.feet)<spacing*3.5) {
            if(auto end=step(n.feet,goal);end&&accept(*end))return path(*end);
        }
        for(auto [dx,dy]:offsets) {
            const int x=n.x+dx,y=n.y+dy;
            if(seen.contains({x,y,level(n.feet)}))continue;
            const auto floor=step(n.feet,Vec3{start.x+x*spacing,start.y+y*spacing,n.feet.z});
            if(!floor)continue;
            const int next=int(nodes.size());
            if(!seen.emplace(Key{x,y,level(*floor)},next).second)continue;
            const double cost=n.cost+spacing*(dx&&dy?1.41421356:1.);
            nodes.push_back({x,y,index,*floor,cost});
            pending.emplace(cost+1.65*distance(*floor),next);
        }
    }
    return {};
}
}
