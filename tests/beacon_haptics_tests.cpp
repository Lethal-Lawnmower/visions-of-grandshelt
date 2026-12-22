#include "resonance/FeedbackPatterns.hpp"
#include "resonance/EncounterSpots.hpp"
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
    EncounterSpots history;
    history.observed("Goblin",{10,0,0},100);
    check(history.places.empty(),"no unidentified save data");
    history.select("first");history.observed("Goblin",{10,0,0},100);
    history.observed("Goblin",{250,0,0},100);
    check(history.places.size()==1,"group nearby encounters");
    const auto first=history.places[0].id;
    history.select("autosave",true);check(history.places.size()==1,"retain encounters across autosaves");
    history.select("earlier");check(history.places.empty(),"no progress across saves");
    history.observed("Goblin",{10,0,0},100);
    check(history.places.front().id!=first,"never retarget an older selection");
    history.select("");check(history.places.empty(),"title clears history");
    AudioSettings options;
    check(!options.haptic_fine&&!options.haptic_nearby&&!options.haptic_walls&&!options.haptic_battle&&
        !options.haptic_landing,"no changes to older controller preferences");
    options.haptic_nearby=options.haptic_walls=options.haptic_battle=options.haptic_landing=true;
    for(int cue=8;cue<16;++cue) {
        const auto kind=static_cast<Feedback>(cue);
        options.beacon_output=BeaconOutput::Audio;options.vibration_strength=65;
        check(!feedback_enabled(options,kind),"no unrequested vibration in Audio");
        options.beacon_output=BeaconOutput::Both;
        check(feedback_enabled(options,kind),"enabled extra cue");
        options.vibration_strength=0;
        check(!feedback_enabled(options,kind),"zero strength always mutes");
        const auto sample=feedback_pattern(cue,65,-1);
        check(sample.rumble.motors.left&&!sample.rumble.motors.right&&sample.count<=2,"event fallback grip");
        for(unsigned n=0;n<sample.count;++n)
            check(sample.notes[n].left&&!sample.notes[n].right&&sample.notes[n].frequency>0,"USB event grip");
    }
    for(int i=0;i<8;++i) {
        check(beacon_direction(i*45.)==i&&beacon_direction(i*45.-360.)==i,"stick-relative angle wraps");
        const auto pattern=beacon_pattern(i,100);
        const auto fine=feedback_pattern(i,100);
        check((fine.notes[0].left>0)==(pattern.motors.left>0)&&(fine.notes[0].right>0)==(pattern.motors.right>0)&&
            (fine.count==2)==pattern.pair,"USB agrees with the existing directions");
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
