# Particle Pruner

Cleans up distracting muzzle effects on some weapons, so there is less visual noise when you fire.

Part of the **Helldivers Hotfixer Modpack**, a set of HellForge mods for Helldivers 2 ([github.com/Telair-JC/helldivers-hotfixer](https://github.com/Telair-JC/helldivers-hotfixer)). Optional, but recommended in both experiences. Included in: Complete Experience and Vanilla+ Experience.

**Version 0.9.5 (beta).** Patch notes: [Complete](https://telair-jc.github.io/helldivers-hotfixer/complete.html), [Vanilla+](https://telair-jc.github.io/helldivers-hotfixer/vanilla-plus.html). Per-mod changes: [CHANGELOG.md](CHANGELOG.md).

## What it does

- Removes/reduces some muzzle smoke effects that fully obscure the target while firing.
- Tones down muzzle flash on various weapons, especially energy weapons.
- Bugfix: re-centres the reticles of the 4X Combat scope (R-63 Diligence, Solo Silo) and the 10X Sniper scope (Diligence Counter Sniper, Anti-Material Rifle), which the game draws about 6 pixels too high.
- Future plans to reduce brightness and severity of strobing/flashing lights on enemies.
- Intended as a fairly low-impact effect reducer, only removing the most egregious offenders.
- Purely optional mod; if you have a preferred effect-reducing mod, use that instead!
- Conflicts with other particle/effect modifying mods are likely when they affect the same weapons.
- Conflicts with mods that add weapons, especially those based on existing weapons, are possible.

## What's in 0.9.5

Laser weapon effects, tuned in game one piece at a time, and one bugfix:

| Piece | What it does |
|---|---|
| Beam Glow M10 | Laser Cannon beam file (shared by the Scythe, Dagger and Laser Cannon): beam width cut to a third, second glow at 66% / 50%, dynamic light at 5 / 0.9, lens flare muted, first barrel glow (the firing flash) at 10%. |
| Talon Glow T1 | the LAS-58 Talon's bloom effect emptied. |
| Shear Heat Glow Off | the LAS-22 Shear's bright glow while it is hot is muted, with the light that comes with it. Its sparks and heat haze stay. The two files are the Shear's alone, so they do nothing without a mod that adds it (the Helldrivers Warbond). |
| Sickle + DES Puff Off | muzzle puff muted in the Sickle and Double-Edge Sickle flash files. |
| Scope Reticle Fix (bugfix) | the game draws the 4X Combat and 10X Sniper scope reticles about 6 pixels too high. The 10X reticle moves down 6 pixels and its range readout becomes a small skull icon; the 4X reticle moves down 7 pixels and the scope gets a faint lens outline. |

Particle bundle 9ba626afa44a3aa3, files 1ebe3ca8, 698b1c70, dbaf8323, 66dca803, a15a658b, 5bbff828, 60c5c566, f4d03f31. Scope textures a77fe193c439c83f (10X) and 12ca15252610a40a (4X), also in that bundle.

## Install

1. Put `particle-pruner-0.9.5.zip` in `<HellForge>\mods` (keep it as the zip).
2. Switch it on on the Mods page.
3. Play. Changes apply to the next session.

### Load order

The mod higher up the Mods page wins a shared file. Keep Particle Pruner above the Laser Bushwhacker: the Bushwhacker's patch carries vanilla copies of the Dagger and Cannon beam files, which would otherwise override these changes. As a gameplay mod it sits in the GAMEPLAY group with the Bushwhacker.

### Co-op

It only changes how effects look, but it is flagged as a shared gameplay mod, so every player in a lobby must run the same copy (MOD SYNC can offer a joiner the host's copy).

## Game files

The release zip holds no copy of the game's own files. It is prepared with HellForge's Prepare for sharing: Arrowhead's bytes are taken out of the patch files and each player's HellForge rebuilds them from their own copy of the game before the mod loads.

## Log

`mod-local.particle-pruner.log`: written from a tiny source file (src/particle_pruner.c) that HellForge builds when a session starts. It says the mod loaded and which particle files and scope textures its patch carries.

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
3. Upload `<HellForge>\exports\particle-pruner-0.9.5.zip` to the Release.

Prepare for sharing refuses to write a zip if the recipe would not rebuild the files exactly.
