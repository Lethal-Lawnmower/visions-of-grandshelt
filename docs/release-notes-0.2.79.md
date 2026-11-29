# Visions of Grandshelt 0.2.79 Beta

This beta supports FINAL FANTASY RESONANCE on Windows x64, Steam build 24250053 (game version 1.0.1.0).

- **Magitek Armor mount.** The Deluxe Magitek Armor Key appearance now uses the mounted navigation controls on the world map. Thanks to Lethal-Lawnmower for the fix and for testing controller browsing and the manual beacon. [Pull request #1](https://github.com/buu420/visions-of-grandshelt/pull/1)
- **World-map landmarks.** Map Markers names reachable entrances and routes to their gates. Story guides you out of Felicitas and around the steep ground on the way to Kolobos Ruins.
- **Wind Shrine.** Story and Destinations guide you to the shrine entrance. Inside, navigation follows the lifts, walkways and passages toward the Wind Crystal and lists reachable pickups.
- **Manual beacon.** The beeps get faster as you get closer to the target. The same distance gives the same pace whether you walk or run. Direction still updates as you move and take turns.

## Update

Close the game. In Amethyst, refresh **Buu’s Mods**, find **Visions of Grandshelt**, and select **0.2.79 Beta**. [Amethyst Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager) · [Buu’s Mods catalog](https://github.com/buu420/buu-s-mods)

For a manual update, extract the Windows ZIP into the Steam game folder. Back up an existing `FFRS/Binaries/Win64/dwmapi.dll` if you use a separate loader. Install the Microsoft .NET 9 Desktop Runtime for Windows x64, start your screen reader, then launch from Steam. [Microsoft .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0)

If you are updating manually from 0.2.52, follow the instructions for cleaning up the retired recordings. [0.2.54 upgrade notes](https://github.com/buu420/visions-of-grandshelt/releases/tag/v0.2.54)

## Beta testing

If you have the Magitek Armor Key, ride with the Magitek Armor appearance and try **RB/R1** navigation browsing, the beacon, and auto-walk on the world map. Auto-walk on Magitek Armor still needs a tester check.

From Felicitas, select **Story** during **Go to the Kolobos Ruins**. Use the game's interaction control when prompted at an entrance. On the world map, try a named entrance in **Map Markers** and press **F8** for directions.

If a route fails, include the area, selected target, mount appearance if applicable, and last announcement. Attach `ResonanceAccess.log` if available. The reader logs this beta as `0.2.79-dev`. [Report a bug](https://github.com/buu420/visions-of-grandshelt/issues)
