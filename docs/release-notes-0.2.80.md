# Visions of Grandshelt 0.2.80 Beta

This beta supports FINAL FANTASY RESONANCE on Windows x64, Steam build 24250053 (game version 1.0.1.0).

**Mobliz Shipyard.** When you browse navigation targets near the save point before the rooftop, the mod splits long route checks across frames and reuses verified walking segments. The rooftop chest, elevator call button, and next Story step were available in testing.

In a matched replay at the rooftop save point, the longest frame gap while cycling Objects dropped from 502 ms to 42 ms. Exits dropped from 454 ms to 33 ms, and All dropped from 506 ms to 129 ms. Both save points, the rooftop chest and elevator routes, and the world-map exit were checked in the copied game.

## Update

Close the game. In Amethyst, refresh **Buu’s Mods**, find **Visions of Grandshelt**, and select **0.2.80 Beta**. [Amethyst Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager) · [Buu’s Mods catalog](https://github.com/buu420/buu-s-mods)

For a manual update, extract the Windows ZIP into the Steam game folder. Back up an existing `FFRS/Binaries/Win64/dwmapi.dll` if you use a separate loader. Install the Microsoft .NET 9 Desktop Runtime for Windows x64, start your screen reader, then launch from Steam. [Microsoft .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0)

If you are updating manually from 0.2.52, follow the previous instructions for cleaning up retired recordings. [0.2.54 upgrade notes](https://github.com/buu420/visions-of-grandshelt/releases/tag/v0.2.54)

## Beta testing

Near the save point before the rooftop, use **Home/End** to switch between Objects, Exits, and All, then press **Page Up/Page Down** to cycle targets. Listen for stutter in the save-point cue while browsing. Audio was muted in the copied-game replay.

If browsing still stalls, include the save point, category, and selected target. Attach `ResonanceAccess.log` if available. The reader logs this beta as `0.2.80-dev`. [Report a bug](https://github.com/buu420/visions-of-grandshelt/issues)
