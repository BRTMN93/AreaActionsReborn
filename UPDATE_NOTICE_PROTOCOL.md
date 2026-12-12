# Update notice protocol

This file describes how the mods of this author share one notice about newer versions. Every mod of the list below follows it, so a
player who has several of them gets one window, not one per mod. Area Actions Reborn implements it in
`Source/AreaActionsReborn/Private/AreaActionsUpdateCheck.cpp`. This text is the protocol from Area Actions Reborn 2.1.0 on: the
code in this commit still follows the earlier text (no `[Off]` write at start or on change, no marker given back, a marker value
outside the list silences the mods, the earlier window text) and is brought to this text in 2.1.0.

## The mods

A fixed list, in this order, the same in every mod:

1. `AreaActionsReborn`
2. `RailDispatch`

A mod that joins the protocol is added at the end of the list in every mod's next version.

## When

Once after each load of a save, in the game a player sits at (a host or a client, never a dedicated server). Test runs of a mod do
not ask.

Each mod writes its own setting "Check for updates" (on by default) into the shared file, section `[Off]`: `<reference>=True`
when it is off, `False` when it is on. It writes it when the mod starts, each time the player changes the setting, and again at the
check, so another mod that checks first never reads an old value. A mod whose setting is off stops at the check: it takes no marker,
asks nothing and shows nothing.

## The marker

The first mod of the list that reaches the check in a game process owns it for that process:

- The marker is the environment variable `BRTMN93_MOD_UPDATE_NOTICE` of the game process.
- Empty, or holding a value that is not a reference of the list (one a parent process passed on, say): the mod sets it to its own
  mod reference (for example `AreaActionsReborn`) and goes on.
- Holding the mod's own reference: the mod goes on (a later load in the same process).
- Holding another reference of the list: the mod asks nothing and shows nothing; the owner does it for all.
- A mod whose setting is switched off (at its start or later in the process) and that owns the marker sets it back to empty, so another
  mod of the list can take it at its next check.
- A mod writes the marker's value to its log only when it is a reference of the list.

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
One game popup lists all of them. Its only button is OK. Each close of the window writes the listed versions to the shared file, so
the window comes back only when one of the mods gets a newer release, and then lists only that mod.

The title and the text are the same in every mod, character for character (`\n` is a line break). `<Name>` is the mod's friendly
name, `<newest>` its newest release, `<own>` its loaded version.

One mod listed: title `Mod update`, text

```
Good news, Pionier!
Your mod got a new update :D

<Name> <newest> (you have <own>)

You can find it in SMM right now!
```

Two or more mods listed: title `Mod updates`, one line per mod in the list's order, text

```
Good news, Pionier!
Your mods got new updates :D

<Name> <newest> (you have <own>)
<Name> <newest> (you have <own>)

You can find them in SMM right now!
```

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

Anyone can edit the file: a value that is not plain `x.y.z` counts as nothing remembered. A file that exists but cannot be read is
never written (the other mods' keys would be lost); the mod writes one line to its log instead. A mod that remembered its closed version
elsewhere before it joined the protocol moves that value here once, when the file has no key for that mod and the old value is plain
`x.y.z` (RailDispatch: its setting `UpdateDismissed` becomes `RailDispatch=<value>` under `[Dismissed]`).
