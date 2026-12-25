#pragma once
#include <array>
#include <charconv>
#include <optional>
#include <string>
#include <string_view>

namespace resonance::merchant_ships {
// The five BP_MapGimmick_MerchantShip actors in Wld_GD. Each sails its own
// spline and offers one GimEv_MerchantShip event. Never name the stock.
struct Ship {
    int unique_id;
    int retired_flag;
    int main_progress;
    bool radar;
    const char* event;
};
inline constexpr std::array<Ship,5> ships{{
    {206,945,6010,false,"GimEv_MerchantShip_01"},
    {205,946,6100,false,"GimEv_MerchantShip_02"},
    {199,947,7000,false,"GimEv_MerchantShip_03"},
    {204,948,7060,false,"GimEv_MerchantShip_04"},
    {207,949,8000,true,"GimEv_MerchantShip_05"}}};
inline constexpr int radar_progress_slot=51;
inline constexpr int radar_progress_needed=23;

inline const Ship* ship(int unique_id) {
    for(const auto& candidate:ships)if(candidate.unique_id==unique_id)return &candidate;
    return nullptr;
}
// Mirrors each actor's authored VisibleCondition. Main progress 0 is the
// post-game state. The fifth ship also needs radar progress 23. Any unread
// value hides the ship rather than guessing.
inline bool shown(const Ship& ship,std::optional<bool> retired,std::optional<int> main,std::optional<int> radar) {
    if(retired!=false||!main||(*main!=0&&*main<ship.main_progress))return false;
    return !ship.radar||(radar&&*radar>=radar_progress_needed);
}

inline constexpr std::string_view marker_prefix="merchant:";
inline std::string marker_id(int unique_id) {return std::string(marker_prefix)+std::to_string(unique_id);}
// Only an exact marker for one of the five ships, so a beacon keeps the same ship.
inline std::optional<int> marker_ship(std::string_view id) {
    if(!id.starts_with(marker_prefix))return {};
    id.remove_prefix(marker_prefix.size());
    int value{};
    const auto [end,error]=std::from_chars(id.data(),id.data()+id.size(),value);
    if(id.empty()||error!=std::errc{}||end!=id.data()+id.size()||!ship(value)||marker_id(value).size()!=marker_prefix.size()+id.size())
        return {};
    return value;
}
}
