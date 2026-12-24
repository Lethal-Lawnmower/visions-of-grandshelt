#pragma once
namespace resonance {
struct PickupStep {
    enum class Kind { Direct, Passage, Ladder, Lift, Library, Door, Monster, Boat };
    Kind kind{Kind::Direct};
    int id{},point{},other{-1},map{};
};
}
