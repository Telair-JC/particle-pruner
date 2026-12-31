# Changelog

## 0.9.8 (beta)

**Settings**
- Every effect has its own setting in the game's options under MODS (needs the Vanilla Plus Megapack). Without it, the same settings are in `mods\particle-pruner.ini`
- The settings are each player's own; only the mod itself has to match in co-op

**Illuminate enemies**
- Obtruder: its flickering light and its firing flash are dimmer (both 50%)
- Watcher: its glow, alarm, alarm flare and the purple light it shines on you are dimmer (50%), and so are its search beam (75%) and chase beam (25%). A dimmer beam still detects you
- Each of these can be set to 100%, 75%, 50%, 25% or 0%
- Side effect of the Obtruder's firing flash: in missions with Watchers or Obtruders, the Arc Thrower's charge-up dims too, as do some flashes of the Crescent Overseer and the Harvester

**Laser weapons**
- Penetration colors (on by default): laser beams, shots, charge-ups and impacts take a color by their armor penetration: 2 orange, 3 yellow, 4 yellow-white, 5 blue-white, 6 and up light blue. Laser muzzle flashes turn yellow-white; those of the Sickles, Talon and Sai match the shot
- Laser Cannon: its beam is now 66% of the game's width instead of a third, also on the Shear with the Rapid Heat Sink and the Laser Sentry
- Works with the CE-96 (Dune warbond mod), the LAS-44 Nova (Scope of Authority mod), the Laser Bushwhacker and the Laser DMR. None of these mods is needed
- The CE-96 and Nova each have a setting. It is on when their mod is found and locked off when it is not. If a version of either mod lacks something, only that effect is left as it is
- The Dagger's and Trident's beams bring all the materials they draw with, instead of counting on another laser weapon being loaded

**Other**
- The weapon effects no longer depend on the load order; the two scope reticles still do
- Needs HELLDIVERS 2 installed in Steam and up to date: the CE-96 and Nova effects are rebuilt from it, whether or not you own those warbonds

## 0.9.7 (beta)

- No changes, revision changed to keep parity with modpack

## 0.9.6 (beta)

- No changes to any effect
- Newer HellForge versions now warn on the Mods page when Particle Pruner sits below the Laser Bushwhacker, and offer to move it

## 0.9.5 (beta)

- Shear Heat Glow Off: the bright glow of the LAS-22 Shear (Helldrivers Warbond mod) while it is hot is muted, with the light that comes with it. Its sparks and heat haze stay.
- The mod now rebuilds entirely from HellForge's own copy of the game; the scope reticle fix no longer needs a piece of an older Steam build

## 0.9.1 (beta)

- No changes, revision changed to keep parity with modpack

## 0.9.0 (beta)

Initial release. Particle Pruner is the effect-reducing mod of the Helldivers Hotfixer Modpack.

- Beam Glow M10: Laser Cannon beam file (shared by the Scythe, Dagger and Laser Cannon): beam width cut to a third, second glow at 66% / 50%, dynamic light at 5 / 0.9, lens flare muted, first barrel glow at 10%
- Talon Glow T1: the LAS-58 Talon's bloom effect emptied
- Sickle + DES Puff Off: muzzle puff muted in the Sickle and Double-Edge Sickle flash files
- Scope Reticle Fix (bugfix): the game draws the 4X Combat and 10X Sniper scope reticles about 6 pixels too high; the 10X reticle moves down 6 pixels (its range readout becomes a small skull icon) and the 4X reticle moves down 7 pixels (the scope gets a faint lens outline)
- Flagged as a shared gameplay mod so it can be ordered above the Laser Bushwhacker
