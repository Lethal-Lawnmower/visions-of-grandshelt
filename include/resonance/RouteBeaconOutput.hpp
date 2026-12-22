#pragma once
#include "resonance/AudioSettings.hpp"
#include "resonance/FeedbackPatterns.hpp"
#include "resonance/FieldProximity.hpp"
#include "resonance/Navigation.hpp"
#include <memory>

namespace resonance {
class RouteBeaconOutput {
public:
    RouteBeaconOutput();
    ~RouteBeaconOutput();
    BeaconChannels channels(const AudioSettings&) const;
    bool preview(int direction);
    void cancel_preview();
    void notify(Feedback kind,int side=0);
    void set_settings(const AudioSettings&);
    void publish(NavigationMode mode,const std::optional<RouteBeaconCue>& cue);
    bool proximity_ready() const;
    void publish_proximity(FieldAudioFrame frame);
    void cancel_proximity();
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
