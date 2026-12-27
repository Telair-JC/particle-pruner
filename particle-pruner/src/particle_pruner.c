/* Particle Pruner: the effects are changed by the particle patch in data/, and the two scope reticles by the texture patches there.
 * This file only gives the mod a log (mod-local.particle-pruner.log) that says it loaded and which files its patches carry. */
#include <stdio.h>
#include <stddef.h>
#include "hellforge_mod.h"

HF_MOD_EXPORT int hellforge_mod_init(const HfApi* hf, HfMod* mod)
{
    hf->log(mod, "Particle Pruner 0.9.5 loaded. Its data patch carries particle files 1ebe3ca8 (Laser Cannon beam), 698b1c70 (Scythe beam), dbaf8323 (Dagger beam), 66dca803 (Sickle and Talon flash), a15a658b (Double-Edge flash), 5bbff828 (Talon glow), and 60c5c566 and f4d03f31 (Shear heat glow).");
    hf->log(mod, "Its data patches also carry the scope reticle textures a77fe193 (10X Sniper, moved down 6 pixels) and 12ca1525 (4X Combat, moved down 7 pixels).");
    hf->log(mod, "The mod higher up the Mods page wins a shared file: keep this mod above the Laser Bushwhacker, whose patch carries vanilla copies of the Dagger and Cannon beams.");
    return 0;
}
