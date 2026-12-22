#pragma once
#include "resonance/BeaconHaptics.hpp"
#include "resonance/DualSenseHaptics.hpp"
#include <array>
#include <string_view>

namespace resonance {
// The first eight values reuse the established directional patterns.
enum class Feedback { Person=8, Object, Shard, Chest, Save, Wall, Landing, Turn };
inline bool feedback_enabled(const AudioSettings& s, Feedback kind) {
    if(s.beacon_output==BeaconOutput::Audio||s.vibration_strength<=0)return false;
    switch(kind) {
    case Feedback::Landing:return s.haptic_landing;
    case Feedback::Turn:return s.haptic_battle;
    case Feedback::Wall:return s.haptic_walls;
    default:return s.haptic_nearby;
    }
}
inline Feedback object_feedback(std::string_view id) {
    if(id.find("FieldItem_Medal")!=id.npos)return Feedback::Shard;
    if(id.find("TreasureBox")!=id.npos)return Feedback::Chest;
    if(id.find("SavePoint")!=id.npos)return Feedback::Save;
    return Feedback::Object;
}
struct FeedbackPattern {
    BeaconPattern rumble{};
    std::array<HapticNote,2> notes{};
    unsigned count=1;
};
// Adapted from TheBlindOni's PR #10. Rhythm and grip agree with the Xbox
// practice directions. Fine feedback adds pitch and a distinct texture.
inline FeedbackPattern feedback_pattern(int cue,int strength,int side=0) {
    using Shape=HapticShape;
    FeedbackPattern out;
    if(cue<8) {
        out.rumble=beacon_pattern(cue,strength);
        out.notes[0]={0.,out.rumble.pair?105.:235.,out.rumble.duration_ms*.001,
            out.rumble.motors.left?1.f:0.f,out.rumble.motors.right?1.f:0.f,0.,Shape::Tap};
        if(out.rumble.pair) {
            out.notes[1]=out.notes[0];out.notes[1].delay_seconds=.18;out.count=2;
        }
        return out;
    }
    const float l=side>0?0.f:1.f,r=side<0?0.f:1.f;
    out.rumble=beacon_pattern(side<0?7:side>0?1:0,strength);
    auto& tap=out.notes[0];
    tap={0,150,.09,l,r,0.,Shape::Knock};
    switch(static_cast<Feedback>(cue)) {
    case Feedback::Person:tap.frequency=115;out.rumble.duration_ms=55;break;
    case Feedback::Object:tap.frequency=205;break;
    case Feedback::Shard:tap.frequency=295;tap.shape=Shape::Ring;tap.seconds=.24;out.rumble.pair=true;break;
    case Feedback::Chest:tap.frequency=80;tap.seconds=.18;out.rumble.duration_ms=180;break;
    case Feedback::Save:tap.shape=Shape::Swell;tap.seconds=.28;tap.glide_to=280;out.rumble.duration_ms=260;break;
    case Feedback::Wall:tap.shape=Shape::Tap;tap.frequency=65;tap.roughness=.7;out.rumble.duration_ms=120;break;
    case Feedback::Landing:
        tap={0,285,.26,l,r,0.,Shape::Air,90};out.notes[1]={.26,70,.11,l,r,0.,Shape::Knock};
        out.count=2;out.rumble.pair=true;out.rumble.duration_ms=130;break;
    case Feedback::Turn:
        tap.frequency=220;out.notes[1]={.12,300,.07,l,r,0.,Shape::Knock};
        out.count=2;out.rumble.pair=true;out.rumble.duration_ms=60;break;
    }
    return out;
}
}
