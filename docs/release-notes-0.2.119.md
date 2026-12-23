# Visions of Grandshelt 0.2.119 Beta

The two faster rounds of Mog Tag now have guidance in Mysidia. In Duggle, you can find both treasure chests and the Tablet Shard from the town entrance.

## Catch the faster moogles

Once the moogles scatter, open **People** or track the quest in the Journal and open **Side Quests**. Choose a numbered moogle. The beacon and auto-walk guide you to a **Tagging spot** where it passes. If you hear **Portal to upper Mysidia** or **Portal to lower Mysidia**, use the portal yourself, select the same moogle again and restart guidance.

To use the portal just once, try these orders.

- **More Mog Tag** — Catch Moogle 1 downstairs, then go upstairs for 2 and 3.
- **Even More Mog Tag** — Catch Moogle 3 downstairs, then go upstairs for 1 and 2.

When you hear **Wait here for the tag prompt**, stay there. Press the game’s interaction button when you hear **Tag now**. If you miss, the beacon keeps the same moogle selected and announces its next pass. After each catch, select the next moogle. The timer and the moogles’ speed are unchanged.

## Find both chests in Duggle

Open **Objects** and look for **Behind the rock** and **By the shops**. The reader tells you whether each chest is open or closed. The chest behind the rock is close to the entrance in a straight line. Follow the walking route across the bridge and around the rock. You can also find the uncollected shard in **Objects** or **Tablet Shards**.

## Controls

- **Keyboard** — Home or End changes categories. Page Up or Page Down selects a target. F8 reads directions. Delete toggles the beacon and Right Shift + Delete toggles auto-walk.
- **Controller** — Hold RB or R1. Use D-pad left or right for categories and up or down for targets. Click the left stick for the beacon or the right stick for auto-walk. Release both controls to start walking.

## Install or update

Close the game first. In [Accessibility Mod Manager](https://github.com/RealAmethyst/AccessibilityModManager), refresh [Buu’s Mods](https://github.com/buu420/buu-s-mods) and select **Visions of Grandshelt 0.2.119 Beta**. The Linux manager prepares the same package for Proton and sets the launch option.

For a manual install on either system, extract **Visions-of-Grandshelt-0.2.119-Windows.zip** beside `FFRS.exe`. Back up any other loader at `FFRS/Binaries/Win64/dwmapi.dll` first. You need the [Windows x64 .NET 9 Desktop Runtime](https://dotnet.microsoft.com/en-us/download/dotnet/9.0). On Linux, install it inside the game's Proton prefix.

For **manual Linux installs**, use this Steam launch option. Replace the path with your game folder. Keep the quotes and `%command%`.

```sh
sh "/path/to/FINAL FANTASY RESONANCE/ResonanceAccess/linux/resonance-access-proton.sh" %command%
```

Use **Proton 11** and start Orca before launching. A tester reported crashes with an earlier build on Proton Experimental. See the [Linux guide](https://github.com/buu420/visions-of-grandshelt/blob/v0.2.119/docs/linux.md) for troubleshooting.

Supported Steam builds are **27109489** (1.0.2.0) and **24250053** (1.0.1.0).

## What to test

Please let me know whether you have enough time to react to “Tag now” with your screen reader, especially in the last round. I’d also appreciate feedback on vibration and speech under Proton.

If a route fails, please include the quest and moogle number or the Duggle landmark, where you started, whether you used the beacon or auto-walk, and what the reader said.

The session log is `ResonanceAccess.log` in `ResonanceAccess/Reloaded-II/Mods/Resonance.Access`. The startup line for this beta says `0.2.119-dev`.
