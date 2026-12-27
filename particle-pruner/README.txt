Particle Pruner 0.9.5 beta (HellForge shared gameplay mod)
Part of the Helldivers Hotfixer Modpack (https://github.com/Telair-JC/helldivers-hotfixer). Optional, but recommended in both experiences.
In: Complete Experience and Vanilla+ Experience.

WHAT IT DOES
  Cleans up distracting muzzle effects on some weapons, so there is less visual noise when you fire.
  - Removes/reduces some muzzle smoke effects that fully obscure the target while firing.
  - Tones down muzzle flash on various weapons, especially energy weapons.
  - Bugfix: re-centres the reticles of the 4X Combat scope (R-63 Diligence, Solo Silo) and the 10X Sniper scope (Diligence Counter
    Sniper, Anti-Material Rifle), which the game draws about 6 pixels too high.
  - Future plans to reduce brightness and severity of strobing/flashing lights on enemies.
  - Intended as a fairly low-impact effect reducer, only removing the most egregious offenders.
  - Purely optional mod; if you have a preferred effect-reducing mod, use that instead!
  - Conflicts with other particle/effect modifying mods are likely when they affect the same weapons.
  - Conflicts with mods that add weapons, especially those based on existing weapons, are possible.

WHAT'S IN 0.9.5
  Laser weapon effects, tuned in game one piece at a time:
  Beam Glow M10: Laser Cannon beam file (shared by the Scythe, Dagger and Laser Cannon): beam width cut to a third, second glow at
  66% / 50%, dynamic light at 5 / 0.9, lens flare muted, first barrel glow (the firing flash) at 10%.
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

INSTALL
  1. Put particle-pruner-0.9.5.zip in <HellForge>\mods (keep it as the zip).
  2. Switch it on on the Mods page.
  3. Play. Changes apply to the next session.

LOAD ORDER
  The mod higher up the Mods page wins a shared file. Keep Particle Pruner above the Laser Bushwhacker: the Bushwhacker's patch
  carries vanilla copies of the Dagger and Cannon beam files, which would otherwise override these changes. As a gameplay mod it
  sits in the GAMEPLAY group with the Bushwhacker.

CO-OP
  It only changes how effects look, but it is flagged as a shared gameplay mod, so every player in a lobby must run the same copy
  (MOD SYNC can offer a joiner the host's copy).

GAME FILES
  The release zip holds no copy of the game's own files. It is prepared with HellForge's Prepare for sharing: Arrowhead's bytes are
  taken out of the patch files and each player's HellForge rebuilds them from their own copy of the game before the mod loads.

LOG
  mod-local.particle-pruner.log: written from a tiny source file (src/particle_pruner.c) that HellForge builds when a session
  starts. It says the mod loaded and which particle files and scope textures its patch carries.

CREDITS
  Written for the Helldivers Hotfixer Modpack by Telair, with HellForge's data-patch format for the game's particle files.
  Inspired by Muzzle Flash And Smoke Remover (Nexus Mods 15056), which showed which files hold these effects.
  Written for compatibility with Giblett's Laser Bushwhacker and Laser DMR.
