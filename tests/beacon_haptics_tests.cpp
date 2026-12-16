#include "resonance/BeaconHaptics.hpp"
#include "resonance/Navigation.hpp"
#include <cstdlib>
#include <iostream>
using namespace resonance;
namespace {
void check(bool ok,const char* what) {
    if(!ok){std::cerr<<what<<'\n';std::exit(1);}
}
}
int main() {
    for(int i=0;i<8;++i) {
        check(beacon_direction(i*45.)==i&&beacon_direction(i*45.-360.)==i,"stick-relative angle wraps");
        const auto pattern=beacon_pattern(i,100);
        check(pattern.motors.left==(i==0||i>=4?65535:0),"left grip");
        check(pattern.motors.right==(i<=4?65535:0),"right grip");
        check(pattern.duration_ms==(i==2||i==6?220:90),"short and long taps");
        check(pattern.pair==(i>=3&&i<=5),"downward pair");
        check(pattern.on(0)&&pattern.on(pattern.duration_ms-1)&&!pattern.on(pattern.duration_ms),"first edge");
        check(pattern.on(180)==(i>=2&&i<=6)&&pattern.on(269)==pattern.pair&&!pattern.on(270),"second edge");
        check(!pattern.pair||(!pattern.on(179)&&pattern.on(180)),"gap stays 90 ms");
    }
    check(beacon_direction(23.,0)==0&&beacon_direction(28.,0)==1&&beacon_direction(-23.,7)==7,
        "small changes near a boundary do not flip the grip");
    check(beacon_pattern(0,0).motors.left==0&&beacon_pattern(0,50).motors.right==32768,"strength scales");
    check(haptic_interval_ms(0)==500&&haptic_interval_ms(6)==850&&haptic_interval_ms(1000000)==1200,
        "closer targets pulse faster with room for pairs");
    check(route_beacon_interval_ms(0)==220&&route_beacon_interval_ms(6)==710,"audio-only pacing preserved");
    AudioSettings settings;
    check(beacon_channels(settings,true,true)==BeaconChannels{true,false},"audio remains the default");
    settings.beacon_output=BeaconOutput::Both;
    check(beacon_channels(settings,true,true)==BeaconChannels{true,true},"both channels");
    check(beacon_channels(settings,true,false)==BeaconChannels{true,false},"silent pad leaves audio");
    check(beacon_channels(settings,false,true)==BeaconChannels{false,true},"no audio device");
    settings.beacon_volume=0;
    check(beacon_channels(settings,true,true)==BeaconChannels{false,true},"audio volume independent");
    settings.beacon_output=BeaconOutput::Vibration;
    settings.beacon_volume=100;
    check(beacon_channels(settings,true,true)==BeaconChannels{false,true},"vibration only");
    check(!beacon_channels(settings,true,false).any(),"disconnected uses speech");
    settings.vibration_strength=0;
    check(!beacon_channels(settings,true,true).any(),"muted motors use speech");
}
