// Resolve only a single selected row. Native paths between projected feet
// establish connectivity. They never drive the character. The normal walking
// query still checks the selected stop's live approach and clearance.
PickupStep connected_field_step(UObject* pawn,UObject* actor,int map,Vec3 feet,Vec3 goal) {
    if(map==1000||ground_travel(pawn)!=NativeGroundTravel::Walking||!finite(goal))return {};
    auto* system=nav_library(pawn);
    auto* mesh=system?walking_mesh(pawn,system,feet):nullptr;
    const bool baked=mesh&&current_walking_mesh(pawn,system,mesh);
    const auto api=direct_navigation_api();
    const auto project=baked?projection_function(system):nullptr;
    struct Anchor {Vec3 point; bool baked;};
    std::vector<Anchor> anchors;
    const auto anchor=[&](Vec3 p)->int {
        if(!finite(p))return -1;
        const auto surface=baked?project_navigation_with(project,pawn,system,mesh,p,{165.,165.,150.}):std::nullopt;
        if(!surface||!surface->on_mesh||std::abs(p.z-surface->position.z)>150.||
           std::hypot(p.x-surface->position.x,p.y-surface->position.y)>175.)anchors.push_back({p,false});
        else anchors.push_back({surface->position,true});
        return static_cast<int>(anchors.size())-1;
    };
    int remaining=192;
    const auto walk=[&](int a,int b) {
        if(!anchors[a].baked||!anchors[b].baked)return false;
        const auto p=anchors[a].point,q=anchors[b].point;
        if(std::hypot(p.x-q.x,p.y-q.y,p.z-q.z)<.5)return true;
        if(--remaining<0)return false;
        return direct_nav::find_path(api,pawn,system,mesh,p,q).valid;
    };
    const int from=anchor(feet),to=anchor(goal);
    const bool ladder=is(actor,L"/Script/mucha.CPP_MapGimmickLadder");
    if(from<0||to<0||(!ladder&&walk(from,to)))return {};
    const auto candidates=capture_field_connections(pawn);
    std::vector<field_links::Link> links;
    for(const auto& gate:candidates.gates) {
        UObject* landing=nullptr;
        for(auto* point:candidates.points) {
            if(read<int>(point,L"m_PointID",L"IntProperty")!=gate.point)continue;
            if(landing&&landing!=point){landing=nullptr;break;}
            landing=point;
        }
        if(!landing)continue;
        if(const auto p=tracked_actor_position(landing))
            links.push_back({pickups::gate(gate.id,gate.point),anchor(gate.entrance),anchor(*p)});
    }
    int selected=-1;
    for(auto* candidate:candidates.ladders) {
        const auto id=read<int>(candidate,L"m_UniqueId",L"IntProperty");
        const auto top=ladder_component_position(candidate,L"m_TopLandingPoint");
        const auto bottom=ladder_component_position(candidate,L"m_pBottomBoxComponent");
        if(!id||*id<0||!top||!bottom||top->z<=bottom->z)continue;
        const auto high=anchor(*top),low=anchor(*bottom);
        if(candidate==actor)selected=*id;
        for(bool down:{true,false}) {
            auto step=pickups::ladder(*id,down);
            step.map=map;
            if(resolve_pickup_step(pawn,candidate,step))
                links.push_back({step,down?high:low,down?low:high});
        }
    }
    if(ladder&&selected<0)return {};
    auto step=field_links::next(links,from,to,selected,walk);
    if(step.kind==PickupStep::Kind::Direct&&!links.empty()&&!candidates.rooms.empty()) {
        // A baked surface may end at a doorway or be absent altogether.
        // Accept only unambiguous section membership, never the nearest room.
        std::vector<int> rooms;
        for(const auto& a:anchors) {
            int room=-1;
            for(std::size_t i=0;i<candidates.rooms.size();++i) {
                if(!inside_box(candidates.rooms[i],a.point))continue;
                if(room>=0){room=-1;break;}
                room=int(i);
            }
            rooms.push_back(room);
        }
        const auto same_room=[&](int a,int b) {
            return rooms[a]>=0&&rooms[a]==rooms[b];
        };
        step=field_links::next(links,from,to,selected,same_room);
    }
    step.map=map;
    return step;
}
