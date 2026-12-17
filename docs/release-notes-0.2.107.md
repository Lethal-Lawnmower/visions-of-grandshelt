# Visions of Grandshelt 0.2.107 Beta

## Tracked side quests

You can keep the minimap hidden. When your tracked Journal step identifies a specific person or object and the game marks it as active, **Side Quests** can still guide you there.

Mark the quest as **Tracked** in the Journal. In the field, use **Home** or **End** to find **Side Quests**. Press **F8** for directions, **Delete** for the beacon or **Right Shift+Delete** for auto-walk. Use the game’s interaction button when you arrive.

- **Nichol’s Duty** now guides you to the fishermen in Olderion, both visits to Lake Dorr, the merchant and sahagin in southeast Olderion, and the merchant in the Cave of Waters. Look for **Fishermen** under **People** in Olderion.
- **Beyond the Blue** guides you through Mobliz Shipyard to the west elevator and the blueprints. After riding the elevator, select **Side Quests** again for the upstairs route.
- **Mechabo Evolved** guides you back to **Verun** at the Dwarven Forge when the upgrade parts are ready to deliver.
- **Iron Splitter** follows the lower path around the cliff to the broken sword in Gronoa. From the airship, use **F8** for a heading or **Delete** for the beacon. Steer and land using the game’s controls, then start walking guidance.

## Sian and Mobliz Shipyard

In Chapter 7, select **Story** to reach **Ayaka** in Sian. Guidance now follows the streets and changes in elevation. More reachable NPCs stay in **People** as you cross town. Where the game identifies a character, the reader uses their name or role.

In Mobliz Shipyard, the mod spreads route checks across frames to reduce pauses while you move. More entries can appear as the list finishes loading.

## Update

Close the game. In [Amethyst Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager), refresh [Buu’s Mods](https://github.com/buu420/buu-s-mods) and choose **Visions of Grandshelt 0.2.107 Beta**.

For a manual install, extract the **Windows ZIP** into the Steam game folder beside `FFRS.exe`. Back up any separate loader at `FFRS/Binaries/Win64/dwmapi.dll` before extracting. If you are updating manually from 0.2.52, follow the [0.2.54 recording cleanup instructions](https://github.com/buu420/visions-of-grandshelt/releases/tag/v0.2.54).

Supported Windows x64 Steam builds are **27109489** (1.0.2.0) and **24250053** (1.0.1.0). Install the [Microsoft .NET 9 Desktop Runtime for Windows x64](https://dotnet.microsoft.com/en-us/download/dotnet/9.0), start your screen reader and launch the game from Steam.

## Feedback

The route checks used copied saves on Steam build 27109489. The shipyard elevator was in a different position in the test save. Please let me know if movement still pauses, especially just after riding an elevator, or if an NPC disappears from **People**.

[Report a problem](https://github.com/buu420/visions-of-grandshelt/issues) with the location, objective, navigation category and whether your minimap was visible. Please attach that session’s `ResonanceAccess.log` from `ResonanceAccess/Reloaded-II/Mods/Resonance.Access`. The startup line identifies this build as `0.2.107-dev`.
