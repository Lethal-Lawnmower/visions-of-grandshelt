# Visions of Grandshelt 0.2.82 Beta

This beta supports FINAL FANTASY RESONANCE on Windows x64, Steam build 24250053 (game version 1.0.1.0).

- **Side Quests after battle.** The mod reads the visible minimap when field control returns, including when the battle overlay stays open. Side Quests keeps the tracked pin and the manual beacon resumes while the game still shows that pin.
- **Menu speech.** Moving focus in ordinary menus interrupts the previous announcement. Equipment & Abilities reads empty rows by slot number, for example “Ability slot 2. Empty.”
- **Vision Crystals.** Objects lists reachable, visible Crystals in Sanctums of Light. Selecting one gives you directions to the spot where the game starts the Vision scene. It drops out of the list after collection.

## Update

Close the game. In Amethyst, refresh **Buu’s Mods**, find **Visions of Grandshelt**, and select **0.2.82 Beta**. [Amethyst Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager) · [Buu’s Mods catalog](https://github.com/buu420/buu-s-mods)

For a manual update, extract the Windows ZIP into the Steam game folder. Back up an existing `FFRS/Binaries/Win64/dwmapi.dll` if you use a separate loader. Install the Microsoft .NET 9 Desktop Runtime for Windows x64, start your screen reader, then launch from Steam. [Microsoft .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0)

If you are updating manually from 0.2.52, follow the instructions for cleaning up retired recordings. [0.2.54 upgrade notes](https://github.com/buu420/visions-of-grandshelt/releases/tag/v0.2.54)

## Beta testing

Track a side quest in **Quests**. In the field, use **Home/End** to find **Side Quests** and **Delete** to start the beacon. After battle, listen for the beacon and press **F8** for directions. The hidden replay verified the route and resumed pulses for **Dream of an Idealist** after escaping and winning. The victory replay used Casual difficulty in the copy.

Try moving quickly through **Equipment & Abilities** and selecting an empty ability slot. At a Sanctum of Light with a Crystal available, check **Objects**. The copied-game tests covered Cloud’s acquisition and the route to Onion Knight’s Crystal. Those replays used controller input and muted audio.

If you find an issue, include the menu or area, the quest or target if applicable, and the last announcement. Attach `ResonanceAccess.log` if available. The reader logs this beta as `0.2.82-dev`. [Report a bug](https://github.com/buu420/visions-of-grandshelt/issues)
