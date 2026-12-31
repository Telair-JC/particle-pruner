Particle Pruner 0.9.8 beta (HellForge shared gameplay mod)
Part of the Helldivers Hotfixer Modpack (https://github.com/Telair-JC/helldivers-hotfixer). Optional, but recommended in both experiences.
In: Complete Experience and Vanilla+ Experience.

WHAT IT DOES
  Cleans up distracting muzzle effects on some weapons, so there is less visual noise when you fire.
  - Removes/reduces some muzzle smoke effects that fully obscure the target while firing.
  - Tones down muzzle flash on various weapons, especially energy weapons.
  - Bugfix: re-centres the reticles of the 4X Combat scope (R-63 Diligence, Solo Silo) and the 10X Sniper scope (Diligence Counter
    Sniper, Anti-Material Rifle), which the game draws about 6 pixels too high.
  - Reduces the flashing and strobing of Illuminate enemies: the lights of the Obtruder and the Watcher are dimmer, and you can
    set how bright they are.
  - Intended as a fairly low-impact effect reducer, only removing the most egregious offenders.
  - Purely optional mod; if you have a preferred effect-reducing mod, use that instead!
  - Conflicts with other particle/effect modifying mods are likely when they affect the same weapons.
  - Conflicts with mods that add weapons, especially those based on existing weapons, are possible.

SWITCHES
  In the game: Options, MODS, Particle Pruner (needs the Vanilla Plus Megapack). Without it, the same switches are in
  mods\particle-pruner.ini, which the mod writes the first time; it is read when the game starts.
  - Laser beam glow reduction (Enabled): Laser Cannon, Scythe and Dagger. The Laser Cannon's beam is about a
    third thinner; the Shear with the Rapid Heat Sink and the Laser Sentry show the same beam.
  - Sickle and Double-Edge puff removal (Enabled): the Talon shares the Sickle's flash file, so it changes too.
  - Talon glow removal (Enabled): LAS-58 Talon.
  - Shear heat glow removal (Enabled): LAS-22 Shear.
  - Scope reticle fix (Enabled): 4X Combat and 10X Sniper scopes. A change shows once the weapon is loaded again.
  - Penetration colors (Enabled): laser weapons take a color by their armor penetration: 2 orange, 3 yellow, 4 yellow-white,
    5 blue-white, 6 and up light blue. It reads each weapon's penetration while you play, so a balance mod's values count.
    Beams and shots: Dagger, Trident, Scythe, Shear, Rover, Laser Cannon, Laser Sentry, Orbital Laser, Sickle, Double-Edge Sickle,
    Talon, Sai, Hot-shot, Quasar, the Nova (Scope of Authority) and the CE-96 (Dune warbond). The Quasar's and Nova's charge-ups too;
    the Nova's red overcharge warning is light blue instead. The Quasar's fully-charged light and its blast's sparks are blue-white.
    Muzzle flashes of these weapons turn yellow-white; those of the Sickle, Double-Edge Sickle (at each heat level), Talon and Sai
    take the color of the shot. The Laser Cannon shares its flash with an enemy tripod.
    Impacts: a bolt's break-up takes the color of its own weapon; its sparks on a surface are the ones bullets use, so they stay.
    Where a beam hits, the game has one effect for each size of beam: small (Dagger, Trident), medium (Scythe, Shear, Rover), large
    (Laser Cannon, Laser Sentry), huge (Orbital Laser).
    Laser guns other mods add take part when their beam is one of the game's, such as the Laser Bushwhacker (each fire mode by
    its own penetration) and the Laser DMR. Each size of beam impact takes the color of the last gun you held that uses it.
    Weapons that share an effect: the Quasar's and Shear's blast takes the color of the one you hold, or held last. With a Dagger or
    Talon about, the Trident uses the medium impact in its own color, unless a Scythe, Shear or Rover is loaded too; then the small
    one follows the gun you hold. The Rover's impacts are orange unless a Scythe or Shear is loaded. The Sickle and Talon each have a
    flash of their own; a gun keeps the flash it was handed out with, so a change to the switches shows with the next one.
  - CE-96 effects (Dune mod) and Nova effects (Scope of Authority mod): on by default when that mod is found.
    Without it the setting reads "Mod not found" and stays off.
    On, the CE-96 is 20% dimmer with Laser beam glow reduction, and both guns take part in Penetration colors.
    Off leaves the gun as its mod makes it. An effect is only replaced while the mod's own one and everything the new one draws
    with are loaded. If a new version of either mod lacks something, that effect keeps its own look and the rest of this mod
    works as before; the log says which one.
  - Obtruder light brightness (50%): 100, 75, 50, 25 or 0%, for its flickering light and the glow around it.
  - Obtruder firing flash (50%): the same for the flashes as it charges and fires. Side effect: in
    missions with Watchers or Obtruders, the Arc Thrower's charge-up dims too, as do some flashes of the Crescent Overseer and
    the Harvester.
  - Watcher light brightness (50%): the same for all its lights: its glow while it searches and chases, its alarm and alarm flare,
    and the purple light it shines on you. The visible beams have their own settings.
  - Watcher search beam (75%): the blue beam while it searches and as it turns purple, with the light it casts.
  - Watcher chase beam (25%): the wide and the narrow purple beam once it has found you, with the light they cast. That light takes
    the lower of this and Watcher light brightness.
    A dimmer beam still detects you, and a beam already shining changes when the Watcher starts the next one.
    In the ini file these are a number: 100, 75, 50, 25 or 0.
  An effect whose switch is Disabled is left alone, so another mod's version of it shows.

WHAT THE LASER EFFECTS AND SCOPES CHANGE
  Laser weapon effects, tuned in game one piece at a time:
  Beam Glow M10: Laser Cannon beam file (shared by the Scythe, Dagger and Laser Cannon): beam width cut to a third (Laser Cannon: to
  66%), second glow at 66% / 50%, dynamic light at 5 / 0.9 (not the Laser Cannon's), lens flare muted, first barrel glow (the firing flash) at 10%.
  Talon Glow T1: the LAS-58 Talon's bloom effect emptied.
  Shear Heat Glow Off: the LAS-22 Shear's bright glow while it is hot is muted, with the light that comes with it. Its sparks and heat
  haze stay. The two files are the Shear's alone, so they do nothing without a mod that adds it (the Helldrivers Warbond).
  Sickle + DES Puff Off: muzzle puff muted in the Sickle and Double-Edge Sickle flash files.
  Particle bundle 9ba626afa44a3aa3, files 1ebe3ca8, 698b1c70, dbaf8323, 66dca803, a15a658b, 5bbff828,
  60c5c566, f4d03f31.

  Bugfix:
  Scope Reticle Fix: the game draws the 4X Combat and 10X Sniper scope reticles about 6 pixels too high. The 10X Sniper reticle moves
  down 6 pixels, and its range readout becomes a small skull icon. The 4X Combat reticle moves down 7 pixels, and the scope gets a
  faint lens outline. Texture files a77fe193c439c83f (10X) and 12ca15252610a40a (4X), also in bundle 9ba626afa44a3aa3.

NEEDS
  HELLDIVERS 2 installed in Steam and up to date: the CE-96 and Nova effects are rebuilt from it, whether or not you own those
  warbonds. The Dune and Scope of Authority mods are not needed.

INSTALL
  1. Put particle-pruner-0.9.8.zip in <HellForge>\mods (keep it as the zip).
  2. Switch it on on the Mods page.
  3. Play. Changes apply to the next session.

LOAD ORDER
  The weapon effects no longer depend on it: an Enabled effect shows this mod's version whatever other mods carry. The two scope
  reticles still do: the mod higher up the Mods page wins.

CO-OP
  Every player in a lobby needs the same copy of the mod (MOD SYNC can offer a joiner the host's). The switches are each player's own.

GAME FILES
  The release zip holds no copy of the game's own files. HellForge's asset kit takes Arrowhead's bytes out of the patch files, and
  each player's HellForge rebuilds them from their own copies of the game before the mod loads.

LOG
  mod-local.particle-pruner.log: every switch that changes, and which effect shows this mod's version.

CREDITS
  Written for the Helldivers Hotfixer Modpack by Telair, with HellForge's data-patch format for the game's particle files.
  Inspired by Muzzle Flash And Smoke Remover (Nexus Mods 15056), which showed which files hold these effects.
  Written for compatibility with Giblett's Laser Bushwhacker and Laser DMR.
