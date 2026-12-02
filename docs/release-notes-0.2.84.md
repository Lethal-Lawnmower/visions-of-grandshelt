# Visions of Grandshelt 0.2.84 Beta

This beta supports FINAL FANTASY RESONANCE on Windows x64, Steam build 24250053 (game version 1.0.1.0).

- **Water Shrine and Cave of Waters** have more reachable chests and pickups in Objects, plus clearer exit names. In Cave of Waters, guidance helps you find the waterfall chest and the raft for the return trip.
- **Audio descriptions** cover nine Esper summons, 17 Vision finishers including Crystal Braver, and three story scenes. English uses the included recordings.
- **Reset Battle Descriptions** is in System Menu → Accessibility Options after you load a save. Recorded battle descriptions play once per save. Press Confirm twice on this option to clear that save's battle-description history.

## Update

Close the game. In Amethyst, refresh **Buu's Mods**, find **Visions of Grandshelt**, and select **0.2.84 Beta**. [Amethyst Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager) · [Buu's Mods catalog](https://github.com/buu420/buu-s-mods)

For a manual update, extract the Windows ZIP into the Steam game folder. Back up an existing `FFRS/Binaries/Win64/dwmapi.dll` if you use a separate loader. Install the Microsoft .NET 9 Desktop Runtime for Windows x64, start your screen reader, then launch from Steam. [Microsoft .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0)

If you are updating manually from 0.2.52, follow the instructions for cleaning up retired recordings. [0.2.54 upgrade notes](https://github.com/buu420/visions-of-grandshelt/releases/tag/v0.2.54)

## Beta testing

Check Objects and Exits as you explore the Water Shrine and Cave of Waters. If you use Crystal Braver, listen for the three short descriptions during the animation. Use Reset Battle Descriptions to make recorded battle descriptions available again on that save.

In a copied-game test, auto-walk paused for a random encounter on the way to Mobliz Shipyard. The battle menu stayed on Attack until a direction was pressed, and auto-walk resumed after escaping. If the menu cycles in your game, attach `ResonanceAccess.log` and include how you started auto-walk and where the encounter happened. The reader logs this beta as `0.2.84-dev`. [Report a bug](https://github.com/buu420/visions-of-grandshelt/issues)
