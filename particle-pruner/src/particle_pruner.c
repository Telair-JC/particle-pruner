/* Particle Pruner: quieter weapon effects, each with a switch in the game's MODS options (Vanilla Plus Megapack).
 *
 * data/ holds the changed effects under names of the mod's own. A switch that is on points the game's name at the mod's
 * copy (SetResourceOverride); one that is off leaves the name alone, so another mod's version of that effect shows.
 * The scope reticles are the other way round: a scope keeps the picture it loaded with, so the fixed ones replace the
 * game's in place, and switching them off points their names at copies of the game's own.
 *
 * Penetration colors work per weapon, since weapons share effects: a beam or projectile type's own row names the effect it
 * shows, so the row is pointed at a coloured copy for the armor penetration its damage has now. Muzzle flashes and beam
 * impacts are not in those rows, so there the game's name is overridden: one color for every weapon that shares it. */
#ifndef PP_TEST
#include <windows.h>
#endif
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "hellforge_mod.h"
#include "hellforge_functions.h"

#define VERSION "0.9.8"
#define PARTICLES 0xA8193123526FAD64ull
#define TEXTURE   0xCD4238C6A0C69E32ull
#define MATERIAL  0xEAC0B497876ADEDFull
#define CHECK_EVERY 0.25f /* seconds between looks at the switches and at what the game has loaded */
#define INI_AFTER   30.0f /* seconds without the menu before the settings file is written */

enum { BEAMS, PUFF, TALON, SHEAR, SCOPES, COLORS, CE96, NOVA, OBTRUDER, OBTRUDER_SHOT, WATCHER, SEARCH_BEAM, CHASE_BEAM, SWITCHES };

typedef struct Switch
{
    const char *key, *label, *about;
    const char* const* choices; /* the second one is "on"; of the brightnesses, the one in use */
    int on;                     /* the default; the CE-96's and the Nova's is whether their mod is found */
} Switch;
static const char* const kEnabled[] = {"Disabled", "Enabled"};
#define LEVELS 5
static const char* const kLevels[LEVELS] = {"100%", "75%", "50%", "25%", "0%"};
static const Switch kSwitches[SWITCHES] = {
    {"laser_beam_glow", "Laser beam glow reduction", "Thinner beams with less glow and a much weaker firing flash: Laser Cannon, Scythe and Dagger. The Laser Cannon's beam is a third thinner, also on the Shear with the Rapid Heat Sink.", kEnabled, 1},
    {"laser_muzzle_puff", "Sickle and Double-Edge puff removal", "Removes the puff at the muzzle of the Sickle and the Double-Edge Sickle. The Talon shares the Sickle's effect.", kEnabled, 1},
    {"talon_glow", "Talon glow removal", "Removes the bloom around the LAS-58 Talon when it fires.", kEnabled, 1},
    {"shear_heat_glow", "Shear heat glow removal", "Removes the bright glow of a hot LAS-22 Shear. Its sparks and heat haze stay. Needs a mod that adds the Shear.", kEnabled, 1},
    {"scope_reticles", "Scope reticle fix", "Centres the reticles of the 4X Combat and 10X Sniper scopes. A change shows once the weapon is loaded again, such as in the next mission.", kEnabled, 1},
    {"penetration_colors", "Penetration colors", "Colors laser beams, shots, charge-ups and impacts by armor penetration: 2 orange, 3 yellow, 4 yellow-white, 5 blue-white, 6 and up light blue. Laser muzzle flashes turn yellow-white; those of the Sickles, Talon and Sai match the shot.", kEnabled, 1},
    {"ce96_effects", "CE-96 effects (Dune mod)", "Changes the CE-96 Lasgun: 20% dimmer with Laser beam glow reduction, and its color with Penetration colors. Needs that mod: without it this stays off. Off leaves the gun as that mod makes it.", kEnabled, 0},
    {"nova_effects", "Nova effects (Scope of Authority mod)", "Changes the LAS-44 Nova: its flash, charge-up, shot and impact take their colors with Penetration colors. Needs that mod: without it this stays off. Off leaves the gun as that mod makes it.", kEnabled, 0},
    {"obtruder_lights", "Obtruder light brightness", "Brightness of the Obtruder's flickering light and the glow around it. 100% is the game's.", kLevels, 2},
    {"obtruder_flash", "Obtruder firing flash", "Brightness of the flashes as the Obtruder charges and fires. 100% is the game's. Side effect: in missions with Watchers or Obtruders, the Arc Thrower's charge-up dims too, as do some flashes of the Crescent Overseer and the Harvester.", kLevels, 2},
    {"watcher_lights", "Watcher light brightness", "Brightness of all the Watcher's lights: its glow while it searches and chases, its alarm, its alarm flare and the purple light it shines on you. 100% is the game's. The visible beams have their own settings.", kLevels, 2},
    {"watcher_search_beam", "Watcher search beam", "Brightness of the blue beam while it searches and as it turns purple, and of the light it casts. 100% is the game's. It still detects you at any brightness.", kLevels, 1},
    {"watcher_chase_beam", "Watcher chase beam", "Brightness of the purple beams once it has found you, wide and narrow, and of the light they cast. 100% is the game's. The light also dims with Watcher light brightness.", kLevels, 3},
};

#define LOWEST 2 /* the penetrations that have a color */
#define HIGHEST 6
#define TIERS (HIGHEST - LOWEST + 1)
#define NONE (-1)
/* Damage ids that are looked up while playing: the loader gives out those of mods, so they are read from their rows (0
 * without the mod), and some impacts belong to whichever weapon is loaded. */
enum { BY_CE96 = 0x10000, BY_NOVA, BY_SHEAR, BY_HUGE_BEAM, BY_LARGE_BEAM, BY_MEDIUM_BEAM, BY_SMALL_BEAM };

/* A game name and the mod's resource it points at while its switch is `when`. While Penetration colors is on, a `flash`
 * name points at that flash's yellow-white copy (g from the game's, t from the reduced one), and a `hit` name at the
 * copy for the penetration of `damage`: the shot it goes with, or the main weapon with that size of beam. */
typedef struct Swap
{
    int which, when;
    uint64_t type, name;
    const char *own, *flash, *hit;
    uint32_t damage;
    uint64_t target, set, lit[2][TIERS]; /* [1]: made from the mod's reduced version */
} Swap;
#define OWN "telair/particle_pruner/"
#define SICKLE_FLASH 0x66DCA803CC77F2E9ull /* the Talon's too: each one's copies come with its own package */
#define SHEAR_HEAT 0xF4D03F31F8F8B4FCull /* the Shear's package alone */
#define ORBITAL_BEAM 0xFD2C40B16D5D4EDAull
#define DAGGER_FLASH 0x1E8890867AA6426Full /* only the Dagger's and Talon's package has it */
#define QUASAR_FLASH 0xE04590C111D3EC7Dull
#define QUASAR_BLAST 0xB5991A661A4067C3ull /* the Shear's charged shot goes off with it too */
#define FULLY_CHARGED 0x0F51831E3E9D4840ull /* shared with the Railgun */
#define RAILGUN_CHARGE 0x30232260C5774085ull /* the Railgun's alone */
#define FLASH(name, id) {NONE, 0, PARTICLES, id, NULL, name, NULL, 0, 0, 0, {{0}}}
#define HIT(name, id, damage) {NONE, 0, PARTICLES, id, NULL, NULL, name, damage, 0, 0, {{0}}}
static Swap g_swaps[] = {
    {BEAMS, 1, PARTICLES, 0x1EBE3CA801A89646ull, OWN "beam_large", NULL, NULL, 0, 0, 0, {{0}}},
    {BEAMS, 1, PARTICLES, 0x698B1C70167A03AEull, OWN "beam_medium", NULL, NULL, 0, 0, 0, {{0}}},
    {BEAMS, 1, PARTICLES, 0xDBAF8323AA29198Dull, OWN "beam_small", NULL, NULL, 0, 0, 0, {{0}}},
    {PUFF, 1, PARTICLES, SICKLE_FLASH, OWN "flash_sickle", NULL, "flash_sickle", 48u, 0, 0, {{0}}},
    {PUFF, 1, PARTICLES, 0xA15A658B99D8B4B3ull, OWN "flash_double_edge", NULL, "flash_des_1", 48u, 0, 0, {{0}}},
    {TALON, 1, PARTICLES, 0x5BBFF828186C31DDull, OWN "talon_glow", "talon_glow", NULL, 0, 0, 0, {{0}}},
    {SHEAR, 1, PARTICLES, 0x60C5C5660D630748ull, OWN "shear_heat_muzzle", "shear_heat_muzzle", NULL, 0, 0, 0, {{0}}},
    {SHEAR, 1, PARTICLES, SHEAR_HEAT, OWN "shear_heat", NULL, NULL, 0, 0, 0, {{0}}},
    {SCOPES, 0, TEXTURE, 0xA77FE193C439C83Full, OWN "reticle_10x_game", NULL, NULL, 0, 0, 0, {{0}}},
    {SCOPES, 0, TEXTURE, 0x12CA15252610A40Aull, OWN "reticle_4x_game", NULL, NULL, 0, 0, 0, {{0}}},
    {NONE, 0, PARTICLES, ORBITAL_BEAM, OWN "ap/orbital", NULL, NULL, 0, 0, 0, {{0}}}, /* only ever its penetration color */
    HIT("flash_des_2", 0x0FACE9BFB1C38FE1ull, 50u), /* the Double-Edge Sickle has a flash and a shot for each heat level */
    HIT("flash_des_3", 0x2ED0134A2289001Dull, 51u),
    HIT("flash_des_4", 0xF6305E17E32F3889ull, 52u),
    HIT("flash_sai", 0x4DDD2173827CCD6Dull, 49u),
    FLASH("flash_hot_shot", 0xFFD9D8C5090CE8B0ull),
    FLASH("flash_dagger", DAGGER_FLASH),
    FLASH("flash_laser_cannon", 0x7E62AF4039354DD5ull), /* the Laser Sentry and the enemies' tripod too */
    FLASH("flash_quasar", QUASAR_FLASH),
    FLASH("flash_nova", 0x9A8745228C68D36Cull),
    FLASH("flash_shear_charge", 0xB444978099412463ull),
    HIT("beam_small_dirt", 0x7106FFF942075DB0ull, 500u),
    HIT("beam_small_metal", 0xD5B75294D64FE9D8ull, 500u),
    HIT("beam_small_mud", 0x3B3CE30ED9BA6DC5ull, 500u),
    HIT("beam_small_sand", 0x9D9C28E746814607ull, 500u),
    HIT("beam_small_snow", 0x7885133CBC88A7E5ull, 500u),
    HIT("beam_small_stone", 0xF329E4ED6E6864F4ull, 500u),
    HIT("beam_small_water", 0x8AAB3692575044D0ull, 500u),
    HIT("beam_medium_dirt", 0xA9775559896AE1F7ull, BY_MEDIUM_BEAM),
    HIT("beam_medium_metal", 0x56C946B12E1D4A83ull, BY_MEDIUM_BEAM),
    HIT("beam_medium_mud", 0x5BDECE237DB45BE6ull, BY_MEDIUM_BEAM),
    HIT("beam_medium_sand", 0x7473EB2257BA2BC8ull, BY_MEDIUM_BEAM),
    HIT("beam_medium_snow", 0x58FE37F92CA239F5ull, BY_MEDIUM_BEAM),
    HIT("beam_medium_stone", 0x48BF3CA2B4589D6Cull, BY_MEDIUM_BEAM),
    HIT("beam_medium_water", 0xDCD94D0902BEC03Full, BY_MEDIUM_BEAM),
    HIT("beam_large_dirt", 0xE8039957120ABC51ull, BY_LARGE_BEAM),
    HIT("beam_large_metal", 0xEAEDD8D4FAF4E3F4ull, BY_LARGE_BEAM),
    HIT("beam_large_mud", 0xBACD9596BCF5EA8Cull, BY_LARGE_BEAM),
    HIT("beam_large_sand", 0x73C6CB376CDFEA4Aull, BY_LARGE_BEAM),
    HIT("beam_large_snow", 0xED8565F62D1D2DA4ull, BY_LARGE_BEAM),
    HIT("beam_large_stone", 0x980B51936DA2FAB5ull, BY_LARGE_BEAM),
    HIT("beam_large_water", 0xEA87170FD3C66744ull, BY_LARGE_BEAM),
    HIT("beam_huge_bug", 0x087DB9A0E8771B6Bull, BY_HUGE_BEAM),
    HIT("beam_huge_flesh", 0x2AB30B5824D3A3D2ull, BY_HUGE_BEAM),
    HIT("beam_huge_metal", 0xDEEDE90291FF6151ull, BY_HUGE_BEAM),
    HIT("beam_huge_sand", 0x0566AEAA70A854A2ull, BY_HUGE_BEAM),
    HIT("beam_huge_snow", 0x10A04C7945F0DEE8ull, BY_HUGE_BEAM),
    HIT("beam_huge_stone", 0x019F526BF65A3CB7ull, BY_HUGE_BEAM),
    HIT("beam_huge_water", 0x5E0B18840C42AB6Eull, BY_HUGE_BEAM),
    HIT("blast_quasar", QUASAR_BLAST, 383u),
    HIT("charge_quasar", 0xB6AE3A875EFDE4B5ull, 383u),
    HIT("charged_quasar", FULLY_CHARGED, 383u),
    HIT("charge_nova", 0xA513C111422196ADull, BY_NOVA), /* the Scope of Authority mod's */
    HIT("cooldown_nova", 0xA7E983909E7C9593ull, BY_NOVA),
    {BEAMS, 1, PARTICLES, 0xADD82EE7A7351E0Eull, OWN "beam_ce96", NULL, NULL, 0, 0, 0, {{0}}}, /* a fifth dimmer; its flash is part of it */
    {BEAMS, 1, PARTICLES, 0xA5EEDE2656664679ull, OWN "hit_ce96", NULL, "beam_ce96", BY_CE96, 0, 0, {{0}}},
    {BEAMS, 1, PARTICLES, 0x98871369CAE2C32Bull, OWN "hit_ce96_dirt", NULL, "beam_ce96_dirt", BY_CE96, 0, 0, {{0}}},
};
#define SWAPS ((int)(sizeof g_swaps / sizeof g_swaps[0]))

#define CE96_WEAPON 0xD279077DE9D2CA75ull /* entities; the CE-96 comes in the Scythe's package */
#define SHEAR_WEAPON 0x7E3145A5BAA4B948ull
#define QUASAR_WEAPON 0x35A61296619CC47Eull
/* Effects two weapons share: the one the player holds last decides whose color they take. `by`: the second weapon's
 * damage; its own copies are `hit`, or the same ones (NULL). */
enum { SHARE_FLASH, SHARE_BLAST, SHARE_SMALL, SHARE_MEDIUM, SHARES };
static struct Share
{
    const char *names, *hit;
    uint32_t by;
    int second; /* the second weapon's turn */
    uint64_t lit[2][TIERS];
} g_shares[SHARES] = {
    {"flash_sickle", "flash_talon", 54u, 0, {{0}}},
    {"blast_quasar", "blast", BY_SHEAR, 0, {{0}}},
    {"beam_small", NULL, BY_SMALL_BEAM, 0, {{0}}}, /* Dagger, Trident */
    {"beam_medium", NULL, 503u, 1, {{0}}}, /* Scythe and Shear, Rover: the Rover's when neither is loaded */
};
static const struct
{
    uint64_t weapon;
    int share, second;
} kHolds[] = {
    {0x8645F167B3C813A2ull, SHARE_FLASH, 0}, {0x416D053372C4E433ull, SHARE_FLASH, 1},  /* Sickle, Talon */
    {0x35A61296619CC47Eull, SHARE_BLAST, 0}, {SHEAR_WEAPON, SHARE_BLAST, 1},  /* Quasar, Shear */
    {0x7B06196E90154C88ull, SHARE_SMALL, 0}, {0x3C86E871923F3970ull, SHARE_SMALL, 1},  /* Dagger, Trident */
};

/* A gun keeps the flash it was made with, so the Sickle and the Talon, which name the same one, cannot take turns: each
 * gun's own record is pointed at its own copy. The copy comes with the gun's package, so it is there when the gun is.
 * The same goes for the Quasar's fully-charged light, which is the Railgun's. */
static struct Gun
{
    const char *label, *hit;
    uint64_t entity, game;
    uint32_t damage;
    int tidied; /* its _t copies are used while the puff removal is on */
    int looked;
    uint64_t* flash;
    uint64_t lit[2][TIERS];
} g_guns[] = {
    {"Sickle", "flash_sickle", 0x8645F167B3C813A2ull, SICKLE_FLASH, 48u, 1, 0, NULL, {{0}}},
    {"Talon", "flash_talon", 0x416D053372C4E433ull, SICKLE_FLASH, 54u, 1, 0, NULL, {{0}}},
    {"Quasar", "charged_quasar", QUASAR_WEAPON, FULLY_CHARGED, 383u, 0, 0, NULL, {{0}}},
};
#define GUN_QUASAR 2
#define GUNS ((int)(sizeof g_guns / sizeof g_guns[0]))

/* The effects that take penetration colors. Copies are named ap/<name>/<g or t>/<tier>: g made from the game's effect, t
 * from the mod's reduced one. The game's beams are orange already, so they have no copy for tier 2. */
#define ORBITAL_DAMAGE 513u /* the Orbital Laser's damage id */
typedef struct Look { const char* name; uint64_t game; uint64_t own[2][TIERS]; } Look;
static Look g_looks[] = {
    {"beam_large", 0x1EBE3CA801A89646ull, {{0}}},   /* Laser Cannon, Laser Sentry, the Shear with the Rapid Heat Sink */
    {"beam_medium", 0x698B1C70167A03AEull, {{0}}},  /* Scythe, Shear, Rover */
    {"beam_small", 0xDBAF8323AA29198Dull, {{0}}},   /* Dagger, Trident */
    {"beam_ce96", 0xADD82EE7A7351E0Eull, {{0}}},    /* the Dune warbond's Lasgun; no row names it without that mod */
    {"shot_sickle", 0xFE7E1204782AB2D4ull, {{0}}},  /* Sickle, Double-Edge Sickle while cool */
    {"shot_hotshot", 0xAA3E9927A36A96FBull, {{0}}}, /* Double-Edge Sickle while hot, Talon */
    {"shot_sai", 0x9916EDED8D58907Dull, {{0}}},
    {"shot_shark", 0x22DF69CA7B5F14F2ull, {{0}}},   /* Hot-shot Marksman */
    {"shot_shear", 0x686DD89BB38E16C5ull, {{0}}},   /* the Shear's charged shot */
    {"shot_quasar", 0x3929BE9199A69F5Bull, {{0}}},  /* Quasar, and the Nova of the Scope of Authority mod */
    {"hit_sickle", 0xA424C1FF90103592ull, {{0}}},   /* what a bolt breaks up into: Sickle, Sai */
    {"hit_talon", 0xB75BDEC789DA8C55ull, {{0}}},
    {"hit_hotshot", 0xF666325824960B0Eull, {{0}}},  /* Double-Edge Sickle */
    {"hit_shark", 0x40E044E5B8E2AC43ull, {{0}}},
    {"hit_quasar", 0x91FC00C325F5200Bull, {{0}}},
    {"orbital", 0, {{0}}},                          /* one user, so its name is overridden instead of a row */
};
enum
{
    LOOKS = sizeof g_looks / sizeof g_looks[0],
    LOOK_BEAMS = 4, /* these first ones have a t copy */
    LOOK_CE96 = 3,
    LOOK_SHEAR = 8,
    LOOK_QUASAR = 9,
    LOOK_HITS = 10, /* the bolts end here */
    LOOK_ORBITAL = LOOKS - 1
};
#define BEAM_EFFECT_AT 0x30u /* in a beam type's 112-byte row */
#define DOUBLE_EDGE 0x295BEB26DC4F8FF1ull /* its entity */
/* The game settles on an impact before the weapon in hand can decide it. With a Dagger or Talon about, the Trident's beam
 * is given the medium impact, in the Trident's color, as long as no weapon that uses the medium one is loaded. */
#define TRIDENT_BEAM 6u
#define TRIDENT_MATERIAL 0x71F9438A526A2B7Dull /* its package's alone */
#define IMPACT_AT 0x2Cu /* in a beam type's row: the size of its impact */
#define IMPACT_SMALL 22u
#define IMPACT_MEDIUM 24u
#define LOOK_LARGE 0
#define LOOK_USUAL 1
#define LOOK_SMALL 2
#define VANILLA_BEAMS 31u
#define VANILLA_PROJECTILES 351u
#define VANILLA_DAMAGE 650u
#define ADDED_TYPES 1024u /* looked for past the vanilla ones; the loader answers 0 for those no mod added */

/* The Vanilla Plus Megapack's options menu, version 1 (its external/vpm_mom.h). */
typedef struct MomOption
{
    const char *type, *label, *mod, *mod_id, *description;
    const char* const* choices;
    int32_t choice_count, has_default;
    double default_value;
    int32_t has_min, has_max, has_step;
    double min, max, step;
    int32_t gap;
} MomOption;
typedef struct MomApi
{
    uint32_t version, api_size, option_size, word_0c;
    int (*register_option)(const char* key, const MomOption* option, const char** error);
    int (*get_value)(const char* key, double* value);
    int (*set_value)(const char* key, double value, const char** error);
    int (*on_change)(const char* key, void (*changed)(const char*, double, void*), void* context);
    int (*ready)(void);
} MomApi;
_Static_assert(sizeof(MomOption) == 112 && sizeof(MomApi) == 56, "the menu's version 1 layout");

static const HfApi* g_hf;
static HfMod* g_mod;
static int g_on[SWITCHES], g_default[SWITCHES], g_chosen[SWITCHES], g_locked[SWITCHES]; /* chosen: by the settings file; locked: off, its mod is not there */
static int Choices(int i) { return kSwitches[i].choices == kLevels ? LEVELS : 2; }
static int g_loaded, g_rowsReady, g_entitiesReady, g_menuSeen, g_menuRefused, g_iniDone;
static int g_tridentMedium;
static uint64_t g_primary, g_held; /* the primary held last, and the weapon */
static uint32_t g_ce96Damage, g_novaDamage, g_shearDamage;
/* Whose color each size of beam impact has: these weapons', until a gun with that size of beam is drawn, a mod's too. The
 * small one is the Dagger's or this. */
static uint32_t g_largeDamage = 507u, g_mediumDamage = 501u, g_smallDamage = 508u;
static volatile uint32_t g_gun, g_gunBeam; /* the entity in hand (0: none) and the beam type it fires (0: none) */
static uint32_t g_colouredBeam;   /* the one whose color the impacts have */
static HfFn_BeamTypeOf g_beamTypeNext;
static float g_wait, g_time;
static char g_ini[1024];

static const MomApi* Menu(void)
{
    HMODULE pack = GetModuleHandleA("vanilla_plus_megapack.dll");
    const MomApi* (*get)(uint32_t) = pack != NULL ? (const MomApi* (*)(uint32_t))(void*)GetProcAddress(pack, "vpm_mom_api") : NULL;
    const MomApi* menu = get != NULL ? get(1) : NULL;
    return menu != NULL && menu->version == 1 && menu->api_size >= sizeof(MomApi) && menu->option_size == sizeof(MomOption) ? menu : NULL;
}

static void Turn(int i, int on, const char* from)
{
    if (g_on[i] == on) return;
    g_on[i] = on;
    g_hf->log(g_mod, "%s: %s (%s)", kSwitches[i].label, kSwitches[i].choices[on], from);
}

/* The switches as the menu has them. The menu forgets its rows when it starts over, so a missing one is added again. */
static void ReadMenu(void)
{
    const MomApi* menu = Menu();
    if (menu == NULL || g_menuRefused) return;
    for (int i = 0; i < SWITCHES; i++)
    {
        char key[96];
        double value = 0;
        /* A row has at least two choices, so a locked one has the same twice. Its key is its own: a click on it does not
         * touch what the player chose for when the mod is there. The menu holds a click until it is applied and does not
         * tell of it, so the row is set to its first choice at every look: that drops the click and draws the row again. */
        static const char* const kLocked[] = {"Mod not found", "Mod not found"};
        snprintf(key, sizeof key, "local.particle-pruner.%s%s", kSwitches[i].key, g_locked[i] ? "_locked" : "");
        if (!menu->get_value(key, &value))
        {
            const char* why = NULL;
            MomOption row = {"choice", kSwitches[i].label, "Particle Pruner", "local.particle-pruner", kSwitches[i].about, g_locked[i] ? kLocked : kSwitches[i].choices, Choices(i),
                             1, 1.0 + g_default[i], 0, 0, 0, 0, 0, 0, 0};
            if (!menu->register_option(key, &row, &why))
            {
                g_menuRefused = 1;
                g_hf->log(g_mod, "the options menu refused %s: %s. The switches stay as they are.", key, why != NULL ? why : "no reason given");
                return;
            }
            if (!menu->get_value(key, &value)) continue;
        }
        const char* unset = NULL;
        if (g_locked[i]) menu->set_value(key, 1, &unset);
        for (int c = 0; c < Choices(i) && !g_locked[i]; c++) if (value == 1.0 + c) Turn(i, c, "options menu");
    }
    if (!g_menuSeen) g_menuSeen = 1, g_hf->log(g_mod, "%d switches in the game's options, under MODS", SWITCHES);
}

/* mods\particle-pruner.ini, for players without the menu. mod_folder is mods\<mod> or mods\.unpacked\<zip>\<mod>. */
static void FindIni(void)
{
    const char* folder = g_hf->mod_folder(g_mod);
    size_t n = folder != NULL ? strlen(folder) : 0;
    if (n == 0 || n > sizeof g_ini - 32) return;
    memcpy(g_ini, folder, n + 1);
    for (char* c = g_ini; *c; c++) if (*c == '/') *c = '\\';
    while (n > 0 && g_ini[n - 1] == '\\') g_ini[--n] = 0;
    char* cut = strstr(g_ini, "\\.unpacked\\");
    if (cut == NULL) cut = strrchr(g_ini, '\\');
    if (cut == NULL) { g_ini[0] = 0; return; }
    strcpy(cut, "\\particle-pruner.ini");
}

static FILE* OpenIni(const wchar_t* mode)
{
    wchar_t path[1024];
    if (g_ini[0] == 0 || MultiByteToWideChar(CP_UTF8, 0, g_ini, -1, path, 1024) == 0) return NULL;
    return _wfopen(path, mode);
}

static int ReadIni(void)
{
    FILE* f = OpenIni(L"rb");
    if (f == NULL) return 0;
    char line[256], key[64];
    int value;
    while (fgets(line, sizeof line, f) != NULL)
        if (sscanf(line, " %63[a-z_] = %d", key, &value) == 2)
            for (int i = 0; i < SWITCHES; i++)
            {
                if (strcmp(key, kSwitches[i].key) != 0) continue;
                if (Choices(i) == 2 && (value == 0 || value == 1)) g_chosen[i] = 1, Turn(i, value, "particle-pruner.ini");
                if (Choices(i) == LEVELS && value >= 0 && value <= 100) Turn(i, (100 - value + 12) / 25, "particle-pruner.ini");
            }
    fclose(f);
    return 1;
}

static void WriteIni(void)
{
    FILE* f = OpenIni(L"wb");
    if (f == NULL) return;
    fprintf(f, "; Particle Pruner's switches: 1 on, 0 off; a brightness is in percent. Read when the game starts.\r\n"
               "; With the Vanilla Plus Megapack they are in the game's options under MODS instead, and this file is not used.\r\n");
    for (int i = 0; i < SWITCHES; i++)
    {
        int found = i == CE96 || i == NOVA; /* left out, so that it follows the mod being there */
        fprintf(f, "\r\n; %s: %s\r\n%s%s%s = %d\r\n", kSwitches[i].label, kSwitches[i].about, found ? "; To choose, take away the ; in front of the next line. Without that mod it stays off.\r\n" : "",
                found ? "; " : "", kSwitches[i].key, Choices(i) == LEVELS ? 100 - 25 * g_on[i] : g_on[i]);
    }
    fclose(f);
    g_hf->log(g_mod, "no options menu (Vanilla Plus Megapack) here: the switches are in %s", g_ini);
}

/* The game's functions, once HellForge has them. A row or a name points at the mod's resource only while the game has that
 * resource loaded: the copies come and go with the packages of the weapons that use them. */
static struct
{
    HfFn_SetResourceOverride set;
    HfFn_ClearResourceOverride clear;
    HfFn_CanGetResource here;
    HfFn_BeamInfoOf beam;
    HfFn_ProjectileInfoOf projectile;
    HfFn_DamageInfoOf damage;
} g_game;

static int FindFunctions(void)
{
    static int told;
    if (g_game.set == NULL) g_game.set = hf_fn_SetResourceOverride(g_mod);
    if (g_game.clear == NULL) g_game.clear = hf_fn_ClearResourceOverride(g_mod);
    if (g_game.here == NULL) g_game.here = hf_fn_CanGetResource(g_mod);
    if (g_game.beam == NULL) g_game.beam = hf_fn_BeamInfoOf(g_mod);
    if (g_game.projectile == NULL) g_game.projectile = hf_fn_ProjectileInfoOf(g_mod);
    if (g_game.damage == NULL) g_game.damage = hf_fn_DamageInfoOf(g_mod);
    if (g_game.set != NULL && g_game.clear != NULL && g_game.here != NULL) return 1;
    if (!told) told = 1, g_hf->log(g_mod, "this HellForge or game build lacks the functions that swap effects: they stay the game's own");
    return 0;
}

static int Has(size_t field) { return g_hf->size >= field + sizeof(void*); }

/* The mods whose guns have a setting here. Not found, or no way to ask: off, and the setting is locked. */
static void FindMods(void)
{
    static const struct { int which; const char *id, *label; } kMods[] = {
        {CE96, "local.dune-weapons-backport", "the Dune warbond"}, {NOVA, "giblett.scope-of-authority", "Scope of Authority"}};
    for (size_t m = 0; m < sizeof kMods / sizeof kMods[0]; m++)
    {
        int found = 0;
        HfModInfo info = {.size = sizeof info};
        for (uint32_t i = 0; !found && i < 1024 && Has(offsetof(HfApi, mods)) && g_hf->mods != NULL && g_hf->mods(g_mod, i, &info); i++, info.size = sizeof info)
            found = info.id != NULL && strcmp(info.id, kMods[m].id) == 0 && info.loaded == 1;
        g_default[kMods[m].which] = found;
        g_locked[kMods[m].which] = !found;
        if (!found || !g_chosen[kMods[m].which]) g_on[kMods[m].which] = found;
        g_hf->log(g_mod, "%s: %s", kMods[m].label, found ? "found" : "not found");
    }
}

/* The effects those mods bring, with the materials this mod's copies of them draw with. A copy takes an effect's place
 * only while the mod's own effect and all of these are loaded, so a version of the mod that goes without one keeps its
 * own look and nothing else changes. */
#define NEEDS 10
static struct Borrowed
{
    int which;
    uint64_t name;
    const char* label;
    uint64_t needs[NEEDS];
    int fits; /* 0: not looked at, 1: all there, 2: one is missing */
} g_borrowed[] = {
    {CE96, 0xADD82EE7A7351E0Eull, "CE-96 beam",
     {0xCBEFF2D901660FBBull, 0x8CFF9D11BDF20744ull, 0xF7371CF72F4C7527ull, 0xC3D7E873819C59AAull, 0xA7DC9FB317F49ECCull, 0x65DD6AA2510372D6ull}, 0},
    {CE96, 0xA5EEDE2656664679ull, "CE-96 impact",
     {0xE2163AA3132DDC3Aull, 0xB15815B38797FE7Dull, 0x9F633E0DE0907687ull, 0x3D48B5BC1D4808D2ull, 0xB9A309411C65B8B9ull, 0xCBBF07642B8FAD38ull,
      0xBA266588980B7126ull}, 0},
    {CE96, 0x98871369CAE2C32Bull, "CE-96 impact on dirt",
     {0xCBBF07642B8FAD38ull, 0xE2163AA3132DDC3Aull, 0xB15815B38797FE7Dull, 0x9F633E0DE0907687ull, 0xCD08DDEA6886D206ull, 0x3D48B5BC1D4808D2ull,
      0xB92FA2EF044BDFB0ull, 0x462796AF9381C2F5ull, 0xB9A309411C65B8B9ull, 0xBA266588980B7126ull}, 0},
    {NOVA, 0x9A8745228C68D36Cull, "Nova flash",
     {0x6576EB02A40B6F3Full, 0x0153AEB3CEE7B7C7ull, 0xCA248D611C5AADA6ull, 0xFDA90652B6A8D1E5ull, 0x9B2A51D549444F2Aull}, 0},
    {NOVA, 0xA513C111422196ADull, "Nova charge-up",
     {0xCBEFF2D901660FBBull, 0x10B9036B0CA033C3ull, 0x543838FFE71B55C1ull, 0x16BE9538E825BC25ull, 0xFDA90652B6A8D1E5ull, 0x1E5B4F1F2579B76Eull,
      0xC1F314D940A53371ull}, 0},
    {NOVA, 0xA7E983909E7C9593ull, "Nova cooldown",
     {0xCBEFF2D901660FBBull, 0x10B9036B0CA033C3ull, 0x16BE9538E825BC25ull, 0x03CF6443C23B3209ull, 0xFDA90652B6A8D1E5ull}, 0},
};

/* Whether a copy may take this effect's place: always for the game's own. */
static int Fits(uint64_t name)
{
    for (size_t b = 0; b < sizeof g_borrowed / sizeof g_borrowed[0]; b++)
    {
        struct Borrowed* effect = &g_borrowed[b];
        if (effect->name != name) continue;
        if (!g_on[effect->which] || !g_game.here(PARTICLES, name)) return 0;
        uint64_t missing = 0;
        for (int n = 0; n < NEEDS && effect->needs[n] != 0 && missing == 0; n++)
            if (!g_game.here(MATERIAL, effect->needs[n])) missing = effect->needs[n];
        int fits = missing == 0 ? 1 : 2;
        if (fits != effect->fits && (fits == 2 || effect->fits == 2))
            g_hf->log(g_mod, fits == 1 ? "%s: all it needs is loaded now" : "%s: material %016llx is not loaded, so it stays as its mod makes it", effect->label,
                      (unsigned long long)missing);
        effect->fits = fits;
        return fits == 1;
    }
    return 1;
}

/* The armor penetration a damage id has now, or 0. */
static uint32_t Penetration(uint32_t id)
{
    const HfDamageInfo* d = NULL;
    if (id == 0) return 0;
    if (id < VANILLA_DAMAGE) d = g_game.damage != NULL ? g_game.damage(id) : NULL;
    else if (Has(offsetof(HfApi, damage_row))) d = (const HfDamageInfo*)g_hf->damage_row(id);
    return d != NULL && d->id == id ? d->armor_penetration[0] : 0;
}

/* The copy of a look for a penetration, or the game's effect when there is none or it is not loaded. */
static uint64_t Coloured(int look, uint32_t penetration)
{
    const Look* l = &g_looks[look];
    if (!g_on[COLORS] || penetration == 0 || !Fits(l->game)) return l->game;
    uint32_t tier = penetration < LOWEST ? LOWEST : penetration > HIGHEST ? HIGHEST : penetration;
    uint64_t own = l->own[look < LOOK_BEAMS && g_on[BEAMS]][tier - LOWEST];
    return g_game.here(PARTICLES, own) ? own : l->game;
}

/* The look an effect is, the game's or any of the copies, or -1. */
static int LookOf(uint64_t effect)
{
    if (effect == 0) return -1;
    for (int l = 0; l < LOOK_ORBITAL; l++)
    {
        if (g_looks[l].game == effect) return l;
        for (int t = 0; t < 2 * TIERS; t++) if (g_looks[l].own[t / TIERS][t % TIERS] == effect) return l;
    }
    return -1;
}

static void ColourRow(const char* what, uint32_t type, uint64_t* effect, uint32_t damage)
{
    int look = LookOf(*effect);
    if (look < 0) return;
    uint32_t penetration = Penetration(damage);
    uint64_t want = Coloured(look, penetration);
    if (want == *effect || g_hf->write((uintptr_t)effect, &want, sizeof want) != 0) return;
    g_hf->log(g_mod, "%s %u (%s): damage %u, penetration %u, now shows %s", what, type, g_looks[look].name, damage, penetration,
              want == g_looks[look].game ? "the game's effect" : "its penetration color");
}

static void TridentImpact(uint32_t type, uint32_t* size)
{
    uint32_t want = g_tridentMedium ? IMPACT_MEDIUM : IMPACT_SMALL;
    if ((*size != IMPACT_SMALL && *size != IMPACT_MEDIUM) || *size == want || g_hf->write((uintptr_t)size, &want, sizeof want) != 0) return;
    g_hf->log(g_mod, "beam %u's impact: %s", type, g_tridentMedium ? "the medium one, in its own color" : "the small one");
}

/* Which weapons are loaded decides who the shared impacts belong to, so they are right before a gun is made. */
static void Loaded(void)
{
    int medium = g_game.here(PARTICLES, g_looks[LOOK_USUAL].own[0][3 - LOWEST]); /* its copy is in every package with that beam */
    g_tridentMedium = g_on[COLORS] && g_rowsReady && !medium && g_game.here(MATERIAL, TRIDENT_MATERIAL) && g_game.here(PARTICLES, DAGGER_FLASH);
    int shear = g_game.here(PARTICLES, SHEAR_HEAT), scythe = g_game.here(PARTICLES, g_looks[LOOK_CE96].own[0][0]) && g_primary != CE96_WEAPON;
    g_shares[SHARE_MEDIUM].second = !shear && !scythe;
}

static uint8_t* BeamRow(uint32_t type)
{
    uint8_t* row = type == 0 ? NULL : type < VANILLA_BEAMS ? (g_game.beam != NULL ? g_game.beam(type) : NULL)
                                    : Has(offsetof(HfApi, beam_row)) ? (uint8_t*)g_hf->beam_row(type) : NULL;
    return row != NULL && *(const uint32_t*)row == type ? row : NULL;
}

/* The beam type of a gun's own record, 0 for a gun without one. The game's BeamTypeOf must not be asked instead: it reads
 * outside its table for a gun that fires no beam. */
static uint32_t RecordBeam(uint64_t resource)
{
    uint32_t type = 0, stride = 0;
    uintptr_t record = resource != 0 && g_entitiesReady && Has(offsetof(HfApi, component_record)) ? g_hf->component_record("BeamWeaponComponentData", resource, &stride) : 0;
    return record != 0 && stride >= sizeof type && g_hf->read(record, &type, sizeof type) == 0 ? type : 0;
}

/* The Laser Bushwhacker's second fire mode has a beam of its own, which only the answer to the game's question at each shot
 * tells. The question is the game's: the gun has a beam. */
static uint32_t BeamTypeSeen(void* beams, uint32_t weapon)
{
    uint32_t type = g_beamTypeNext(beams, weapon);
    if (weapon != 0 && weapon == g_gun && type != 0xFFFFFFFFu) g_gunBeam = type;
    return type;
}

/* The gun in hand gives its size of impact its color. */
static void HeldBeam(void)
{
    uint32_t type = g_gunBeam;
    if (!g_rowsReady || type == 0 || type >= VANILLA_BEAMS + ADDED_TYPES) return;
    const uint8_t* row = BeamRow(type);
    int look = row != NULL ? LookOf(*(const uint64_t*)(row + BEAM_EFFECT_AT)) : -1;
    if (look < 0) return;
    uint32_t damage = ((const HfBeamSettings*)row)->damage;
    if (look == LOOK_LARGE) g_largeDamage = damage;
    if (look == LOOK_USUAL) g_mediumDamage = damage;
    if (look == LOOK_SMALL && damage != 500u) g_smallDamage = damage;
    if (look == LOOK_SMALL) g_shares[SHARE_SMALL].second = damage != 500u;
    if (type != g_colouredBeam) g_hf->log(g_mod, "the gun in hand fires beam %u (%s): damage %u, penetration %u", type, g_looks[look].name, damage, Penetration(damage));
    g_colouredBeam = type;
}

/* Every beam and projectile type, the game's and those mods added: a row says what it shows and what damage it deals. */
static void ColourRows(void)
{
    static int listed;
    if (!g_rowsReady) return;
    for (uint32_t type = 1; type < VANILLA_BEAMS + ADDED_TYPES; type++)
    {
        uint8_t* row = BeamRow(type);
        if (row == NULL) continue;
        uint32_t damage = ((const HfBeamSettings*)row)->damage;
        if (!listed)
        {
            char words[28 * 9 + 1];
            for (int w = 0; w < 28; w++) snprintf(words + 9 * w, 10, " %08x", ((const uint32_t*)row)[w]); /* one of them says which size of impact it has */
            g_hf->log(g_mod, "beam %u: effect %016llx, damage %u, penetration %u, row%s", type,
                      (unsigned long long)*(uint64_t*)(row + BEAM_EFFECT_AT), damage, Penetration(damage), words);
        }
        if (LookOf(*(uint64_t*)(row + BEAM_EFFECT_AT)) == LOOK_CE96) g_ce96Damage = damage;
        ColourRow("beam", type, (uint64_t*)(row + BEAM_EFFECT_AT), damage);
        /* Beams mods copied from it as well, while they have its color. */
        if (type == TRIDENT_BEAM || (type >= VANILLA_BEAMS && LookOf(*(uint64_t*)(row + BEAM_EFFECT_AT)) == LOOK_SMALL && Penetration(damage) == Penetration(508u)))
            TridentImpact(type, (uint32_t*)(row + IMPACT_AT));
    }
    for (uint32_t type = 1; type < VANILLA_PROJECTILES + ADDED_TYPES; type++)
    {
        HfProjectileSettings* row = type < VANILLA_PROJECTILES ? (g_game.projectile != NULL ? g_game.projectile(type) : NULL)
                                                               : (HfProjectileSettings*)g_hf->projectile_row(type);
        if (row == NULL || row->type != type) continue;
        int bolt = LookOf(row->spawn_effect);
        if (bolt == LOOK_SHEAR) g_shearDamage = row->damage;
        if (bolt == LOOK_QUASAR && type >= VANILLA_PROJECTILES) g_novaDamage = row->damage;
        /* The Nova fires the Quasar's bolt: without its setting it shows that one as the game has it. */
        uint32_t damage = bolt == LOOK_QUASAR && type >= VANILLA_PROJECTILES && !g_on[NOVA] ? 0 : row->damage;
        ColourRow("projectile", type, &row->spawn_effect, damage);
        /* Enemy lasers break up into the same effect as the Sickle's, so only the players' bolts are changed. */
        if (bolt >= 0 && bolt < LOOK_HITS)
            ColourRow("end of projectile", type, &row->flight_effect, damage);
    }
    listed = 1;
}

static uint32_t DamageOf(uint32_t damage)
{
    switch (damage)
    {
    case BY_CE96: return g_ce96Damage;
    case BY_NOVA: return g_novaDamage;
    case BY_HUGE_BEAM: return g_game.here(PARTICLES, ORBITAL_BEAM) ? ORBITAL_DAMAGE : 507u; /* else turrets with the cannon's damage */
    case BY_SHEAR: return g_shearDamage;
    case BY_LARGE_BEAM: return g_largeDamage;
    case BY_MEDIUM_BEAM: return g_mediumDamage;
    case BY_SMALL_BEAM: return g_smallDamage;
    default: return damage;
    }
}

static struct Share* ShareOf(const char* hit)
{
    for (int i = 0; i < SHARES; i++) if (strncmp(hit, g_shares[i].names, strlen(g_shares[i].names)) == 0) return &g_shares[i];
    return NULL;
}

/* The copy for a damage id's penetration, or 0 when it is not loaded. */
static uint64_t Copy(uint64_t type, const uint64_t copies[TIERS], uint32_t damage)
{
    uint32_t penetration = Penetration(damage);
    if (penetration == 0) return 0;
    uint64_t own = copies[(penetration < LOWEST ? LOWEST : penetration > HIGHEST ? HIGHEST : penetration) - LOWEST];
    return g_game.here(type, own) ? own : 0;
}

/* The fully-charged light is left to a loaded Railgun, unless the Quasar in hand has no way to a copy of its own. */
static int LeftToRailgun(const Swap* s)
{
    return s->name == FULLY_CHARGED && g_game.here(PARTICLES, RAILGUN_CHARGE) && (g_guns[GUN_QUASAR].flash != NULL || g_held != QUASAR_WEAPON);
}

/* The mod's resource a name should point at now, or 0. */
static uint64_t Target(const Swap* s)
{
    int on = s->which != NONE && g_on[s->which] == s->when;
    if (!Fits(s->name)) return 0;
    if (s->hit != NULL && g_on[COLORS] && g_rowsReady && !LeftToRailgun(s))
    {
        const struct Share* share = ShareOf(s->hit);
        uint64_t own = Copy(s->type, s->lit[on], DamageOf(s->damage));
        if (share != NULL)
        {
            uint64_t second = Copy(s->type, share->hit != NULL ? share->lit[on] : s->lit[on], DamageOf(share->by));
            if (share->hit == NULL ? share->second : second != 0 && (share->second || own == 0)) own = second;
        }
        if (g_tridentMedium && strncmp(s->hit, "beam_medium", 11) == 0)
            for (int i = 0; i < SWAPS; i++)
                if (g_swaps[i].hit != NULL && strncmp(g_swaps[i].hit, "beam_small", 10) == 0 && strcmp(g_swaps[i].hit + 10, s->hit + 11) == 0)
                    own = Copy(s->type, g_swaps[i].lit[0], 508u);
        if (own != 0) return own;
    }
    if (s->flash != NULL && g_on[COLORS] && g_game.here(s->type, s->name) && g_game.here(s->type, s->lit[on][0])) return s->lit[on][0];
    if (s->name == ORBITAL_BEAM)
        return !g_on[COLORS] ? 0 : Coloured(LOOK_ORBITAL, g_rowsReady ? Penetration(ORBITAL_DAMAGE) : 0); /* its .game is 0: no override */
    return on && g_game.here(s->type, s->target) ? s->target : 0;
}

/* Where a gun's records name the effect; all of each is searched, in case a game build moves it. */
static void FindFlash(struct Gun* gun)
{
    static const char* const kRecords[] = {"ProjectileWeaponComponentData", "WeaponChargeComponentData", "WeaponHeatComponentData", "WeaponDataComponentData"};
    gun->looked = 1;
    for (size_t i = 0; i < sizeof kRecords / sizeof kRecords[0] && gun->flash == NULL; i++)
    {
        uint32_t stride = 0;
        uint8_t* record = (uint8_t*)g_hf->component_record(kRecords[i], gun->entity, &stride);
        for (uint32_t at = 0; record != NULL && at + 8 <= stride && gun->flash == NULL; at += 8)
            if (*(uint64_t*)(record + at) == gun->game)
            {
                gun->flash = (uint64_t*)(record + at);
                g_hf->log(g_mod, "%s: %s is at +0x%X of its %s", gun->label, gun->hit, at, kRecords[i]);
            }
    }
    if (gun->flash == NULL) g_hf->log(g_mod, "%s: its records do not name %s: it shares the game's", gun->label, gun->hit);
}

static void OwnFlashes(void)
{
    if (!g_entitiesReady || !g_rowsReady) return;
    for (int i = 0; i < GUNS; i++)
    {
        struct Gun* gun = &g_guns[i];
        if (!gun->looked) FindFlash(gun);
        if (gun->flash == NULL) continue;
        uint32_t penetration = g_on[COLORS] ? Penetration(gun->damage) : 0;
        uint64_t want = penetration == 0 ? gun->game : gun->lit[gun->tidied && g_on[PUFF]][(penetration < LOWEST ? LOWEST : penetration > HIGHEST ? HIGHEST : penetration) - LOWEST];
        if (*gun->flash == want || g_hf->write((uintptr_t)gun->flash, &want, sizeof want) != 0) continue;
        g_hf->log(g_mod, "%s: the next one made has %s", gun->label, penetration == 0 ? "the effect it shares" : "one of its own color");
    }
}

/* The lights of the Watcher and the Obtruder, a variant of it. Copies are named lights/<name>/<percent>. Each beam of
 * the Watcher is one effect with the glow at its eye, the cone and the light it casts: its copies are named by the
 * percent of the glow, then of the beam. A purple light takes the lower of the two, as it belongs to both settings. */
#define WATCHER_ENTITY 0xAC60E78435098C9Dull
#define OBTRUDER_ENTITY 0x34DFD23365472E9Eull
static struct Lamp
{
    int which, beam; /* the settings: of all of it or of its glow, and of its beam (NONE: it has none) */
    uint64_t name;
    const char* own;
    uint64_t set, lit[LEVELS][LEVELS]; /* by the glow's level, then the beam's */
} g_lamps[] = {
#define LAMP(which, name, own) {which, NONE, name, own, 0, {{0}}}
#define BEAM(beam, name, own) {WATCHER, beam, name, own, 0, {{0}}}
    LAMP(OBTRUDER, 0xF0B2142533776E33ull, "trail"),
    LAMP(OBTRUDER, 0x2D07E7A2253E58B6ull, "trail_blue"),
    LAMP(WATCHER, 0x98AE1808FD5FD61Eull, "alarm"),
    LAMP(WATCHER, 0x2689098F9FC41157ull, "alarm_flare"),
    BEAM(SEARCH_BEAM, 0x39274A2E001895B4ull, "search_a"),
    BEAM(SEARCH_BEAM, 0x8DBAED28C0B851FBull, "search_b"),
    BEAM(SEARCH_BEAM, 0x0B336ACF3B69A795ull, "alert"), /* turning from blue to purple */
    BEAM(CHASE_BEAM, 0x8E26ACBCA9056E32ull, "chase_a"),
    BEAM(CHASE_BEAM, 0x2D2588259C177426ull, "chase_b"),
    BEAM(CHASE_BEAM, 0x4D4D27CB1333B95Bull, "narrow"),
    LAMP(OBTRUDER_SHOT, 0xDC3F4662C564B1B5ull, "drone_shot"),
    LAMP(OBTRUDER_SHOT, 0x7A16F0C71AA7D873ull, "shot_red"), /* the copies of these come with the Obtruder's package */
    LAMP(OBTRUDER_SHOT, 0xC43DCFB252CF5F3Eull, "shot_charge"), /* and the Arc Thrower's, as the next one */
    LAMP(OBTRUDER_SHOT, 0xD5A4446AB1455831ull, "shot_charged"),
};
#define LAMPS ((int)(sizeof g_lamps / sizeof g_lamps[0]))

static void ApplyLamps(void)
{
    for (int i = 0; i < LAMPS; i++)
    {
        struct Lamp* lamp = &g_lamps[i];
        int level = g_on[lamp->which], beam = lamp->beam != NONE ? g_on[lamp->beam] : 0;
        uint64_t own = level + beam != 0 ? lamp->lit[level][beam] : 0;
        uint64_t want = own != 0 && g_game.here(PARTICLES, own) ? own : 0;
        if (want == lamp->set) continue;
        if (want != 0) g_game.set(PARTICLES, lamp->name, want);
        else g_game.clear(PARTICLES, lamp->name);
        lamp->set = want;
        g_hf->log(g_mod, "light %s: %s%s%s", lamp->own, want != 0 ? kLevels[level] : "the game's", want != 0 && lamp->beam != NONE ? ", its beam " : "",
                  want != 0 && lamp->beam != NONE ? kLevels[beam] : "");
    }
}

/* Which of the lights each of the two names itself: the log tells whether they are under the right setting. */
static void LogLamps(void)
{
    static const char* const kRecords[] = {"UnitComponentData", "SensorEyeComponentData", "AiEnemyComponentData", "BehaviorComponentData", "HealthComponentData",
                                           "LocomotionComponentData", "TurretComponentData", "ProjectileWeaponComponentData", "BeamWeaponComponentData",
                                           "WeaponDataComponentData", "VehicleMotionComponentData", "HiveMindComponentData", "TagComponentData"};
    static const struct { const char* label; uint64_t entity; } kEnemies[] = {{"Obtruder", OBTRUDER_ENTITY}, {"Watcher", WATCHER_ENTITY}};
    if (!Has(offsetof(HfApi, component_record))) return;
    for (int e = 0; e < 2; e++)
        for (size_t c = 0; c < sizeof kRecords / sizeof kRecords[0]; c++)
        {
            uint32_t stride = 0;
            const uint8_t* record = (const uint8_t*)g_hf->component_record(kRecords[c], kEnemies[e].entity, &stride);
            for (uint32_t at = 0; record != NULL && at + 8 <= stride; at += 4)
            {
                uint64_t value;
                memcpy(&value, record + at, sizeof value);
                for (int i = 0; i < LAMPS; i++)
                    if (value == g_lamps[i].name) g_hf->log(g_mod, "%s: names the light %s at +0x%X of its %s", kEnemies[e].label, g_lamps[i].own, at, kRecords[c]);
            }
        }
}

static void ApplySwaps(void)
{
    for (int i = 0; i < SWAPS; i++)
    {
        Swap* s = &g_swaps[i];
        uint64_t want = Target(s);
        if (want == s->set) continue;
        if (want != 0) g_game.set(s->type, s->name, want);
        else g_game.clear(s->type, s->name);
        s->set = want;
        g_hf->log(g_mod, "%016llx (%s): %s", (unsigned long long)s->name, s->hit != NULL ? s->hit : s->flash != NULL ? s->flash : s->own + sizeof OWN - 1,
                  want == 0 ? "the game's effect" : want == s->target ? "the mod's version" : s->flash != NULL ? "the yellow-white flash" : "its penetration color");
    }
}

static void Tick(HfMod* mod, float dt, void* user)
{
    (void)mod, (void)user;
    if (!g_loaded) return;
    static int looked;
    if (!looked) looked = 1, FindMods(); /* every mod has loaded by now */
    g_time += dt;
    if ((g_wait -= dt) > 0) return;
    g_wait = CHECK_EVERY;
    ReadMenu();
    if (!g_iniDone && !g_menuSeen && g_time > INI_AFTER) g_iniDone = 1, WriteIni();
    if (!FindFunctions()) return;
    Loaded();
    HeldBeam();
    ApplySwaps();
    ApplyLamps();
    ColourRows();
    OwnFlashes();
}

/* Whether each heat level of the Double-Edge Sickle names its own flash beside its shot: the flashes' colors rely on it. */
static void LogHeatLevels(void)
{
    uint32_t stride = 0;
    const uint8_t* heat = Has(offsetof(HfApi, component_record)) ? (const uint8_t*)g_hf->component_record("WeaponHeatComponentData", DOUBLE_EDGE, &stride) : NULL;
    for (int level = 0; heat != NULL && stride >= 72 && level < 3; level++)
    {
        uint32_t w[6];
        memcpy(w, heat + 24 * level, sizeof w);
        g_hf->log(g_mod, "Double-Edge Sickle heat level %d: projectile %u, %08x%08x %08x", level + 1, w[1], w[3], w[2], w[4]);
    }
}

static void Holds(HfMod* mod, const HfWeaponEvent* event, void* user)
{
    (void)mod, (void)user;
    for (size_t i = 0; i < sizeof kHolds / sizeof kHolds[0]; i++)
        if (event->resource == kHolds[i].weapon) g_shares[kHolds[i].share].second = kHolds[i].second, g_wait = 0;
    if (event->selection == 1) g_primary = event->resource;
    if (event->resource != 0) g_held = event->resource;
    g_gun = event->entity, g_gunBeam = RecordBeam(event->entity != 0 ? event->resource : 0), g_wait = 0;
}

static void Ready(HfMod* mod, HfEvent event, void* user)
{
    (void)mod, (void)user;
    if (event == HF_EVENT_ENTITIES_READY) g_entitiesReady = 1, LogHeatLevels(), LogLamps();
    if (event == HF_EVENT_GAME_LOADED) g_loaded = 1;
    if (event == HF_EVENT_PROJECTILES_READY) g_rowsReady = 1;
}

HF_MOD_EXPORT int hellforge_mod_init(const HfApi* hf, HfMod* mod)
{
    g_hf = hf, g_mod = mod;
    for (int i = 0; i < SWITCHES; i++) g_on[i] = g_default[i] = kSwitches[i].on;
    for (int i = 0; i < SWAPS; i++)
    {
        Swap* s = &g_swaps[i];
        if (s->own != NULL) s->target = hf->resource_hash(s->own);
        for (int t = 0; t < 2 * TIERS; t++)
        {
            char name[96];
            const char* reduced = t < TIERS ? "" : "_t";
            if (s->hit != NULL) snprintf(name, sizeof name, OWN "ap/hit/%s%s/%d", s->hit, reduced, LOWEST + t % TIERS);
            else if (s->flash != NULL) snprintf(name, sizeof name, OWN "flash/%s/%c", s->flash, t < TIERS ? 'g' : 't');
            else break;
            s->lit[t / TIERS][t % TIERS] = hf->resource_hash(name);
        }
    }
    for (int i = 0; i < SHARES; i++)
        for (int t = 0; t < 2 * TIERS && g_shares[i].hit != NULL; t++)
        {
            char name[96];
            snprintf(name, sizeof name, OWN "ap/hit/%s%s/%d", g_shares[i].hit, t < TIERS ? "" : "_t", LOWEST + t % TIERS);
            g_shares[i].lit[t / TIERS][t % TIERS] = hf->resource_hash(name);
        }
    for (int i = 0; i < LAMPS; i++)
        for (int n = 1; n < LEVELS * (g_lamps[i].beam != NONE ? LEVELS : 1); n++)
        {
            char name[96];
            int level = n % LEVELS, beam = n / LEVELS;
            if (g_lamps[i].beam == NONE) snprintf(name, sizeof name, OWN "lights/%s/%d", g_lamps[i].own, 100 - 25 * level);
            else snprintf(name, sizeof name, OWN "lights/%s/%d_%d", g_lamps[i].own, 100 - 25 * level, 100 - 25 * beam);
            g_lamps[i].lit[level][beam] = hf->resource_hash(name);
        }
    for (int i = 0; i < GUNS; i++)
        for (int t = 0; t < 2 * TIERS; t++)
        {
            char name[96];
            snprintf(name, sizeof name, OWN "ap/hit/%s%s/%d", g_guns[i].hit, t < TIERS ? "" : "_t", LOWEST + t % TIERS);
            g_guns[i].lit[t / TIERS][t % TIERS] = hf->resource_hash(name);
        }
    for (int i = 0; i < LOOKS; i++)
        for (int t = 0; t < 2 * TIERS; t++)
        {
            char name[96];
            snprintf(name, sizeof name, OWN "ap/%s/%c/%d", g_looks[i].name, t < TIERS ? 'g' : 't', LOWEST + t % TIERS);
            g_looks[i].own[t / TIERS][t % TIERS] = hf->resource_hash(name);
        }
    hf->log(mod, "Particle Pruner " VERSION);
    FindIni();
    g_iniDone = ReadIni();
    hf->on(mod, HF_EVENT_GAME_LOADED, Ready, NULL);
    hf->on(mod, HF_EVENT_ENTITIES_READY, Ready, NULL);
    hf->on(mod, HF_EVENT_PROJECTILES_READY, Ready, NULL);
    /* First of the hooks, so it sees the answer the Bushwhacker's own hook gives. It loads before this mod. */
    if (GetModuleHandleA("laser_bushwhacker.dll") != NULL && hf_hook_BeamTypeOf(mod, BeamTypeSeen, &g_beamTypeNext, 100) != 0)
        hf->log(mod, "the Laser Bushwhacker's second fire mode: its impacts keep the first one's color");
    if (hf_on_weapon(mod, Holds, NULL, 0) != 0) hf->log(mod, "no word of the weapon in hand: effects two weapons share take the first one's color");
    if (hf_on_game_thread(mod, Tick, NULL) != 0) hf->log(mod, "no game-thread callback: the effects stay the game's own");
    return 0;
}
