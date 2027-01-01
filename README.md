# Area Actions Reborn

![Area Actions Reborn: a marked area with factories and a dashed copy next to it](Images/banner.png)

A mod for Satisfactory 1.x. Mark an area with the Area Actions tool and run one action on everything in it:

- **Set Recipe**: one recipe for every machine in the area that accepts it.
- **Set Clock Speed**: one clock speed, 1 to 250%, for every machine, extractor and generator in the area. Power Shards come from your inventory and go back there.
- **Clear Inventories**: empty every building, into crates or for good.
- **Set Station Load/Unload**: switch every freight platform in the area.
- **Copy**: build a copy of the area's buildings somewhere else, with a preview.
- **Fill**: repeat the area's buildings in a grid, with a preview.
- **Mass Dismantle**: take down everything in the area, with the refund in crates. The menu can undo the last one.
- **Select for Dismantle**: mark the area's buildings in the Build Gun's own dismantle mode; you take them down with the game's own refund.
  There is no limit in single player and for a host; a player who joined a game marks at most 10,000 at once.

Foundations, walls and the other lightweight buildings count like every other building. The mod works in single player, on a host with
clients and on a dedicated server; every player and the server need the same version.

This is a port of [Area Actions](https://github.com/mircearoata/SatisfactoryAreaActions) by Mircea Roata, which stopped working with
Update 8. The logic moved from Blueprints into a C++ module that runs every action on the server, in slices, so that large areas do not
freeze the game.

## Questions, bugs, ideas

The tool's menu has two links in its bottom right corner, both open in your browser:

- **Discord**: the author's [profile](https://discord.com/users/156876867691872256), for bug reports and ideas.
- **Trello**: the mod's public [board](https://trello.com/b/ZQ3dgqzF/area-actions-reborn), with what is planned, in progress and done.

## Requirements

- Satisfactory 1.x, changelist 520140 or newer
- Satisfactory Mod Loader (SML) 3.12.1 or newer

## Limits

The mod's page in the game's mod settings has a section "Limits". In multiplayer the values of the host or of the dedicated server count,
not those of the players who join; only the last one belongs to each player's own game.

| Setting | In the file | Default | Meaning |
|---|---|---|---|
| Time per frame (ms) | `ServerBudgetMs` | 2.0 | Time per frame for area actions, for all players together; 0 = one building per frame |
| Most buildings of one Copy or Fill | `MaxSpawnPerRequest` | 10000 | A larger request is refused before anything changes |
| Machines dismantled per frame | `DismantleActorsPerFrame` | 25 | Most buildings other than foundations, walls and the like one Mass Dismantle takes down in a frame; 0 = only the time per frame counts |
| Most corners of an area | `MaxCorners` | 256 | An action on an area with more corners is refused |
| Farthest area (m) | `MaxDistance` | 0 | Farthest an area may be from the player; 0 = no limit |
| Farthest container (m) | `MaxContainerDistance` | 10000 | Farthest a container may be from the player to pay a Copy or Fill |
| Holograms in a preview | `PreviewHolograms` | 300 | Most copies a preview shows as the game's own holograms |

A dedicated server has no such page: stop it, edit the section `Limits` of `FactoryGame/Configs/AreaActionsReborn.cfg` in the server's
folder and start it again. The server writes the values it uses to its log at each load (`Server subsystem Init, limits: ...`).

Each limit is also a console variable, `AreaActions.` and the name in the file, with the two distances in centimetres. A value set in the
console or in `Engine.ini` goes before the one in the settings.

## Update notice

After you load a save, the mod asks ficsit.app whether a newer version is out and tells you once. The question holds only the names of this
author's mods you have installed, nothing about you, your save or your computer. Turn it off in the mod's settings, "Check for updates". A
dedicated server never asks.

## Building from source

Set up the modding environment as the [modding documentation](https://docs.ficsit.app/) describes, put this repository into the
`Mods/AreaActionsReborn` folder of the starter project and package it with Alpakit.

The module has a test mode for development: the game started with `-AATest=<Scenario>` runs one scripted scenario and writes
`AATEST RESULT <Scenario> PASS` or `FAIL` to its log. Without that argument the test mode does nothing. The scenarios are in
`Source/AreaActionsReborn/Private/AreaActionsTests.cpp`.

## Credits and licence

Original mod: Mircea Roata. Port to Satisfactory 1.x: BRTMN. The icon is based on the icon of the original Area Actions. Credit for the original icon, which is not covered by the GPL-3.0 licence of this mod: Icon by Deantendo based on icon made by [Freepik](https://www.flaticon.com/authors/freepik) from [www.flaticon.com](http://www.flaticon.com/)

GPL-3.0, see [LICENSE](LICENSE).
