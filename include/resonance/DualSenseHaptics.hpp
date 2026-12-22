#pragma once
// TheBlindOni (oni17): felt tones through a PS5 DualSense's motors.
// Over USB the DualSense is a 4-channel sound device; channels 3 and 4 drive the left and right
// grip motors. Playing short tones there gives far finer, more distinct feedback than rumble.
#include <memory>
#include <span>
#include <vector>

namespace resonance {
// oni32 (TheBlindOni), recipes from Lethal Lawnmower's Haptic Vision (docs/haptics-guide.md), with his blessing.
enum class HapticShape {
    Tap,    // firm start, even fall (the original cue shape)
    Knock,  // 3 ms attack, quick exponential fade: a thud low, a tick high
    Grain,  // a tiny fading tap; many of them make gravel or sand
    Ring,   // two partials 16 Hz apart that shimmer as they fade: metal
    Swell,  // rises and falls smoothly: a glow or a breath
    Air     // narrow noise around the pitch: moving air, a swoosh when it glides
};
struct HapticNote {
    double delay_seconds{};   // from now
    double frequency{250.};   // Hz; keep within about 50-300 for touch
    double seconds{.06};
    float left{1.f}, right{1.f}; // 0..1 per motor
    double roughness{};       // 0..1: adds a beating partner tone 9 Hz away (a buzzier texture)
    HapticShape shape{HapticShape::Tap};
    double glide_to{};        // Hz at the end of the note; 0 keeps the pitch
};

// Owned by the existing beacon. One backend renders each cue.
class DualSenseHaptics {
public:
    DualSenseHaptics();
    ~DualSenseHaptics();
    void configure(bool enabled,int strength);
    bool available() const;
    bool play(std::span<const HapticNote> notes);
    void cancel();
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
