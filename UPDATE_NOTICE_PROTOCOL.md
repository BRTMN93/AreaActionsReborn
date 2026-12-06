# Update notice protocol

This file describes how the mods of this author share one notice about newer versions. Every mod of the list below follows it, so a
player who has several of them gets one window, not one per mod. Area Actions Reborn implements it in
`Source/AreaActionsReborn/Private/AreaActionsUpdateCheck.cpp`.

## The mods

A fixed list, in this order, the same in every mod:

1. `AreaActionsReborn`
2. `RailDispatch`

A mod that joins the protocol is added at the end of the list in every mod's next version.

## When

Once after each load of a save, in the game a player sits at (a host or a client, never a dedicated server). Test runs of a mod do
not ask.

Each mod first writes its own setting "Check for updates" (on by default) into the shared file, section `[Off]`: `<reference>=True`
when it is off, `False` when it is on. A mod whose setting is off stops there: it takes no marker, asks nothing and shows nothing.

## The marker

The first mod of the list that reaches the check in a game process owns it for that process:

- The marker is the environment variable `BRTMN93_MOD_UPDATE_NOTICE` of the game process.
- Empty: the mod sets it to its own mod reference (for example `AreaActionsReborn`) and goes on.
- Holding the mod's own reference: the mod goes on (a later load in the same process).
- Holding another reference: the mod asks nothing and shows nothing; the owner does it for all.

The check runs on the game thread, so the read and the write of the marker cannot interleave.

## The question

One POST to `https://api.ficsit.app/v2/query` per game process, with `Content-Type: application/json` and a `User-Agent` of
`<own reference>/<own version>` in place of the engine's default. It asks only about the mods of the list that are loaded in this
game, one alias each, `m0`, `m1`, ... in the list's order of the loaded ones:

```
{"query":"{m0:getModByReference(modReference:\"AreaActionsReborn\"){latestVersions{release{version}}} m1:getModByReference(modReference:\"RailDispatch\"){latestVersions{release{version}}}}"}
```

The mods whose `[Off]` value in the shared file is `True` are left out of the question and of the window. The question holds only
the mods' references: nothing about the player, the save or the computer. A later load in the same process uses the answer the
process already has; a question that failed is not sent again in that process.

## The answer

- Read only when the HTTP code is 200 and the body is 1 to 4096 bytes; the transfer stops past 4096 bytes.
- `data.m<i>.latestVersions.release.version` for each alias. A version that is not plain `x.y.z` (ASCII digits, no leading zeros,
  at most 9 digits each) is left out, and so is a mod with no such field.
- No network, a bad answer or a too big one: no window, one line in the log, no `Error`.

## The window

A mod is listed when its newest release is newer than its loaded version and newer than its version remembered in the shared file.
One game popup lists all of them (name, newest version, the version the player has). Its OK writes the listed versions to the shared
file, so the window comes back only when one of the mods gets a newer release, and then lists only that mod.

## The shared file

`<FactoryGame Saved folder>/BRTMN93ModUpdates.ini` (on Windows `%LOCALAPPDATA%\FactoryGame\Saved\BRTMN93ModUpdates.ini`):

```
[Dismissed]
AreaActionsReborn=2.0.3
RailDispatch=1.8.0

[Off]
AreaActionsReborn=False
RailDispatch=False
```

Anyone can edit the file: a value that is not plain `x.y.z` counts as nothing remembered. A mod that remembered its closed version
elsewhere before it joined the protocol moves that value here once, when the file has no key for that mod and the old value is plain
`x.y.z` (RailDispatch: its setting `UpdateDismissed` becomes `RailDispatch=<value>` under `[Dismissed]`).
