# Particle Pruner

Cleans up distracting muzzle effects on some weapons, so there is less visual noise when you fire.

Part of the **Helldivers Hotfixer Modpack**, a set of HellForge mods for Helldivers 2 ([github.com/Telair-JC/helldivers-hotfixer](https://github.com/Telair-JC/helldivers-hotfixer)). Optional, but recommended in both experiences. Included in: Complete Experience and Vanilla+ Experience.

**Version 0.9.8 (beta).** Patch notes: [Complete](https://telair-jc.github.io/helldivers-hotfixer/complete.html), [Vanilla+](https://telair-jc.github.io/helldivers-hotfixer/vanilla-plus.html). Per-mod changes: [CHANGELOG.md](CHANGELOG.md).

## What it does

- Removes/reduces some muzzle smoke effects that fully obscure the target while firing.
- Tones down muzzle flash on various weapons, especially energy weapons.
- Bugfix: re-centres the reticles of the 4X Combat scope (R-63 Diligence, Solo Silo) and the 10X Sniper scope (Diligence Counter Sniper, Anti-Material Rifle), which the game draws about 6 pixels too high.
- Reduces the flashing and strobing of Illuminate enemies: the lights of the Obtruder and the Watcher are dimmer, and you can set how bright they are.
- Colors laser weapons by armor penetration, so you can see what a beam or shot gets through.
- Gives every effect its own setting.
- Intended as a fairly low-impact effect reducer, only removing the most egregious offenders.
- Purely optional mod; if you have a preferred effect-reducing mod, use that instead!
- Conflicts with other particle/effect modifying mods are likely when they affect the same weapons.
- Conflicts with mods that add weapons, especially those based on existing weapons, are possible.

## Settings

In the game: Options, MODS, Particle Pruner (needs the Vanilla Plus Megapack). Without it, the same settings are in `mods\particle-pruner.ini`, which the mod writes the first time and reads when the game starts.

| Setting | Default | What it does |
|---|---|---|
| Laser beam glow reduction | Enabled | Thinner beams with less glow and a weaker firing flash: Laser Cannon, Scythe, Dagger |
| Sickle and Double-Edge puff removal | Enabled | The puff at the muzzle; the Talon shares the Sickle's effect |
| Talon glow removal | Enabled | The bloom when the LAS-58 Talon fires |
| Shear heat glow removal | Enabled | The bright glow of a hot LAS-22 Shear (needs a mod that adds it) |
| Scope reticle fix | Enabled | The 4X Combat and 10X Sniper reticles, centred |
| Penetration colors | Enabled | Laser beams, shots, charge-ups and impacts by armor penetration: 2 orange, 3 yellow, 4 yellow-white, 5 blue-white, 6 and up light blue |
| CE-96 effects | On with the Dune mod | 20% dimmer, and part of Penetration colors. Locked off without that mod |
| Nova effects | On with the Scope of Authority mod | Part of Penetration colors. Locked off without that mod |
| Obtruder light brightness | 50% | Its flickering light and the glow around it |
| Obtruder firing flash | 50% | The flashes as it charges and fires. In missions with Watchers or Obtruders the Arc Thrower's charge-up dims too, as do some flashes of the Crescent Overseer and the Harvester |
| Watcher light brightness | 50% | Its glow, alarm, alarm flare and the purple light it shines on you |
| Watcher search beam | 75% | The blue beam, also as it turns purple |
| Watcher chase beam | 25% | The purple beams once it has found you |

The brightnesses can be 100, 75, 50, 25 or 0%. A dimmer beam still detects you.

## The laser effects and scopes

Tuned in game one piece at a time, and one bugfix:

| Piece | What it does |
|---|---|
| Beam Glow M10 | Laser Cannon beam file (shared by the Scythe, Dagger and Laser Cannon): beam width cut to a third (Laser Cannon: to 66%), second glow at 66% / 50%, dynamic light at 5 / 0.9 (not the Laser Cannon's), lens flare muted, first barrel glow (the firing flash) at 10%. |
| Talon Glow T1 | the LAS-58 Talon's bloom effect emptied. |
| Shear Heat Glow Off | the LAS-22 Shear's bright glow while it is hot is muted, with the light that comes with it. Its sparks and heat haze stay. The two files are the Shear's alone, so they do nothing without a mod that adds it (the Helldrivers Warbond). |
| Sickle + DES Puff Off | muzzle puff muted in the Sickle and Double-Edge Sickle flash files. |
| Scope Reticle Fix (bugfix) | the game draws the 4X Combat and 10X Sniper scope reticles about 6 pixels too high. The 10X reticle moves down 6 pixels and its range readout becomes a small skull icon; the 4X reticle moves down 7 pixels and the scope gets a faint lens outline. |

Particle bundle 9ba626afa44a3aa3, files 1ebe3ca8, 698b1c70, dbaf8323, 66dca803, a15a658b, 5bbff828, 60c5c566, f4d03f31. Scope textures a77fe193c439c83f (10X) and 12ca15252610a40a (4X), also in that bundle.

## Needs

HELLDIVERS 2 installed in Steam and up to date. The CE-96 and Nova effects are rebuilt from it, whether or not you own those warbonds. No other mod is needed.

## Install

1. Put `particle-pruner-0.9.8.zip` in `<HellForge>\mods` (keep it as the zip).
2. Switch it on on the Mods page.
3. Play. Changes apply to the next session.

### Load order

The weapon effects no longer depend on it: a setting that is on shows this mod's version whatever other mods carry. The two scope reticles still do: the mod higher up the Mods page wins.

### Co-op

It only changes how effects look, but it is flagged as a shared gameplay mod, so every player in a lobby must run the same copy (MOD SYNC can offer a joiner the host's copy). The settings are each player's own.

## Game files

The release zip holds no copy of the game's own files. Arrowhead's bytes are taken out of the patch files and each player's HellForge rebuilds them from their own copies of the game before the mod loads.

## Log

`mod-local.particle-pruner.log`: every setting that changes, which effect shows this mod's version, and whether the Dune and Scope of Authority mods were found.

## Credits

- Written for the Helldivers Hotfixer Modpack by Telair, with HellForge's data-patch format for the game's particle files.
- Inspired by Muzzle Flash And Smoke Remover (Nexus Mods 15056), which showed which files hold these effects.
- Written for compatibility with Giblett's Laser Bushwhacker and Laser DMR.

## Repo layout

```
particle-pruner/ the mod folder: hellforge-mod.json, src/particle_pruner.c, README.txt. data/ (the particle and scope texture patches) holds game bytes and is not in the repo; it comes with the release zip.
CHANGELOG.md
LICENSE
```

License: MIT, see `LICENSE`. The game's own resources are Arrowhead's; see *Game files* above.

## Releasing (maintainers)

The patch files hold Arrowhead's own game bytes, so do not upload this folder or a plain zip of it. HellForge's asset kit takes those bytes out and ships your own work plus a recipe.

1. Put the unpacked `particle-pruner` folder (with its `data` folder) in `<HellForge>\mods` and leave it switched off. Remove any zip copy of the same mod: two copies of one id load neither.
2. Run `HellForge.Cli package-mod --mod mods\particle-pruner` from the HellForge folder, or use **Prepare for sharing** in the mod's ⋮ menu, or run `prepare-for-sharing.bat`. Run it from inside `mods`: from outside (with `--out`) the recipe names only Steam's build, while from inside it also names HellForge's pinned game copy, so players need no Steam download. `prepare-for-sharing.bat check` only reports which bytes are the game's.
3. Upload `<HellForge>\exports\particle-pruner-0.9.8.zip` to the Release.

Prepare for sharing refuses to write a zip if the recipe would not rebuild the files exactly.

Read its report before uploading. Its matching can miss the game's bytes in small effects that are changed in several places and list them as your own work. For 0.9.8 the recipe was completed by comparing every effect with the game's own, byte for byte.
