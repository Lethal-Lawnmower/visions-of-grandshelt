#pragma once
#include "resonance/ActivationGoal.hpp"
#include "resonance/Story.hpp"
#include "resonance/PickupStep.hpp"
#include "resonance/TreasureRadar.hpp"
#include "resonance/UnrealApi.hpp"
#include <string>
#include <string_view>
#include <vector>
namespace resonance {
// The current Journal selection can exist without a marker in this world.
// Map IDs authorize route planning only, never coordinates or hidden actors.
struct TrackedQuest {
    int id{};
    std::string title,destination,step;
    std::vector<int> goals;
    std::string prefix() const {return "side-quest:"+std::to_string(id)+":";}
    std::string journal_id() const {return prefix()+"journal";}
    bool operator==(const TrackedQuest&) const=default;
};
std::optional<TrackedQuest> capture_tracked_quest(unreal::UObject* pawn);

// A presented minimap icon, a verified tracked objective or a known
// world map entrance in flight.
// actor is valid only during the calling game-thread frame.
struct NativeMapMarker {
    std::string id, label;
    unreal::UObject* actor{};
    Vec3 position;
    bool side_quest{}, interactable{}, destination{}, flight_interaction{};
    int destination_map{};
    bool offer{},esper{};
};
std::optional<NativeMapMarker> resolve_pickup_step(unreal::UObject* pawn,unreal::UObject* pickup,const PickupStep&);
unsigned current_world_region(unreal::UObject* pawn);
// minimap_vm is the caller's current, owned and displayed CPP_VM_MiniMap. only_id limits
// the result to the requested marker or its currently usable approach.
std::vector<NativeMapMarker> capture_map_markers(unreal::UObject* pawn,unreal::UObject* game_instance,
    unreal::UObject* minimap_vm,std::string_view only_id={},std::string_view selected_esper={},bool flying=false);
bool thunderclap_esper_marker(unreal::UObject* actor);
std::optional<NativeMapMarker> capture_thunderclap_esper(unreal::UObject* pawn,std::string_view selected_esper);
// Read-only game-thread capture of current main QuestData, active area-wide
// quest actors and audited opening continuations. Never loads future assets.
StorySnapshot capture_story_input(resonance::unreal::UObject* controlled_pawn,const StorySnapshot& previous);
std::optional<ActivationBox> capture_antlion_sinkhole(resonance::unreal::UObject* pawn,Vec3 feet);
// Zoldaad's local rumor is separate from the Journal's tracked objective.
bool ifrit_rumor_available();
RadarSearch capture_treasure_radar();
// A Merchant Ship the world map currently shows: registered, visible, enabled,
// offering its event, and corroborated by its authored save condition.
// actor is valid only during the calling game-thread frame.
struct MerchantShipSighting {
    int id{};
    unreal::UObject* actor{};
    Vec3 position;
    bool interactable{};
};
std::vector<MerchantShipSighting> capture_merchant_ships(unreal::UObject* pawn,std::optional<int> only_id={});
// Resolve the currently active native interaction event without starting it.
std::string field_gimmick_event(resonance::unreal::UObject* actor);
bool field_gimmick_offers_event(resonance::unreal::UObject* actor,std::string_view expected);

// Crate and water observations authorize a lane. The caller must still prove
// the complete walking route using the live pawn capsule and floor queries.
struct StoryShrineBridgeRoute {
    ActivationBox bounds;
    std::vector<Vec3> turns;
};
bool is_story_shrine_bridge_goal(resonance::unreal::UObject* target,Vec3 goal);
std::optional<StoryShrineBridgeRoute> capture_story_shrine_bridge(resonance::unreal::UObject* pawn,
    resonance::unreal::UObject* target,Vec3 goal);
}
