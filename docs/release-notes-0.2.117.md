# Visions of Grandshelt 0.2.117 Beta

Find the Enterprise’s radar treasures, follow the Ifrit rumor and choose a named pedestal in the Chamber of Arms. This beta also adds a Quest givers list, more guidance in flight and optional controller feedback.

## Finding your way

Use **Home** and **End** to change categories, then **Page Up** and **Page Down** to choose a target. On a controller, hold **RB/R1** and use D-pad left or right for categories and up or down for targets. Press **F8** for directions.

- **Treasures** appears in flight after you unlock the radar. The beacon guides you to the current search area. When you hear “In the search area,” slow down and use the game’s radar. **F5** repeats a visible clue. **F9** checks the next search, an upgrade reminder or completion of all 13.
- **Ifrit** starts with a rumor in Zoldaad. Choose the inn under **Exits, doors and ladders**, then the **Male Researcher** under **People** inside. Speak to him. Once the game reveals the volcano, choose **Espers** or **Map Markers** in flight. The minimap can stay hidden.
- **Chamber of Arms** lists all 12 pedestals by equipment type under **Objects** when active. Use the game’s interaction button to inspect one.
- **Quest givers** lists available quests with their characters when the game identifies them. Your tracked Journal objective stays in **Side Quests**.
- **Farming spots** in flight lets you return to places where you fought named enemies on the world map during this session. Encounters can vary. The list clears when you load another save or return to the title. You steer and land the ship.

Press **Delete** or **RB/R1 + left stick click** for the beacon. For auto-walk on foot, press **Right Shift + Delete** or **RB/R1 + right stick click**. Walking routes can now find more ways around obstacles. If you hear **“Direction only,”** the beacon points toward the target, including across walls or floors. Move manually and start auto-walk again once a walking route is available. In **Dragon’s Maw**, check **Exit to the island** and listen for any blocking monster under **People**.

## Trying the new vibration cues

Open **System**, then **Accessibility Options**, then **Feel each vibration**. Use left or right and Confirm to try cues for a person, object, Tablet Shard, chest, save point, wall, landing opportunity or battle turn.

Choose **Vibration** or **Both**, raise **Vibration strength** above zero and turn on the cues you want. The new switches start off. **Audio** keeps automatic vibration cues off. For a wired DualSense or DualSense Edge, try **PS5 fine haptics over USB** with one controller connected.

Thanks to [TheBlindOni](https://github.com/buu420/visions-of-grandshelt/pull/10) for contributing the navigation and controller work adapted for this beta.

## Install or update

Close the game first. In [Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager), refresh [Buu’s Mods](https://github.com/buu420/buu-s-mods) and select **Visions of Grandshelt 0.2.117 Beta**. The Linux manager prepares the same package for Proton and sets the launch option.

For a manual install on either system, extract **Visions-of-Grandshelt-0.2.117-Windows.zip** beside `FFRS.exe`. Back up any other loader at `FFRS/Binaries/Win64/dwmapi.dll` first. You need the [Windows x64 .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0). On Linux, install it inside the game's Proton prefix.

**Manual Linux installs only** need this Steam launch option. Replace the path with your game folder. Keep the quotes and `%command%`.

```sh
sh "/path/to/FINAL FANTASY RESONANCE/ResonanceAccess/linux/resonance-access-proton.sh" %command%
```

Use **Proton 11** and start Orca before launching. A tester reported crashes with an earlier build on Proton Experimental. See the [Linux guide](https://github.com/buu420/visions-of-grandshelt/blob/v0.2.117/docs/linux.md) for troubleshooting.

Supported Steam builds are **27109489** (1.0.2.0) and **24250053** (1.0.1.0).

## What to test

Please try the new routes and let me know where guidance drops or points the wrong way. I’d especially like feedback on physical controller patterns, USB DualSense connections and screen reader speech under Proton. The release checks used copied saves, virtual controller input and an offline Linux conversion.

Include the area, target, what you heard or felt, and your controller or Proton version if relevant. Please include the session’s `ResonanceAccess.log` from `ResonanceAccess/Reloaded-II/Mods/Resonance.Access`. The startup line for this beta says `0.2.117-dev`.
