# Visions of Grandshelt 0.2.118 Beta

World map lists are shorter again. On foot or riding a chocobo, you can browse nearby places without scrolling through exits on disconnected islands. This restores the route checks and browsing order from 0.2.116.

## What changed

**All**, **People**, **Objects**, **Exits, doors and ladders** and **Save points** check walking routes on the world map. Interaction prompts come first, followed by other targets in distance order. Give the reader a moment to finish checking routes. More places can appear as it finishes.

On the same copied save outside Zoldaad, **All** went from 104 entries in 0.2.117 to 22 in this beta. The 11 exits and 11 objects matched 0.2.116 in the same order. Your count depends on where you are and what you’ve unlocked.

Airship navigation, Destinations, Regions, Story, Side Quests, Quest givers, radar treasure guidance and controller feedback are unchanged.

## Try it on the world map

- On the keyboard, use **Home** or **End** to change categories and **Page Up** or **Page Down** to choose a target. **F8** reads directions, **Delete** toggles the beacon and **Right Shift + Delete** toggles auto-walk.
- On a controller, hold **RB/R1** and use D-pad left or right for categories and up or down for targets. While holding **RB/R1**, click the left stick for the beacon or the right stick for auto-walk. Release both controls to start walking.

## Install or update

Close the game first. In [Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager), refresh [Buu’s Mods](https://github.com/buu420/buu-s-mods) and select **Visions of Grandshelt 0.2.118 Beta**. The Linux manager prepares the same package for Proton and sets the launch option.

For a manual install on either system, extract **Visions-of-Grandshelt-0.2.118-Windows.zip** beside `FFRS.exe`. Back up any other loader at `FFRS/Binaries/Win64/dwmapi.dll` first. You need the [Windows x64 .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0). On Linux, install it inside the game's Proton prefix.

**Manual Linux installs only** need this Steam launch option. Replace the path with your game folder. Keep the quotes and `%command%`.

```sh
sh "/path/to/FINAL FANTASY RESONANCE/ResonanceAccess/linux/resonance-access-proton.sh" %command%
```

Use **Proton 11** and start Orca before launching. A tester reported crashes with an earlier build on Proton Experimental. See the [Linux guide](https://github.com/buu420/visions-of-grandshelt/blob/v0.2.118/docs/linux.md) for troubleshooting.

Supported Steam builds are **27109489** (1.0.2.0) and **24250053** (1.0.1.0).

## What to test

Please try browsing on foot, on a chocobo and after landing the Enterprise. If you hear an unreachable target or a nearby place is missing, please include your location, travel mode, category, target and what the reader said. I’d also appreciate feedback on controller vibration and screen reader speech under Proton.

The session log is `ResonanceAccess.log` in `ResonanceAccess/Reloaded-II/Mods/Resonance.Access`. The startup line for this beta says `0.2.118-dev`.
