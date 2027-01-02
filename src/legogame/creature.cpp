// legogame/creature.cpp: ported from saga-pc.
#include <new>
#include "gameapi/ai/aisys/gameaiscript.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/actions/combat/hits.h"
#include "legoapi/ai/game/creature.h"
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/characters/motion/action_info.h"
#include "legoapi/characters/motion/charplatforms.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/object/gizmopickup.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/transport/gizportal.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/gizmos/transport/teleport.h"
#include "legoapi/items/objects/grabber.h"
#include "legoapi/props/objects/legoapi_signal.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/lib/camera.h"
#include "legoapi/lib/hub.h"
#include "legoapi/lib/text.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/customise.h"
#include "legoapi/menus/screens/shop.h"
#include "legoapi/misc/buffers.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/legoapi_status.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/render/core/gameliball.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/fx.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/areas.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/episodeII.h"
#include "legoapi/world/levels/episodeIII.h"
#include "legoapi/world/levels/episodeV.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/batman_gameai.h"
#include "legogame/game.h"
#include "legogame/pcbatman.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/numath_includes.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nuwin32/d3dCore.h"
#include "nu2api/nuwin32/pcapi.h"
#include <string.h>
#include "legoapi/actions/character/transform.h"
#include "legoapi/actions/movement/carrying.h"
#include "legoapi/characters/motion/camera.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include <stdlib.h>
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

extern "C" NUANG NuAtan2D(f32 dx, f32 dy);

SAGA_DEFINE_VUVEC_CONSTANTS()
const f32 g_unk0081f830 = 10.0f;
const f32 g_unk0081f834 = 0.75f;
i32 g_unk009093d0 = 2;

struct APICHARACTERMODELLIST_s {
    i16 model_id;
    u8 load;
    u8 pad03;
};

typedef struct EXTRAMODEL_s {
    i16 *required; // model that must already be loaded (may be NULL)
    i32 type;      // GameCollection variant type (when list is NULL)
    i16 *list;     // -1 terminated model ids
} EXTRAMODEL;

f32 DrawGameObjectsFarClip = 20.0f;
f32 DrawGameObjectsVehicleFarClip = 50.0f;
f32 g_unk009086ec = 2.5f;
f32 g_unk009086f0 = 15.0f;
EXTRAMODEL_s g_unk009086f4 = {0, -1};
EXTRAMODEL_s *g_unk00908700 = &g_unk009086f4;
i16 g_unk00908704 = -1;
i16 g_unk00908706 = -1;
i16 g_unk00908708 = -1;
i16 id_henchman = -1;
i16 id_buggy = -1;
i16 id_GLIDE_PACK = -1;
i16 id_radiocar = -1;
i16 id_policecar = -1;
i16 id_twoface = -1;
i16 id_harlequinn = -1;
i16 g_unk0090872c = -1;
i16 g_unk00908730 = -1;
i16 id_PENGUIN_BOMB = -1;
u16 g_unk00908738 = 0xffff;
u16 g_unk0090873c = 0xffff;
u16 g_unk00908740 = 0xffff;
u16 g_unk00908744 = 0xffff;
i16 g_unk00908748 = -1;
u16 g_unk0090874c = 0xffff;
i16 id_jackinabox = -1;
i16 id_mower = -1;
i16 id_dodgem = -1;
i16 id_gyrocopter = -1;
i16 id_clayface = -1;
extern "C" {
    i16 id_PENGUIN = -1;
    i16 id_UMBRELLA = -1;
}
i16 id_poisonivy = -1;
i16 g_unk00908770 = -1;
i16 g_unk00908774 = -1;
i16 g_unk00908778 = -1;
i16 g_unk0090877c = -1;
i16 g_unk00908780 = -1;
i16 g_unk00908784 = -1;
u16 g_unk00908788 = 0xffff;
i16 id_policeman_2 = -1;
i16 id_quigonjinn = -1;
i16 id_obiwankenobi = -1;
i16 id_princessleia = -1;
i16 id_princessleia_slave = -1;
i16 id_princessleia_Boushh = -1;
i16 id_captainantilles = -1;
i16 id_captaintarpals = -1;
i16 g_unk009087ac = -1;
i16 g_unk009087b0 = -1;
i16 g_unk009087b4 = -1;
i16 g_unk009087b8 = -1;
extern "C" {
    i16 id_BATTLEDROID = -1;
}
i16 id_battledroid_commander = -1;
i16 id_battledroid_geonosian = -1;
i16 id_battledroid_security = -1;
i16 id_Clone_Ep3 = -1;
i16 id_Clone_Ep3_Sand = -1;
extern "C" {
    i16 id_NAFFDROID1 = -1;
    i16 id_NAFFDROID2 = -1;
}
i16 id_naffdroid3 = -1;
extern "C" {
    i16 id_NAFFDROID4 = -1;
    i16 id_MOUSEDROID = -1;
    i16 id_PROBEDROID = -1;
}
i16 id_pkdroid = -1;
i16 id_snake = -1;
i16 id_bat = -1;
i16 id_womprat = -1;
extern "C" {
    i16 id_YODA = -1;
}
i16 id_YODA_GHOST = -1;
i16 id_moseisleycitizen = -1;
i16 id_cantinaaliens = -1;
i16 id_cloudcitycitizen = -1;
i16 id_geonosian = -1;
i16 id_watto = -1;
i16 g_unk00908818 = -1;
i16 g_unk0090881c = -1;
i16 id_chewbacca = -1;
i16 id_wookie = -1;
i16 id_ATST = -1;
extern "C" {
    i16 id_ATST_LOWRES = -1;
}
i16 g_unk00908830 = -1;
i16 id_destroyer = -1;
extern "C" {
    i16 id_SUPERBATTLEDROID = -1;
}
i16 id_bobafett = -1;
i16 id_4lom = -1;
i16 id_trainingremote = -1;
extern "C" {
    i16 id_ATAT = -1;
}
i16 id_service_car = -1;
i16 g_unk00908850 = -1;
extern "C" {
    i16 id_CLONEWALKER = -1;
}
i16 id_ewok = -1;
i16 id_wicket = -1;
extern "C" {
    i16 id_CATAPULT = -1;
    i16 id_BASKETCANNON = -1;
}
i16 id_bantha = -1;
i16 id_bomarrmonk = -1;
i16 id_dewback = -1;
i16 id_speeder_land = -1;
i16 id_tauntaun = -1;
i16 g_unk0090887c = -1;
i16 id_heavyrepeatingcannon = -1;
i16 id_biggun = -1;
i16 id_troopercannon = -1;
i16 id_JABBA = -1;
i16 g_unk00908890 = -1;
i16 id_ywing = -1;
i16 id_tiebomber = -1;
i16 g_unk0090889c = -1;
i16 id_tiefighterdarth = -1;
i16 g_unk009088a4 = -1;
i16 id_grabberControl = -1;
i16 id_grabberr2control = -1;
i16 id_crane = -1;
i16 id_grabber = -1;
i16 id_magnet = -1;
i16 g_unk009088c0 = -1;
i16 id_SnowMob = -1;
i16 id_snowtrooper = -1;
i16 id_deathstartrooper = -1;
i16 id_darthvader = -1;
i16 id_theemperor = -1;
i16 id_millenniumfalcon = -1;
i16 id_speederbikesnow = -1;
i16 id_Kaadu = -1;
i16 id_Gungan = -1;
i16 id_Falumpaset = -1;
extern "C" {
    i16 id_JUMBOHOMINGDROID = -1;
}
i16 id_JarJarBinks = -1;
i16 id_PadmeClawed = -1;
extern "C" {
    i16 id_ANAKINPADAWAN = -1;
}
i16 id_ObiWanKenobi_JediMaster = -1;
i16 id_shaakti = -1;
i16 id_luminara = -1;
i16 g_unk00908910 = -1;
i16 id_JangoFett = -1;
i16 id_JediStarfighter_Yellow_Ep3 = -1;
i16 id_JediStarfighter_Red_Ep3 = -1;
i16 id_Rancor = -1;
i16 id_obiwankenobi_ep3 = -1;
i16 id_anakin_jedi = -1;
extern "C" {
    i16 id_REPUBLICGUNSHIP = -1;
    i16 id_REPUBLICGUNSHIP_GREEN = -1;
}
i16 id_newrepublicgunship = -1;
i16 id_newrepublicgunship_green = -1;
i16 id_countdooku = -1;
i16 id_palpatine = -1;
i16 id_kitfisto = -1;
i16 id_r2d2 = -1;
i16 g_unk00908950 = -1;
i16 id_royalguard = -1;
i16 id_snowspeeder = -1;
i16 id_tieinterceptor = -1;
i16 id_imperialshuttle = -1;
i16 id_ugnaught = -1;
i16 id_sentrydroid = -1;
i16 id_kaminoandroid = -1;
i16 id_stormtrooper = -1;
i16 id_beachtrooper = -1;
i16 id_ImperialShuttlePilot = -1;
i16 id_imperialofficer = -1;
i16 id_grandmofftarkin = -1;
i16 id_c3po = -1;
i16 id_tc14 = -1;
i16 id_mooncar = -1;
i16 id_mapcar = -1;
i16 id_wookieflyer = -1;
i16 id_imperialspy = -1;
i16 id_greedo = -1;
i16 id_bossk = -1;
i16 id_cantinaband = -1;
i16 id_pitdroid = -1;
i16 id_TownCar = -1;
i16 id_Tractor = -1;
i16 id_fireTruck = -1;
i16 id_lifeBoat = -1;
i16 id_lamasu = -1;
i16 id_taunwe = -1;
extern "C" {
    i16 id_BUZZDROID = -1;
}
i16 id_clonearc = -1;
i16 id_naboostarfighter = -1;
i16 id_naboostarfighter_lime = -1;
i16 g_unk009089d8 = -1;
i16 id_flashspeeder = -1;
i16 id_skeleton = -1;
i16 g_unk009089e4 = -1;
i16 id_IndianaJones_Disguised = -1;
i16 g_unk009089ec = -1;
i16 g_unk009089f0 = -1;
i16 g_unk009089f4 = -1;
i16 id_youngindy = -1;
i16 g_unk009089fc = -1;
i16 g_unk00908a00 = -1;
i16 id_belloq = -1;
i16 g_unk00908a08 = -1;
i16 id_barranca = -1;
i16 g_unk00908a10 = -1;
i16 g_unk00908a14 = -1;
i16 g_unk00908a18 = -1;
u16 g_unk00908a1c = 0xffff;
u16 g_unk00908a20 = 0xffff;
i16 g_unk00908a24 = -1;
i16 g_unk00908a28 = -1;
i16 id_Desert_Masked = -1;
i16 g_unk00908a30 = -1;
i16 id_rat = -1;
i16 id_Bug = -1;
i16 g_unk00908a3c = -1;
i16 id_Thuggee_SlaveDriver = -1;
i16 g_unk00908a44 = -1;
i16 g_unk00908a48 = -1;
i16 g_unk00908a4c = -1;
i16 id_PankotAssassin = -1;
i16 id_PankotGuard = -1;
i16 id_Thuggee_Priest = -1;
i16 id_Thuggee_SlaveDriverChief = -1;
i16 id_ChatterLal = -1;
i16 g_unk00908a64 = -1;
i16 g_unk00908a68 = -1;
i16 g_unk00908a6c = -1;
i16 g_unk00908a70 = -1;
i16 g_unk00908a74 = -1;
i16 g_unk00908a78 = -1;
i16 g_unk00908a7c = 1;
i16 g_unk00908a80 = -1;
i16 g_unk00908a84 = -1;
i16 g_unk00908a88 = -1;
i16 g_unk00908a8c = -1;
i16 g_unk00908a90 = -1;
i16 g_unk00908a94 = -1;
i16 g_unk00908a98 = -1;
i16 g_unk00908a9c = -1;
i16 g_unk00908aa0 = -1;
i16 g_unk00908aa4 = -1;
extern "C" {
    i16 id_UBOATCANNON = -1;
}
i16 g_unk00908aac = -1;
i16 g_unk00908ab0 = -1;
i16 g_unk00908ab4 = -1;
i16 g_unk00908ab8 = -1;
i16 g_unk00908abc = -1;
i16 id_LaoChe = -1;
i16 id_Scarab = -1;
i16 g_unk00908ac8 = -1;
i16 id_Boss_Spider = -1;
i16 g_unk00908ad0 = -1;
i16 id_HanSolo = -1;
i16 id_transportTruck = -1;
i16 g_unk00908adc = -1;
APICHARACTERMODELLIST_s g_unk00908ae0[2] = {{-1}, {-1, 255, 255}};

extern "C" i16 ID_DEFAULTCHARACTER_B;
extern i16 id_jawa;
extern "C" i16 id_STAP;
extern "C" i16 id_STAP2;
extern "C" i16 id_R2Q5;
extern "C" i16 id_GONKDROID;

CHARFIXUP g_unk00908ae8[251] = {{"weirdo1", &g_unk00908818},
                                {"weirdo2", &g_unk0090881c},
                                {"batman", &g_unk00908708},
                                {"robin", &ID_DEFAULTCHARACTER_B},
                                {"henchman", &id_henchman},
                                {"buggy", &id_buggy},
                                {"glide_pack", &id_GLIDE_PACK},
                                {"radiocar", &id_radiocar},
                                {"policecar", &id_policecar},
                                {"twoface", &id_twoface},
                                {"harlequinn", &id_harlequinn},
                                {"catwoman", &g_unk0090872c},
                                {"whip", &g_unk00908730},
                                {"PenguinBomb", &id_PENGUIN_BOMB},
                                {"p_goon", (i16 *)&g_unk00908738},
                                {"p_goon_gun", (i16 *)&g_unk0090873c},
                                {"j_goon", (i16 *)&g_unk00908740},
                                {"j_goon_gun", (i16 *)&g_unk00908744},
                                {"r_goon", &g_unk00908748},
                                {"r_goon_gun", (i16 *)&g_unk0090874c},
                                {"jackinabox", &id_jackinabox},
                                {"mower", &id_mower},
                                {"dodgem", &id_dodgem},
                                {"gyrocopter", &id_gyrocopter},
                                {"clayface", &id_clayface},
                                {"penguin", &id_PENGUIN},
                                {"umbrella", &id_UMBRELLA},
                                {"poisonivy", &id_poisonivy},
                                {"batbike", &g_unk00908770},
                                {"batcar", &g_unk00908774},
                                {"RiddlerVan", &g_unk00908778},
                                {"MrFreeze", &g_unk0090877c},
                                {"policeChopper", &g_unk00908780},
                                {"factoryCannon", &g_unk00908784},
                                {"policeman_1", (i16 *)&g_unk00908788},
                                {"policeman_2", &id_policeman_2},
                                {"indianajones", &g_unk009089e4},
                                {"IndianaJones_Disguised", &id_IndianaJones_Disguised},
                                {"IndianaJones_EnemyArmy", &g_unk009089ec},
                                {"indianajones_Kali", &g_unk009089f0},
                                {"indianajones_dj", &g_unk009089f4},
                                {"youngindy", &id_youngindy},
                                {"satipo", &g_unk009089fc},
                                {"chuck", &g_unk00908a00},
                                {"belloq", &id_belloq},
                                {"hovitostribesman", &g_unk00908a08},
                                {"barranca", &id_barranca},
                                {"crocodile", &g_unk00908a10},
                                {"indyspider", &g_unk00908a14},
                                {"indysnake", &g_unk00908a18},
                                {"sherpa_brawler", (i16 *)&g_unk00908a1c},
                                {"EnemyGoon_Cairo", (i16 *)&g_unk00908a20},
                                {"EnemySoldier_Desert", &g_unk00908a24},
                                {"EnemyOfficer_Desert", &g_unk00908a28},
                                {"Desert_Masked", &id_Desert_Masked},
                                {"Monkey", &g_unk00908a30},
                                {"rat", &id_rat},
                                {"Bug", &id_Bug},
                                {"thuggee", &g_unk00908a3c},
                                {"Thuggee_SlaveDriver", &id_Thuggee_SlaveDriver},
                                {"minekart", &g_unk00908a44},
                                {"willie_singer", &g_unk00908a48},
                                {"Willie_Sacrificial", &g_unk00908a4c},
                                {"PankotAssassin", &id_PankotAssassin},
                                {"PankotGuard", &id_PankotGuard},
                                {"Thuggee_Priest", &id_Thuggee_Priest},
                                {"Thuggee_SlaveDriverChief", &id_Thuggee_SlaveDriverChief},
                                {"ChatterLal", &id_ChatterLal},
                                {"elephant", &g_unk00908a64},
                                {"llama", &g_unk00908a68},
                                {"camel", &g_unk00908a6c},
                                {"horse", &g_unk00908a70},
                                {"raft", &g_unk00908a74},
                                {"flyingwing", &g_unk00908a78},
                                {"ShortRound", &g_unk00908a7c},
                                {"Forklift", &g_unk00908a80},
                                {"motorbike", &g_unk00908a8c},
                                {"Rickshaw", &g_unk00908a84},
                                {"bicycle", &g_unk00908a88},
                                {"ThuggeeStatue", &g_unk00908a90},
                                {"tank", &g_unk00908a94},
                                {"tankmkii", &g_unk00908a98},
                                {"ColonelVogel_Tank", &id_UBOATCANNON},
                                {"uBoatCannon", &g_unk00908a9c},
                                {"spdBoatVenice", &g_unk00908aa0},
                                {"dancinggirl_a", &g_unk00908aa4},
                                {"Boss_Snake", &g_unk00908ac8},
                                {"Librarian", &g_unk00908aac},
                                {"Grail_Knight", &g_unk00908ab0},
                                {"student_male", &g_unk00908ab4},
                                {"student_female", &g_unk00908ab8},
                                {"Prof_HenryJones", &g_unk00908abc},
                                {"LaoChe", &id_LaoChe},
                                {"Scarab", &id_Scarab},
                                {"Boss_Snake", &g_unk00908ac8},
                                {"Boss_Spider", &id_Boss_Spider},
                                {"enemySpdBoat", &g_unk00908ad0},
                                {"Elephant", &g_unk00908a64},
                                {"HanSolo", &id_HanSolo},
                                {"transportTruck", &id_transportTruck},
                                {"gondola", &g_unk00908adc},
                                {"quigonjinn", &id_quigonjinn},
                                {"obiwankenobi", &id_obiwankenobi},
                                {"princessleia", &id_princessleia},
                                {"princessleia_slave", &id_princessleia_slave},
                                {"princessleia_Boushh", &id_princessleia_Boushh},
                                {"captainantilles", &id_captainantilles},
                                {"captaintarpals", &id_captaintarpals},
                                {"imperialguard", &g_unk009087ac},
                                {"bodyguard", &g_unk009087b0},
                                {"darthmaul", &g_unk009087b4},
                                {"gamorreanguard", &g_unk009087b8},
                                {"battledroid", &id_BATTLEDROID},
                                {"battledroid_commander", &id_battledroid_commander},
                                {"battledroid_geonosian", &id_battledroid_geonosian},
                                {"battledroid_security", &id_battledroid_security},
                                {"Clone_Ep3", &id_Clone_Ep3},
                                {"Clone_Ep3_Sand", &id_Clone_Ep3_Sand},
                                {"naffdroid1", &id_NAFFDROID1},
                                {"naffdroid2", &id_NAFFDROID2},
                                {"naffdroid3", &id_naffdroid3},
                                {"naffdroid4", &id_NAFFDROID4},
                                {"mousedroid", &id_MOUSEDROID},
                                {"probedroid", &id_PROBEDROID},
                                {"pkdroid", &id_pkdroid},
                                {"snake", &id_snake},
                                {"bat", &id_bat},
                                {"womprat", &id_womprat},
                                {"yoda", &id_YODA},
                                {"yoda_ghost", &id_YODA_GHOST},
                                {"moseisleycitizen", &id_moseisleycitizen},
                                {"cantinaaliens", &id_cantinaaliens},
                                {"cloudcitycitizen", &id_cloudcitycitizen},
                                {"geonosian", &id_geonosian},
                                {"watto", &id_watto},
                                {"weirdo1", &g_unk00908818},
                                {"weirdo2", &g_unk0090881c},
                                {"chewbacca", &id_chewbacca},
                                {"wookie", &id_wookie},
                                {"atst", &id_ATST},
                                {"atst_lowres", &id_ATST_LOWRES},
                                {"barman", &g_unk00908830},
                                {"destroyer", &id_destroyer},
                                {"superbattledroid", &id_SUPERBATTLEDROID},
                                {"bobafett", &id_bobafett},
                                {"4lom", &id_4lom},
                                {"trainingremote", &id_trainingremote},
                                {"atat", &id_ATAT},
                                {"service_car", &id_service_car},
                                {"dragbomb", &g_unk00908850},
                                {"clonewalker", &id_CLONEWALKER},
                                {"ewok", &id_ewok},
                                {"wicket", &id_wicket},
                                {"catapult", &id_CATAPULT},
                                {"basketcannon", &id_BASKETCANNON},
                                {"bantha", &id_bantha},
                                {"bomarrmonk", &id_bomarrmonk},
                                {"dewback", &id_dewback},
                                {"speeder_land", &id_speeder_land},
                                {"tauntaun", &id_tauntaun},
                                {"speederbike", &g_unk0090887c},
                                {"heavyrepeatingcannon", &id_heavyrepeatingcannon},
                                {"biggun", &id_biggun},
                                {"troopercannon", &id_troopercannon},
                                {"jabba", &id_JABBA},
                                {"slave1", &g_unk00908890},
                                {"ywing", &id_ywing},
                                {"tiebomber", &id_tiebomber},
                                {"grievous", &g_unk0090889c},
                                {"tiefighterdarth", &id_tiefighterdarth},
                                {"tiefighter", &g_unk009088a4},
                                {"grabberControl", &id_grabberControl},
                                {"grabberr2control", &id_grabberr2control},
                                {"crane", &id_crane},
                                {"grabber", &id_grabber},
                                {"magnet", &id_magnet},
                                {"jawa", &id_jawa},
                                {"lukeskywalker_dagobah", &g_unk009088c0},
                                {"SnowMob", &id_SnowMob},
                                {"snowtrooper", &id_snowtrooper},
                                {"deathstartrooper", &id_deathstartrooper},
                                {"darthvader", &id_darthvader},
                                {"theemperor", &id_theemperor},
                                {"millenniumfalcon", &id_millenniumfalcon},
                                {"speederbikesnow", &id_speederbikesnow},
                                {"Kaadu", &id_Kaadu},
                                {"Gungan", &id_Gungan},
                                {"Falumpaset", &id_Falumpaset},
                                {"Stap", &id_STAP},
                                {"Stap2", &id_STAP2},
                                {"jumbohomingdroid", &id_JUMBOHOMINGDROID},
                                {"JarJarBinks", &id_JarJarBinks},
                                {"PadmeClawed", &id_PadmeClawed},
                                {"Anakin_padawan", &id_ANAKINPADAWAN},
                                {"ObiWanKenobi_JediMaster", &id_ObiWanKenobi_JediMaster},
                                {"shaakti", &id_shaakti},
                                {"luminara", &id_luminara},
                                {"bob", &g_unk00908910},
                                {"JangoFett", &id_JangoFett},
                                {"JediStarfighter_Yellow_Ep3", &id_JediStarfighter_Yellow_Ep3},
                                {"JediStarfighter_Red_Ep3", &id_JediStarfighter_Red_Ep3},
                                {"Rancor", &id_Rancor},
                                {"obiwankenobi_ep3", &id_obiwankenobi_ep3},
                                {"anakin_jedi", &id_anakin_jedi},
                                {"republicgunship", &id_REPUBLICGUNSHIP},
                                {"republicgunship_green", &id_REPUBLICGUNSHIP_GREEN},
                                {"newrepublicgunship", &id_newrepublicgunship},
                                {"newrepublicgunship_green", &id_newrepublicgunship_green},
                                {"countdooku", &id_countdooku},
                                {"palpatine", &id_palpatine},
                                {"kitfisto", &id_kitfisto},
                                {"r2d2", &id_r2d2},
                                {"r2q5", &id_R2Q5},
                                {"xwing", &g_unk00908950},
                                {"royalguard", &id_royalguard},
                                {"snowspeeder", &id_snowspeeder},
                                {"tieinterceptor", &id_tieinterceptor},
                                {"imperialshuttle", &id_imperialshuttle},
                                {"ugnaught", &id_ugnaught},
                                {"sentrydroid", &id_sentrydroid},
                                {"kaminoandroid", &id_kaminoandroid},
                                {"stormtrooper", &id_stormtrooper},
                                {"beachtrooper", &id_beachtrooper},
                                {"ImperialShuttlePilot", &id_ImperialShuttlePilot},
                                {"imperialofficer", &id_imperialofficer},
                                {"grandmofftarkin", &id_grandmofftarkin},
                                {"gonkdroid", &id_GONKDROID},
                                {"c3po", &id_c3po},
                                {"tc14", &id_tc14},
                                {"mooncar", &id_mooncar},
                                {"mapcar", &id_mapcar},
                                {"wookieflyer", &id_wookieflyer},
                                {"imperialspy", &id_imperialspy},
                                {"greedo", &id_greedo},
                                {"bossk", &id_bossk},
                                {"cantinaband", &id_cantinaband},
                                {"pitdroid", &id_pitdroid},
                                {"TownCar", &id_TownCar},
                                {"Tractor", &id_Tractor},
                                {"fireTruck", &id_fireTruck},
                                {"lifeBoat", &id_lifeBoat},
                                {"lamasu", &id_lamasu},
                                {"taunwe", &id_taunwe},
                                {"buzzdroid", &id_BUZZDROID},
                                {"clonearc", &id_clonearc},
                                {"naboostarfighter", &id_naboostarfighter},
                                {"naboostarfighter_lime", &id_naboostarfighter_lime},
                                {"hansolo_indy", &g_unk009089d8},
                                {"flashspeeder", &id_flashspeeder},
                                {"skeleton", &id_skeleton},
                                {0}};
f32 g_unk009092c0 = 0.05f;
i32 g_unk009092c4 = 1638;
i32 g_unk009092c8 = 1638;
f32 g_unk009092cc = 0.01f;
f32 g_unk009092d0 = 10.0f;
f32 g_unk009092d4 = 10.0f;
f32 g_unk009092d8 = 4.0f;
f32 g_unk009092dc = 16384.0f;
i32 g_unk009092e0 = 1;
i32 g_unk009092e4 = 1;
i32 g_unk009092e8[3] = {42323, -6498, -19942};
nuvec_s g_unk009092f4 = {0.0295f, -0.0215f, -0.0548f};

i32 g_unk00909304 = 1;
i32 g_unk00909308 = -1;
f32 g_unk0090930c = 0.1f;
u8 g_unk0090973c[4] = {2, 4, 6};
u8 g_unk00909740[4] = {1, 3, 5};
u8 g_unk00909744[4] = {8, 9, 10};

f32 Unk_InlineUser_0041a240(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_0041a260(i32 angle) {
    return NuSinApprox(angle);
}

// from lb1 batman/unk_0041d1c0.cpp
static void MtxSetRotationXY_lb1x0041d2c0(NUMTX *m, i32 x, i32 y) {
    i32 a[3];
    a[0] = x;
    a[1] = y;
    NuMtxSetRotationXYVU0(m, (struct NUANGVEC *)a);
}

void Unk_InlineUser_0041a340(NUMTX *m, i32 x, i32 y) {
    MtxSetRotationXY_lb1x0041d2c0(m, x, y);
}

f32 Unk_InlineUser_0041a320(i32 angle) {
    return NuCosApprox(angle);
}

void Unk_InlineUser_0041a370(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

void Unk_InlineUser_0041a440(f32 *m, i32 a) {
    NuMtxSetRotationYInline(m, a);
}

void Unk_InlineUser_0041a3c0(f32 *dst, f32 *src) {
    NuMtxCopyInline(dst, src);
}

typedef struct SPECIAL_LAYER_s {
    i16 *character_id;
    const char *name;
    u32 mask;
} SPECIAL_LAYER;

struct GameObject_s {
    u8 pad0[0x8 - 0x0];
    f32 anim_time;
    u8 padc[0x40 - 0xc];
    i16 previous_animation; // 0x40
    i16 requested_anim;     // 0x42
    u8 pad44[0x50 - 0x44];
    struct CHARACTERMODEL_s *p50;
    struct Unk_GameObject54 *p54;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s previous_velocity;
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s v98;
    u8 pada4[0x19c - 0xa4];
    nuvec_s lower_position;
    u8 pad1a8[0x1f8 - 0x1a8];

    union {
        u32 flags1f8;

        struct {
            u32 : 10;
            u32 creature : 1;
        };
    };

    union {
        struct {
            u8 b1fc;
            u8 pad1fd[0x218 - 0x1fd];
        };

        struct {
            u32 : 7;
            u32 player_active : 1;
            u32 ai_override_control : 1;
            u32 : 7;
            u32 b1fc_16 : 1;
        };
    };

    f32 previous_floor_height;
    f32 f21c;
    f32 water_height;
    f32 f224;
    u8 pad228[0x244 - 0x228];
    u16 pitch_angle;
    u16 movement_angle;
    u8 pad248[0x24c - 0x248];
    char b24c;
    i8 ground_flags;
    u8 previous_ground_flags;
    i8 ground_layer;
    i8 b250;
    i8 surface;
    u8 pad252[0x254 - 0x252];
    u8 b254;
    u8 pad255[0x257 - 0x255];
    char b257;
    u8 pad258[0x280 - 0x258];
    f32 idle_total_time;     // 0x280
    f32 idle_time;           // 0x284
    f32 idle_end_time;       // 0x288
    i16 idle_animation;      // 0x28c
    i16 last_idle_animation; // 0x28e
    u32 u290;
    u8 pad294[0x3a4 - 0x294];
    nuvec_s movement_position;
    u8 pad3b0[0x3b4 - 0x3b0];
    i16 s3b4;
    i16 s3b6;
    i16 s3b8;
    u8 pad3ba[0x3cc - 0x3ba];
    u8 b3cc;
    u8 b3cd;
    u8 pad3ce[0x3cf - 0x3ce];
    u8 goal_speed_mode;
    u8 control_rotational;
    u8 pad3d1[0x3e8 - 0x3d1];
    struct AIPATH_s *path;
    u8 pad3ec[0x418 - 0x3ec];
    struct AIPATHNODE_s *path_target;
    u8 pad41c[0x424 - 0x41c];
    void *p424;
    void *p428;
    u8 pad42c[0x47c - 0x42c];
    struct nuvec_s *look_target;
    u32 : 3;
    u32 ai_following_formation : 1;
    u32 : 1;
    u32 b480_5 : 1;
    u32 b480_6 : 1;
    u32 : 2;
    u32 b480_9 : 1;
    u32 : 8;
    u32 zero_acceleration : 1;
    u32 ai_intermediate_target : 1;
    u8 pad484[0x490 - 0x484];
    u32 u490;
    u8 pad494[0x958 - 0x494];
    nuvec_s launch_origin;
    u8 pad964[0x980 - 0x964];
    f32 context_timer;
    u8 pad984[0x988 - 0x984];
    f32 context_scale; // 0x988
    u8 pad98c[0x9a8 - 0x98c];
    void *context_object;
    u8 pad9ac[0x9b6 - 0x9ac];
    u16 start_angle;
    u8 pad9b8[0x9ba - 0x9b8];
    i16 context_animation;
    i16 context_model; // 0x9bc
    u8 pad9be[0x9c4 - 0x9be];
    u8 context_locator; // 0x9c4
    char character_context;
    u8 b9c6;
    u8 pad9c7[0x9d5 - 0x9c7];
    u8 : 1;
    u8 tag_disabled : 1;
    u8 pad9d6[0xb00 - 0x9d6];
    nulisthdr_s items;
    u8 padb08[0xb14 - 0xb08];
    nuvec_s hand_position;
    u8 padb20[0xb80 - 0xb20];
    numtx_s locator_matrices[20];
    u8 pad1080[0x1108 - 0x1080];
    nuvec_s v1108;
    struct GAMEPAD_s *p1114;
    u8 pad1118[0x112c - 0x1118];
    struct SUIT_s *p112c;
    void *p1130;
    u8 pad1134[0x1138 - 0x1134];
    void *p1138;
    u8 pad113c[0x1198 - 0x113c];
    f32 f1198;
    f32 f119c;
    u8 pad11a0[0x11a4 - 0x11a0];
    f32 weapon_scale; // 0x11a4
    u8 pad11a8[0x11b0 - 0x11a8];
    f32 delayed_turn_timer;
    f32 f11b4;
    u8 pad11b8[0x11bc - 0x11b8];
    f32 f11bc;
    u8 pad11c0[0x121c - 0x11c0];
    f32 thrust_effect_scale;
    f32 f1220;
    f32 f1224;
    u8 pad1228[0x122c - 0x1228];
    f32 f122c;
    u8 pad1230[0x1240 - 0x1230];
    f32 f1240;
    u8 pad1244[0x1268 - 0x1244];
    NuDynamicLight *lights[2]; // 0x1268
    u8 pad1270[0x1280 - 0x1270];
    u16 movement_lean_angle;
    u8 pad1282[0x1288 - 0x1282];
    u32 flags1288;
    u32 flags1310;
    u8 thrust_noise[4];
    u8 pad1294[0x1299 - 0x1294];
    u8 weapon_state; // 0x1299
    u8 pad129a[0x129d - 0x129a];
    u8 shield_hitpoints;
    u8 shield_state;
    u8 pad129f[0x12a8 - 0x129f];
    u8 raw_surface_id;
    i8 b12a9;
    u8 pad12aa[0x12b0 - 0x12aa];
    f32 f12b0;
    u8 pad12b4[0x12e4 - 0x12b4];
    SPLINEPOS_s movement_spline_position;
    nuvec_s movement_spline_offset;
    f32 movement_spline_lateral_speed;
    u8 pad1314[0x132c - 0x1314];
    struct nuvec_s *context_target_position;
    u8 pad1330[0x1354 - 0x1330];
    f32 run_speed_override;
    f32 walk_speed_override;
    u8 pad135c[0x1370 - 0x135c];
    u32 : 27;
    u32 catch_up_forbidden : 1;

    union {
        u32 flags1374;

        struct {
            u32 : 6;
            u32 dont_move : 1;
            u32 : 5;
            u32 catch_up : 1;
            u32 : 10;
            u32 b1410_25 : 1;
        };

        struct {
            u32 : 16;
            u32 b1374_16 : 1;
        };
    };

    union {
        u32 flags1378;

        struct {
            u32 : 26;
            u32 b1378_26 : 1;
        };
    };

    u32 can_move_when_deactivated : 1;
    u32 u1380;
    u8 pad1384[0x138c - 0x1384];
    u32 u138c;
    u8 pad1390[0x139c - 0x1390];
    f32 offscreen_time;
    u8 pad13a0[0x13b0 - 0x13a0];
    nuvec_s surface_normal;
    u8 pad13bc[0x14ac - 0x13bc];
    f32 f14ac;
    f32 flicker_time;
    u8 pad14b4[0x14dc - 0x14b4];
    void *p14dc;
    u8 pad14e0[0x14e8 - 0x14e0];
    u32 u14e8;
    u8 pad14ec[0x14f8 - 0x14ec];
    i16 terrain_contact_mask;
    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u8 pad1508[0x150c - 0x1508];
    i16 character_id; // 0x150c
    u8 pad150e[0x1514 - 0x150e];
    i16 s1514;
    i16 excluded_platform_id;
    u8 pad1518[0x151e - 0x1518];
    u8 b151e;
    u8 reflection_enabled;
    u8 pad1520[0x1522 - 0x1520];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x152a - 0x1524];
    u8 b152a;
    u8 b152b;
    u8 b152c;
    u8 pad152d[0x1530 - 0x152d];
    struct AIPATHCNXHELPER_s *path_helper;
    f32 f1534;
    u8 pad1538[0x1598 - 0x1538];
    i16 idle_anim;       // 0x1598
    i16 tiptoe_anim;     // 0x159a
    i16 walk_anim;       // 0x159c
    i16 run_anim;        // 0x159e
    i16 in_anim;         // 0x15a0
    i16 out_anim;        // 0x15a2
    i16 shoot_anim;      // 0x15a4
    i16 shootback_anim;  // 0x15a6
    i16 shootleft_anim;  // 0x15a8
    i16 shootright_anim; // 0x15aa
    i16 jump_anim;       // 0x15ac
    i16 land_anim;       // 0x15ae
};

template <class T> static inline T &At(void *base, int off) {
    return *(T *)((char *)base + off);
}

void Unk_InlineUser_0041a500(f32 *m, i32 a) {
    NuMtxRotateXInline(m, a);
}

void Unk_InlineUser_0041a600(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

void Unk_InlineUser_0041a700(f32 *m, i32 a) {
    NuMtxRotateZInline(m, a);
}

// from lb1 legogame/unk_0041d1c0.cpp
i32 Unk0041a800(void) {
    return (*(i32 *)&characterbuffer_end) - (*(i32 *)&characterbuffer_base);
}

struct CHARACTERANIM_s;

struct CharacterData_0041a810 {
    i32 name_id;                 // 0x00
    u32 model_flags;             // 0x04
    char *dir;                   // 0x08
    char *file;                  // 0x0c
    CHARACTERANIM_s *animations; // 0x10
    i16 animation_count;         // 0x14
    i16 icon_model;              // 0x16
    void *move_fn;               // 0x18
    void *animate_fn;            // 0x1c
    void *post_animate_fn;       // 0x20
    void *game_character;        // 0x24
    void *effects;               // 0x28
    f32 scaled_radius;           // 0x2c
    f32 collision_radius;        // 0x30
    f32 bottom;                  // 0x34
    f32 top;                     // 0x38
    f32 model_scale;             // 0x3c
    u32 ai_path_capabilities;    // 0x40
    u32 extra_flags;             // 0x44
};

struct GameCharacter_0041a810 {
    void *f000;
    struct CHARLAYER_s *layers;
    char *layer_lookup;
    i32 f00c[2];
    u32 icon_special[3];
    f32 f020[4];
    i32 f030;
    i32 f034[6];
    f32 f04c[4];
    i32 f05c[4];
    u32 f06c;
    i32 f070[2];
    f32 f078[4];
    i32 f088[4];
    u32 f098;
    i32 f09c;
    u8 pada0[0xd0 - 0xa0];
    i32 f11c;
    f32 f0d4[3];
    f32 f12c[4];
    u32 flags13c;
    u32 abilities;
    u32 flags144;
    i32 f0fc;
    u32 flags_lo : 13;
    u32 floating : 1;
    u32 flying : 1;
    u32 flags_hi : 17;
    i32 f104;
    i32 f108[5];
    f32 f11c_[10];
    i32 f144;
    i16 f148[34];
    i16 f18c;
    i16 f18e;
    i8 f190[4];
    i16 f224;
    i16 f196;
    i8 f198[3];
    u8 pad19b[0x1a0 - 0x19b];
    i8 movement_type;
    i8 f22c[4];
    u8 pad1a5[0x1bc - 0x1a5];
    i32 f1bc;
    u8 f1c0[4];
    u16 f1c4;
    u16 f1c6;
    u8 pad1c8[0x1cb - 0x1c8];
    u8 layer_count;
};

extern GameCharacter_0041a810 g_unk00937080;
extern i16 tUNKNOWN;
i32 CharIDFromName(char *name);

// from lb1 batman/unk_0041d1c0.cpp
extern "C" void FixUpCharacters(CHARFIXUP *fixup) {
    i32 i;

    for (i = 0; i < CHARCOUNT; i++) {
        ((GameCharacter_0041a810 *)GCDataList)[i] = g_unk00937080;
        if (((CharacterData_0041a810 *)CDataList)[i].name_id == -1) {
            ((CharacterData_0041a810 *)CDataList)[i].name_id = tUNKNOWN;
        }
        if (((CharacterData_0041a810 *)CDataList)[i].move_fn == NULL) {
            ((CharacterData_0041a810 *)CDataList)[i].move_fn = (void *)Move_CHARACTER;
        }
        if (((CharacterData_0041a810 *)CDataList)[i].animate_fn == NULL) {
            ((CharacterData_0041a810 *)CDataList)[i].animate_fn = (void *)Animate_CHARACTER;
        }
    }

    if (fixup != NULL) {
        while (fixup->name != NULL) {
            if (fixup->id != NULL) {
                *fixup->id = (i16)CharIDFromName(fixup->name);
            }
            fixup++;
        }
    }
}

void Move_JEDI(GameObject_s *);
void Move_DROIDGENERIC(GameObject_s *);
void Move_CANNON(GameObject_s *);
void Move_VEHICLE(GameObject_s *);
void Move_BEAST(GameObject_s *);
void Move_CRITTER(GameObject_s *);
void Move_BARMAN(GameObject_s *);
void SetMoveAndAnimateFunctions(u32 a, u32 b, u32 c, u32 d, i32 type, void *move, void *animate, void *postanimate);
void Animate_SpecialHalf(GameObject_s *);
void FUN_004dc100(GameObject_s *);
void FUN_004ceb10(GameObject_s *);
extern "C" i16 id_BARMAN;
extern i16 g_unk00908a44;

// from lb1 batman/unk_0041d1c0.cpp
void ExtraCharacterFixUpAfterConfig(void) {
    SetMoveAndAnimateFunctions(8, 8, 0, 0, -1, (void *)Move_JEDI, (void *)Animate_JEDI, NULL);
    SetMoveAndAnimateFunctions(0x30, 0x30, 0, 0, -1, (void *)Move_DROIDGENERIC, (void *)Animate_PROTOCOL, NULL);
    SetMoveAndAnimateFunctions(0x50, 0x50, 0, 0, -1, (void *)Move_DROIDGENERIC, (void *)Animate_ASTROMECH, (void *)PostAnimate_ASTROMECH);
    SetMoveAndAnimateFunctions(0, 0, 0x800, 0x800, -1, (void *)Move_CANNON, (void *)Animate_CANNON, NULL);
    SetMoveAndAnimateFunctions(0x2000, 0x2000, 0, 0, -1, (void *)Move_VEHICLE, (void *)Animate_VEHICLE, NULL);
    SetMoveAndAnimateFunctions(0x40000000, 0x40000000, 0, 0, -1, (void *)Move_BEAST, (void *)Animate_BEAST, NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 0x12, (void *)Move_CRITTER, (void *)Animate_CRITTER, NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 0x12, (void *)Move_CRITTER, (void *)Animate_CRITTER, NULL);
    if (id_BARMAN != -1) {
        ((CharacterData_0041a810 *)CDataList)[id_BARMAN].move_fn = (void *)Move_BARMAN;
        ((CharacterData_0041a810 *)CDataList)[id_BARMAN].animate_fn = (void *)Animate_SpecialHalf;
    }
    if (g_unk00908a44 != -1) {
        ((CharacterData_0041a810 *)CDataList)[g_unk00908a44].move_fn = (void *)FUN_004dc100;
        ((CharacterData_0041a810 *)CDataList)[g_unk00908a44].animate_fn = (void *)FUN_004ceb10;
    }
}

struct Unk00609630;

class NuDynamicLight {
  public:
    static void destroy(NuDynamicLight *light);
};
struct CHARACTER_SHADOW_PACKET;
void Player_ResetContexts(GameObject_s *object);
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet);
void Unk00609630_Init(Unk00609630 *p);

struct Pad_0041aac0 {
    u8 pad0[0x4];
    i32 i04;
    i32 i08;
    i32 i0c;
    i32 i10;
    i32 i14;
    i32 i18;
    i32 i1c;
    i32 i20;
    u8 pad24[0x40 - 0x24];
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
    u8 pad50[0x54 - 0x50];
    void *operator_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 runtime_flags; // 0x5a
};

// from lb1 batman/unk_0041d1c0.cpp
// ResetPlayerPacket (the original's character argument is unused).
void FUN_0041aac0(GameObject_s *obj, void *unused) {
    i32 i;
    At<u8>(obj, 0x9d5) &= 0xfe;
    At<f32>(obj, 0x118c) = 0.0f;
    obj->delayed_turn_timer = 0.0f;
    obj->movement_lean_angle = 0;
    At<i16>(obj, 0x1282) = 0;
    At<i16>(obj, 0x1284) = 0;
    Player_ResetContexts(obj);
    At<Pad_0041aac0 *>(obj, 0x1114)->i04 = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i08 = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i0c = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i10 = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i14 = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i18 = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i1c = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->i20 = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->f40 = 0.0f;
    At<Pad_0041aac0 *>(obj, 0x1114)->f44 = 0.0f;
    At<Pad_0041aac0 *>(obj, 0x1114)->f48 = 0.0f;
    At<Pad_0041aac0 *>(obj, 0x1114)->f4c = 0.0f;
    At<Pad_0041aac0 *>(obj, 0x1114)->runtime_flags &= (u16)~2;
    At<Pad_0041aac0 *>(obj, 0x1114)->runtime_flags &= (u16)~4;
    At<Pad_0041aac0 *>(obj, 0x1114)->runtime_flags &= (u16)~0x10;
    obj->flags1288 &= ~0x400u;
    At<void *>(obj, 0x1188) = 0;
    At<Pad_0041aac0 *>(obj, 0x1114)->operator_data = NULL;
    CharShadows_Reset(&At<CHARACTER_SHADOW_PACKET>(obj, 0x8c8));
    for (i = 0; i < 8; ++i) {
        (&At<i32>(obj, 0x1148))[i] = 0;
    }
    At<f32>(obj, 0x11e4) = 0.0f;
    At<f32>(obj, 0x11ec) = 0.0f;
    Unk00609630_Init(&At<Unk00609630>(obj, 0xb40));
    At<f32>(obj, 0x11f0) = 2000000.0f;
    obj->flags1288 &= ~1u;
    At<f32>(obj, 0x1250) = 0.0f;
    At<i16>(obj, 0xb68) = -1;
    At<f32>(obj, 0x1200) = 0.0f;
    At<i16>(obj, 0x1278) = -1;
    At<i16>(obj, 0x127a) = qrand() < 0x8000 ? 0x26 : 0x4f;
    obj->thrust_effect_scale = 0.0f;
    for (i = 0; i < 4; ++i) {
        obj->thrust_noise[i] = (u8)(qrand() >> 8);
    }
    obj->flags1310 &= 0xffffcffdu;
    At<f32>(obj, 0x1220) = 0.0f;
    At<f32>(obj, 0x1224) = 0.0f;
    At<i8>(obj, 0x12a9) = -1;
    At<f32>(obj, 0x122c) = 0.0f;
    At<i32>(obj, 0x1138) = 0;
    At<nuvec_s>(obj, 0x1108) = v010;
    At<f32>(obj, 0x11bc) = 0.0f;
    At<f32>(obj, 0x11b4) = 0.0f;
    obj->flags1310 &= 0xff9fffffu;
    At<f32>(obj, 0x12b0) = 0.0f;
    At<f32>(obj, 0x1240) = 0.0f;
    for (i = 0; i < 2; ++i) {
        if ((&At<NuDynamicLight *>(obj, 0x1268))[i] != NULL) {
            NuDynamicLight::destroy((&At<NuDynamicLight *>(obj, 0x1268))[i]);
            (&At<NuDynamicLight *>(obj, 0x1268))[i] = NULL;
        }
    }
}

// from lb1 legogame/unk_005be5b0.cpp
void SetFlicker(GameObject_s *object, float duration) {
    object->flicker_time = duration;
    object->flags1310 &= ~0x1c0000;
}

// from lb1 batman/unk_0041d1c0.cpp
extern "C" void ResetPlayerAI(struct gameobject_s *obj_) {
    struct GameObject_s *obj = (struct GameObject_s *)obj_;
    obj->f1534 = 0.0f;
    obj->b480_5 = 0;
    obj->b480_6 = 0;
    obj->b1410_25 = 0;
    obj->b480_9 = 0;
    obj->p424 = NULL;
    obj->p428 = NULL;
    obj->path_target = 0;
    obj->b152a = 0;
    obj->b152b = 0;
    obj->path_helper = 0;
    obj->b152c = 0;
    obj->s3b6 = -1;
    obj->s3b8 = -1;
    memset(&obj->u1380, 0, 12);
    obj->u490 = 0;
    obj->u138c = 0;
    memset(&obj->path, 0, 0x1c);
    obj->b3cd = 0;
    obj->s3b4 = -1;
    obj->b3cc = 0xff;
    AISysGetCharacterPathPos(WORLD->ai_sys, (struct APIOBJECT *)obj, (struct AIPACKET *)&obj->u290, 0xff, 1);
}

void DeactivateGameObject(GAMEOBJECT *object) {
    if (object == NULL) {
        return;
    }
    if (object->player.rider != NULL) {
        if ((object->flags_1f8 & 0x4000) != 0) {
            ReleaseTakeOver(object, 1);
        } else {
            KillGameObject(object->player.rider, KILL_REASON_REMOVED, 0);
        }
    }
    object->flags_1fc_word &= ~APIOBJECT_FLAG_CHARACTER;
    if (object->ai_packet.creature_index != AIPACKET_NO_CREATURE &&
        AIScriptSetBaseScriptStateByName(&object->ai_packet.script_processor, "InActive") != 0) {
        object->ai_packet.reset_mode = AIPACKET_RESET_INACTIVE;
        WORLD->ai_sys->creatures[object->ai_packet.creature_index].activation_type = 2;
    } else {
        object->ai_packet.reset_mode = AIPACKET_RESET_DISABLED;
    }
}

void DeactivateCharacter(char *name) {
    struct gameobject_s *object;
    if (Mission_Active(NULL) != NULL || name == NULL) {
        return;
    }
    object = GetNamedGameObject(WORLD->ai_sys, name);
    if (object != NULL && (FreePlay == 0 || object->creature)) {
        DeactivateGameObject(object);
    }
}

void SetGameObjectCharacterData(GAMEOBJECT *object) {
    CHARACTERDATA *data = object->character_data;
    object->origin_scale = data->model_scale;
    object->collision_radius_unscaled = data->collision_radius;
    object->character_bottom = data->bottom;
    object->character_top = data->top;
    ScaleGameObject(object);
}

struct CHARACTERMODEL_s;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    f32 thrust_draw_scale;     // 0xe0
    u8 pade4[0xf0 - 0xe4];

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0xf0

    u32 abilities; // 0xf4

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0xf8

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0xfc

    union {
        u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
        u8 b14c;      // 0x14c low byte

        struct {
            u32 : 13;
            u32 floating : 1; // 0x14c bit 13
            u32 flying : 1;   // 0x14c bit 14
            u32 : 1;
            u32 b14c_16 : 1; // 0x14c bit 16
            u32 : 4;
            u32 b14c_21 : 1; // 0x14c bit 21
            u32 : 3;
            u32 b14c_25 : 1; // 0x14c bit 25
        };
    }; // 0x100

    u32 layer_mask_special;    // 0x104
    u32 layer_mask;            // 0x108
    u32 layer_mask_medium;     // 0x10c
    u32 layer_mask_low;        // 0x110
    u32 layer_mask_dead;       // 0x114
    u32 ride_layers_off;       // 0x118
    f32 mediumres_swapdist;    // 0x11c
    f32 lowres_swapdist;       // 0x120
    u32 shadow_locators;       // 0x124
    u32 thrust_locators;       // 0x128
    u32 splat_locators;        // 0x12c
    f32 ai_update_distance[4]; // 0x130
    u8 ai_update_interval[4];  // 0x140
    i16 sfx_misc[6];           // 0x144
    i16 sfx_die;               // 0x150
    i16 sfx_hurt;              // 0x152
    i16 sfx_doomed;            // 0x154
    i16 sfx_grunt;             // 0x156
    i16 sfx_engine;            // 0x158
    i16 sfx_shoot;             // 0x15a
    u16 sfx_footstep;          // 0x15c
    i16 sfx_chatter;           // 0x15e
    i16 sfx_sabre;             // 0x160
    i16 sfx_punch_hit;         // 0x162
    i16 sfx_beepbeep;          // 0x164
    i16 sfx_phobia;            // 0x166
    i16 sfx_land_normal;       // 0x168
    i16 s16a;                  // 0x16a
    i16 weapon_model;          // 0x16c
    i16 default_items[5];      // 0x16e
    i16 rider_action;          // 0x178
    u16 coin_value;            // 0x17a
    u8 blobshadow_alpha;       // 0x17c
    i8 grapple_gun_locator;    // 0x17d
    u8 pad17e[0x180 - 0x17e];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    i8 streak_joints[4][2];     // 0x188
    i8 hand_locators[2];        // 0x190
    i8 grapple_locator[2];      // 0x192
    i8 pivot_locator_1;         // 0x194
    i8 shield_locator;          // 0x195
    i8 head_locator;            // 0x196
    i8 collision_locator;       // 0x197
    i8 thingy_locator;          // 0x198
    i8 helmet_locator;          // 0x199
    i8 hat_locator;             // 0x19a
    i8 throw_locator;           // 0x19b
    i8 ride_locator;            // 0x19c
    i8 poo_locator;             // 0x19d
    i8 boost_locator;           // 0x19e
    i8 head_joint;              // 0x19f

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1a0

    i8 backpack_layers[4]; // 0x1a1
    u8 pad1a5[0x1b2 - 0x1a5];
    i8 item_locators[0x1c4 - 0x1b2]; // 0x1b2, by place id
    u8 wheel_pivot;                  // 0x1c4
    u8 pad1c5;                       // 0x1c5
    u8 phobias;                      // 0x1c6
    u8 chatter_delay;                // 0x1c7
    i8 security_guard;               // 0x1c8
    i8 security_access;              // 0x1c9
    i8 detonator_type;               // 0x1ca
    u8 layer_count;                  // 0x1cb
};

// from lb1 batman/unk_0041d1c0.cpp
static __declspec(noinline) void InitCreatureModelFlags(GameObject_s *obj) {
    if ((((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->flags13c & 0x8000) != 0) {
        obj->flags1f8 |= 0x20000;
    } else {
        obj->flags1f8 &= ~0x20000u;
    }
}

void Unk_InlineUser_0041b090(GameObject_s *obj) {
    InitCreatureModelFlags(obj);
}

// from lb1 gameapi/unk_005c1280.cpp
void SetHitPoints(GameObject_s *obj, i32 hp) {
    obj->current_hp = (u8)hp;
    if ((i8)hp > (i32)(u32)obj->hitpoints) {
        obj->current_hp = obj->hitpoints;
    }
}

extern i32 g_unk00995718;
extern u32 g_unk00995628[8];
extern u8 g_unk009c5e68[8];

struct PlayerProgress_0041b100 {
    u32 coins;          // 0x00
    u16 attract_count;  // 0x04
    u8 active;          // 0x06
    u8 weapon_out;      // 0x07
    u8 hitpoints;       // 0x08
    u8 saved_hitpoints; // 0x09
    u8 jump_variant;    // 0x0a
    f32 powerup_time;   // 0x0c
    u32 unknown_10;     // 0x10
};

// from lb1 legogame/unk_0041d1c0.cpp
i32 FUN_0041b100(i32 count) {
    i32 n = 0;
    for (i32 i = 0; i < count; i++) {
        char *p = ((char **)Player)[i];
        if (p == 0) {
            continue;
        }
        if (g_unk00995718 == 1) {
            PlayerList[n] = *(u16 *)(((u8 *)FreePlayModelList) + i * 4);
        } else if (g_unk00995718 != 2) {
            PlayerList[n] = *(u16 *)(p + 0x150c);
        }
        PlayerProgress_0041b100 *r = &((PlayerProgress_0041b100 *)PlayerProgress)[n];
        r->active = (*(u32 *)(p + 0x1fc) >> 7) & 1;
        if (p[0x9c5] != 6 && p[0x1299] != 2 && ((*(u32 *)(p + 0x1288) & 0x40000) != 0 || p[0x1299] != 0)) {
            r->weapon_out = 1;
        } else {
            r->weapon_out = 0;
        }
        u32 *q = *(u32 **)(p + 0xb70);
        if (q) {
            r->coins = *q;
        } else {
            r->coins = 0;
        }
        r->jump_variant = p[0x1298] == 1;
        if (p[0x257] != 0) {
            r->hitpoints = p[0x1522];
            r->saved_hitpoints = 4;
        } else {
            r->hitpoints = p[0x1523];
            r->saved_hitpoints = p[0x129e];
        }
        r->unknown_10 = *(u32 *)(p + 0x14d8);
        r->attract_count = *(u16 *)(p + 0x1508);
        r->powerup_time = *(f32 *)(p + 0x123c);
        g_unk00995628[n] = *(u32 *)(p + 0x112c);
        u8 *t = *(u8 **)(p + 0x1134);
        if (t) {
            g_unk009c5e68[n] = *t;
        } else {
            g_unk009c5e68[n] = 0;
        }
        n++;
    }
    g_unk00995718 = 0;
    for (i32 j = n; j < 8; j++) {
        PlayerList[j] = 0xffff;
    }
    return n;
}

// from lb1 legogame/unk_0041d1c0.cpp
void FUN_0041b2c0(char *from, char *to) {
    *(u32 *)(to + 0x1114) = *(u32 *)(from + 0x1114);
    *(u32 *)(to + 0xb70) = *(u32 *)(from + 0xb70);
    *(u32 *)(to + 0xb74) = *(u32 *)(from + 0xb74);
    *(u32 *)(to + 0xb7c) = *(u32 *)(from + 0xb7c);
    *(u32 *)(to + 0x1130) = *(u32 *)(from + 0x1130);
    *(u32 *)(to + 0x1134) = *(u32 *)(from + 0x1134);
    *(u32 *)(to + 0x1118) = *(u32 *)(from + 0x1118);
    *(u8 *)(to + 0x1522) = *(u8 *)(from + 0x1522);
    *(u32 *)(to + 0x1328) = *(u32 *)(from + 0x1328);
    *(u32 *)(to + 0x1f8) = *(u32 *)(from + 0x1f8);
}

void ClearAICreatures() {
    i32 i;
    GAMEOBJECT *object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 && object->creature) {
            FreeTorpedoPacket(&object->player.torpedo);
            RemoveGameObject(object, 1);
        }
    }
}

void StoreProgressAICharacter(LEVEL_PROGRESS *progress) {
    LEVEL_PROGRESS *saved = progress;
    GAMEOBJECT *object;
    i32 index;

    if (saved == NULL) {
        return;
    }
    object = Obj;
    saved->disabled_ai_object_mask[0] = 0;
    saved->disabled_ai_object_mask[1] = 0;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 && object->creature &&
            object->ai_packet.reset_mode == AIPACKET_RESET_DISABLED) {
            u64 bit = (u64)1 << index;
            saved->disabled_ai_object_mask[0] |= (u32)bit;
            saved->disabled_ai_object_mask[1] |= (u32)(bit >> 32);
        }
    }
}

struct AIPATHCNX_s {                 // size 0x28
    u32 traversal_flags[2];          // 0x00
    u32 original_traversal_flags[2]; // 0x08
    u8 node_indices[2];              // 0x10
    i16 rotation;                    // 0x12
    u16 route_mask;                  // 0x14
    u8 open;                         // 0x16
    u8 last_search_checksum;         // 0x17
    f32 distance;                    // 0x18
    f32 horizontal_distance;         // 0x1c
    f32 max_horizontal_distance;     // 0x20
    u32 unknown_24;                  // 0x24
};

struct AIPATHNODE_s {            // size 0x5c
    char *name;                  // 0x00
    NUVEC position;              // 0x04
    f32 radius;                  // 0x10
    f32 radius_squared;          // 0x14
    f32 min_height;              // 0x18
    f32 min_height_offset;       // 0x1c
    f32 max_height;              // 0x20
    f32 max_height_offset;       // 0x24
    u8 connection_count;         // 0x28
    u8 flags;                    // 0x29
    u8 has_special;              // 0x2a
    u8 runtime_flags;            // 0x2b
    i16 path_flags;              // 0x2c
    u8 distance_cache_nodes[2];  // 0x2e
    u8 special_route_index;      // 0x30
    u8 pad_31[3];                // 0x31
    AIPATHCNX_s **connections;   // 0x34
    f32 distance_cache[2];       // 0x38
    nuhspecial_s special_handle; // 0x40
    NUVEC special_position;      // 0x4c
    u16 route_membership_mask;   // 0x58
    u16 route_boundary_mask;     // 0x5a
};

struct AIPATHROUTE_s {     // size 0x28
    char *name;            // 0x00
    u8 *node_routes;       // 0x04
    u8 *node_directions;   // 0x08
    u8 *exit_nodes;        // 0x0c
    u8 route_count;        // 0x10
    u8 exit_node_count;    // 0x11
    u8 pad_12[2];          // 0x12
    u8 **route_nodes;      // 0x14
    u32 character_mask[4]; // 0x18
};

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {    // size 0x4
    u8 node_index;           // 0x0
    u8 unknown_1;            // 0x1
    i16 special_route_index; // 0x2
};

struct AIPATH_s {                     // size 0xa8
    char name[0x10];                  // 0x00
    u8 node_count;                    // 0x10
    u8 flags;                         // 0x11
    u16 connection_count;             // 0x12
    u8 route_count;                   // 0x14
    u8 index;                         // 0x15
    u8 unknown_16[2];                 // 0x16
    u8 updated_node_bits[0x20];       // 0x18
    u8 previous_inside_node_bits[32]; // 0x38
    u8 inside_node_bits[0x20];        // 0x58
    u8 search_checksum;               // 0x78
    u8 search_reset_node;             // 0x79
    u8 special_route_count;           // 0x7a
    u8 unknown_7b;                    // 0x7b
    AIPATHNODE_s *nodes;              // 0x7c
    AIPATHCNX_s *connections;         // 0x80
    u8 **route_matrix;                // 0x84
    AIPATHROUTE_s *routes;            // 0x88
    AIPATHNODELINK_s *special_routes; // 0x8c
    NUVEC bounds_min;                 // 0x90
    NUVEC bounds_max;                 // 0x9c
};

struct AIPATHSPECIALROUTE_s { // size 0x8
    u8 path_count;            // 0x0
    u8 pad01[3];
    AIPATH_s **paths; // 0x4
};

struct AIPATHSYS_s {                      // size 0x10
    u8 path_count;                        // 0x00
    u8 pad01;                             // 0x01
    u16 special_route_count;              // 0x02
    AIPATH_s **paths;                     // 0x04
    AIPATH_s *active_path;                // 0x08
    AIPATHSPECIALROUTE_s *special_routes; // 0x0c
};

struct AICREATURE_s {
    u8 pad0[0xa8 - 0x0];
};

struct AILOCATOR_s {      // size 0x44
    char name[0x10];      // 0x00
    nuvec_s position;     // 0x10
    i32 rotation;         // 0x1c
    AIPATHINFO path_info; // 0x20
    i32 rotation_offset;  // 0x3c
    u8 pad40[4];          // 0x40
};

struct AILOCATORSET_s {
    u8 pad0[0x1c - 0x0];
};

struct AIAREA_s {
    u8 pad0[0x40 - 0x0];
};

struct Unk_AIPacketObj {
    GameObject_s *obj;            // 0x0
    struct AISCRIPTPROCESS_s *ai; // 0x4
    u8 pad8[0x25c - 0x8];
};

typedef Unk_AIPacketObj APIOBJECT_s;

struct AIROW_s {                  // size 0x38
    AIPATHINFO path_info;         // 0x00
    nuvec_s position;             // 0x1c
    i32 rotation;                 // 0x28
    AIPATHCNX_s *next_connection; // 0x2c
    u8 next_direction;            // 0x30
    u8 is_alive;                  // 0x31
    u8 pad32[2];

    union {
        u32 flags; // 0x34

        struct {
            u32 is_clockwise : 1;
            u32 is_turning : 1;
        };
    };
};

struct AIGROUP_s {       // size 0x144
    APIOBJECT_s *leader; // 0x000
    i16 rotation_speed;  // 0x004
    u8 row_count;        // 0x006
    u8 member_count;     // 0x007
    u8 count_across;     // 0x008
    u8 pad09[3];
    APIOBJECT_s *members[16]; // 0x00c
    i32 member_is_alive;      // 0x04c

    union {
        u32 flags; // 0x050

        struct {
            u32 flags_bits_0_1 : 2;
            u32 is_reversed : 1;
            u32 is_in_formation : 1;
            u32 is_row_turning : 1;
        };
    };

    AIROW_s rows[4]; // 0x054
    f32 radius;      // 0x134
    f32 x_spacing;   // 0x138
    f32 z_spacing;   // 0x13c
    f32 max_speed;   // 0x140
};

struct nugscn_s {
    u8 pad0[0x114 - 0x0];
};

struct AISYS_s {                  // size 0x16a4
    void *storage;                // 0x00
    VARIPTR storage_end;          // 0x04
    VARIPTR storage_cursor;       // 0x08
    i32 storage_size;             // 0x0c
    u8 pad10[0x21c - 0x10];       // 0x10
    AIPATHSYS_s *path_sys;        // 0x21c
    i32 creature_count;           // 0x220
    AICREATURE_s *creatures;      // 0x224
    NULISTHDR scripts;            // 0x228
    i32 locator_count;            // 0x230
    AILOCATOR_s *locators;        // 0x234
    i32 locator_set_count;        // 0x238
    AILOCATORSET_s *locator_sets; // 0x23c
    i32 area_count;               // 0x240
    AIAREA_s *areas;              // 0x244
    AIGROUP_s groups[16];         // 0x248
    i32 antinode_count;           // 0x1688
    AIANTINODE *antinodes;        // 0x168c
    u8 pad1690[0x1698 - 0x1690];
    APIOBJECT_s *player_1; // 0x1698
    APIOBJECT_s *player_2; // 0x169c
    nugscn_s *scene;       // 0x16a0
};

struct World0041e4f0 {
    u8 gap0[0x2bc4 - 0x0];
    void *ai;
};

struct AIPACKET_s {
    u8 pad0[0x200 - 0x0];
};

// from lb1 legogame/unk_0041d1c0.cpp
void FUN_0041b480(char *obj) {
    void **slot = (void **)(obj + 0x290);
    void *p = *slot;
    if (p != 0) {
        if (*(unsigned *)(obj + 0x1fc) & 0x1000) {
            AIScriptProcessorInit((AISYS *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET *)slot, (AISCRIPTPROCESS *)slot, 0, 0, 0, 0,
                                  (AISCRIPT *)p, (AISTATE *)(*(int *)((char *)p + 0x3c)));
        } else {
            AIScriptProcessorInit((AISYS *)(((World0041e4f0 *)WORLD)->ai), (AIPACKET *)slot, (AISCRIPTPROCESS *)slot, 0, 0, "InActive", 0,
                                  (AISCRIPT *)p, 0);
        }
        *(int *)(obj + 0x2f4) = 0;
    }
}

struct IdleAnimFlags_0041b660 {
    i32 f0;
    u32 flags; // 0x04
    u8 pad08[0x4];
    u8 minimum_repetitions; // 0x0c
    u8 maximum_repetitions; // 0x0d
};

struct IdleAnimModel_0041b660 {
    u8 pad00[0x8];
    IdleAnimFlags_0041b660 **animation_configs; // 0x08
    void **animations;                          // 0x0c
};

struct IdleGameCharacter_0041b660 {
    u8 pad00[0x1a0];
    u8 b1a0; // 0x1a0
};

struct IdleCharacterData_0041b660 {
    i32 name_id;
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 0x8];
    IdleGameCharacter_0041b660 *game_character; // 0x24
};

void ResetCharacterIdle(GAMEOBJECT *object, i32 mode, i32 animation) {
    CHARACTERANIM_CONFIG *info;
    i32 minimum;
    i32 maximum;
    if (animation == ACTION_THROW_WAIT) {
        return;
    }
    object->idle_animation = (i16)animation;
    object->idle_animation_time = 0.0f;
    minimum = 0;
    if (object->character_model->action_animations[(i16)animation] != NULL) {
        info = object->character_model->animation_configs[(i16)animation];
        minimum = info->minimum_repetitions;
    }
    if (minimum > 0) {
        maximum = info->maximum_repetitions;
        if (maximum > minimum) {
            minimum += qrand() / (0xffff / (maximum - minimum) + 1);
        }
        object->idle_animation_limit =
            AnimDuration(object->id, object->idle_animation, 0.0f, 0.0f, 0) * (f64)minimum - animduration_blendouttime;
    } else {
        object->idle_animation_limit = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 7.0 + 8.0);
    }
    if (mode > 0) {
        object->idle_total_time = 0.0f;
        if (mode > 1) {
            object->previous_idle_animation = -1;
        }
    }
}

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_0041b660(GameObject_s *obj, i32 arg) {
    i32 candidates[0x1ef];
    i32 count;
    i32 repetitions;
    i32 minimum;
    i32 maximum;
    IdleAnimFlags_0041b660 *info;
    i32 pick;
    IdleCharacterData_0041b660 *data = (IdleCharacterData_0041b660 *)obj->p54;
    i32 i;
    i32 weapon_idle = data->game_character->b1a0 == 0 && (data->model_flags & 0x80) != 0 ? 0x76 : 0x19;
    IdleAnimModel_0041b660 *model = (IdleAnimModel_0041b660 *)obj->p50;
    count = 0;
    for (i = 0; i < 0x1ef; i++) {
        if (model->animations[i] != 0 && (model->animation_configs[i]->flags & 0x10) != 0) {
            u32 flags = model->animation_configs[i]->flags;
            if (arg == weapon_idle) {
                if ((flags & 0x200000) != 0) {
                    candidates[count++] = i;
                }
            } else if ((flags & 0x200000) == 0) {
                candidates[count++] = i;
            }
        }
    }
    if (count > 0) {
        do {
            pick = count > 1 ? qrand() / (0xffff / count + 1) : 0;
            obj->idle_animation = (i16)candidates[pick];
        } while (count > 1 && (i16)candidates[pick] == obj->last_idle_animation);

        repetitions = 1;
        info = ((IdleAnimModel_0041b660 *)obj->p50)->animation_configs[obj->idle_animation];
        minimum = info->minimum_repetitions;
        if (minimum > 0) {
            maximum = info->maximum_repetitions;
            repetitions = minimum;
            if (maximum > 0 && maximum > minimum) {
                repetitions += qrand() / (0xffff / (maximum - minimum) + 1);
            }
        }
        obj->last_idle_animation = obj->idle_animation;
        if (repetitions > 1 && (((IdleAnimModel_0041b660 *)obj->p50)->animation_configs[obj->idle_animation]->flags & 2) == 0) {
            repetitions = 1;
        }
        obj->idle_time = 0.0f;
        obj->idle_end_time = AnimDuration(obj->character_id, obj->idle_animation, 0.0f, 0.0f, 0) * repetitions - animduration_blendouttime;
    } else {
        ResetCharacterIdle((GAMEOBJECT *)obj, 0, arg);
    }
}

static void FUN_0041b660(GameObject_s *obj, i32 arg);

struct AnimAction_0041b9f0 {
    i32 f0;
    u32 flags;
};

extern AnimAction_0041b9f0 *g_unk00917eb8;

// from lb1 batman/unk_0041d1c0.cpp
// UpdateCharacterIdle; 0x1598 holds the forced default idle (-1 when none).
void FUN_0041b9f0(GameObject_s *obj) {
    i32 alternate;
    i32 default_idle;
    i32 anim;
    IdleCharacterData_0041b660 *data;
    if (obj->p50 == 0) {
        return;
    }
    data = (IdleCharacterData_0041b660 *)obj->p54;
    alternate = data->game_character->b1a0 == 0 && (data->model_flags & 0x80) != 0 ? 0x76 : 0x19;
    if (obj->requested_anim != 1 && obj->requested_anim != alternate) {
        default_idle = obj->idle_anim;
    } else if (obj->requested_anim == 1 && obj->previous_animation == alternate) {
        default_idle = 1;
    } else if (obj->requested_anim == alternate && obj->previous_animation == 1) {
        default_idle = alternate;
    } else {
        default_idle = -1;
    }
    if (default_idle != -1) {
        ResetCharacterIdle((GAMEOBJECT *)obj, 1, default_idle);
        return;
    }
    if (obj->requested_anim == 1) {
        obj->idle_total_time = obj->idle_total_time + FRAMETIME;
        obj->idle_time = obj->idle_time + FRAMETIME;
        if (obj->idle_time >= obj->idle_end_time ||
            ((g_unk00917eb8[obj->idle_animation].flags & 0x20000) != 0 && obj->idle_anim != obj->idle_animation)) {
            if (obj->idle_animation == 1) {
                FUN_0041b660(obj, 1);
            } else {
                ResetCharacterIdle((GAMEOBJECT *)obj, 1, 1);
            }
        }
        obj->requested_anim = obj->idle_animation;
        return;
    }
    anim = obj->requested_anim;
    if (anim == alternate) {
        obj->idle_total_time = obj->idle_total_time + FRAMETIME;
        obj->idle_time = obj->idle_time + FRAMETIME;
        if (obj->idle_time >= obj->idle_end_time) {
            if (obj->idle_animation == alternate) {
                FUN_0041b660(obj, alternate);
            } else {
                ResetCharacterIdle((GAMEOBJECT *)obj, 1, alternate);
            }
        }
        obj->requested_anim = obj->idle_animation;
        return;
    }
    ResetCharacterIdle((GAMEOBJECT *)obj, 1, obj->idle_anim);
}

extern "C" i32 newgamecam;
void Surface_Deflect(nuvec_s *a, nuvec_s *b, nuvec_s *out, i32 mode);
extern i32 g_unk009955fc;
void SpecialMove_Cancel(GameObject_s *obj);

struct Unk_GameObject54 {
    u8 pad0[0x24 - 0x0];
    struct Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

// from lb1 legogame/unk_0041d1c0.cpp
// KeepOnScreen
void FUN_0041bc10(GameObject_s *obj) {
    f32 previous_keep_time = At<f32>(obj, 0x11f8);
    i32 controlled = 0;
    i32 index;
    i32 two_players;
    i32 constrained;
    f32 push_distance;
    nuvec_s movement;
    At<f32>(obj, 0x11f8) = 0.0f;
    if (newgamecam != 0 || (At<u32>(obj, 0x1378) & 0x10000000) != 0) {
        return;
    }
    for (index = 0; index < 8; ++index) {
        char *controller = ((char **)Player)[index];
        if (controller != 0 && At<u8>(controller, 0x9c5) == 0x51 && At<char *>(controller, 0x9a8) != 0 &&
            At<void *>(At<char *>(controller, 0x9a8), 0xb4) == obj) {
            controlled = 1;
        }
    }
    if (!(At<u8>(obj, 0x1fc) & 0x80) && !controlled) {
        return;
    }
    if (At<u8>(obj, 0x257) != 0 || At<u8>(obj, 0x9c5) == 0x2b) {
        return;
    }
    if (!(At<u32>(obj, 0x1374) & 0x100000)) {
        return;
    }
    if (At<u8>(obj, 0x9c5) == 0xf || At<u8>(obj, 0x9c5) == 0x68 || At<u8>(obj, 0x9c5) == 0x47 || At<u8>(obj, 0x9c5) == 0x1f ||
        At<u8>(obj, 0x9c5) == 0x46 || At<u8>(obj, 0x9c5) == 0x6b || At<u8>(obj, 0x9c5) == 0x6c || At<u8>(obj, 0x9c5) == 0x51) {
        return;
    }
    if (MiniCutCam != 0 || GetMenuID() != -1) {
        return;
    }
    if (VehicleArea == 0) {
        if (obj == (GameObject_s *)((char **)Player)[0] && ((char **)Player)[1] != 0 &&
            (!(At<u8>(((char **)Player)[1], 0x1fc) & 0x80) || At<u8>(((char **)Player)[1], 0x9c5) == 0x2b)) {
            return;
        }
        if (obj == (GameObject_s *)((char **)Player)[1] && ((char **)Player)[0] != 0 &&
            (!(At<u8>(((char **)Player)[0], 0x1fc) & 0x80) || At<u8>(((char **)Player)[0], 0x9c5) == 0x2b)) {
            return;
        }
    }
    two_players = ((char **)Player)[0] != 0 && (At<u8>(((char **)Player)[0], 0x1fc) & 0x80) && ((char **)Player)[1] != 0 &&
                  (At<u8>(((char **)Player)[1], 0x1fc) & 0x80);
    push_distance = VehicleArea != 0 ? At<f32>(obj->p54->p24, 0x54) : At<f32>(obj->p54->p24, 0x58);
    movement = At<nuvec_s>(obj, 0x68);
    constrained = 0;
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane->point, &PlayPlane->normal, 0, 0.0f, 0)) {
        Surface_Deflect(&PlayPlane->normal, &movement, &movement, 0);
        movement.x += PlayPlane->normal.x * push_distance;
        movement.z += PlayPlane->normal.z * push_distance;
        constrained = 1;
    }
    if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[2].point, &PlayPlane[2].normal, 0, -At<f32>(obj, 0x1dc), 0)) {
        Surface_Deflect(&PlayPlane[2].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
        movement.x += PlayPlane[2].normal.x * push_distance;
        movement.z += PlayPlane[2].normal.z * push_distance;
        constrained = 1;
    } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[1].point, &PlayPlane[1].normal, 0, -At<f32>(obj, 0x1dc), 0)) {
        Surface_Deflect(&PlayPlane[1].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
        movement.x += PlayPlane[1].normal.x * push_distance;
        movement.z += PlayPlane[1].normal.z * push_distance;
        constrained = 1;
    }
    if (VehicleArea != 0 || g_unk009955fc == 0 || (two_players && abs(RotDiff(0, At<u16>(GameCam, 0x1f8))) > 0x2000)) {
        if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[4].point, &PlayPlane[4].normal, 0, -At<f32>(obj, 0x1e0), 0)) {
            index = At<f32>(GameCam, 0x114) <= 0.0f ? 0 : 5;
        } else if (OnOrInsidePlane(&At<nuvec_s>(obj, 0x80), &PlayPlane[3].point, &PlayPlane[3].normal, 0, -At<f32>(obj, 0x1e0), 0)) {
            index = At<f32>(GameCam, 0x114) <= 0.0f ? 5 : 0;
        } else {
            index = -1;
        }
        if (index != -1) {
            Surface_Deflect(&PlayPlane[index].normal, &At<nuvec_s>(obj, 0x68), &movement, 0);
            movement.x += PlayPlane[index].normal.x * push_distance;
            movement.z += PlayPlane[index].normal.z * push_distance;
            constrained = 1;
        }
    }
    if (constrained) {
        At<f32>(obj, 0x200) = movement.x;
        At<f32>(obj, 0x208) = movement.z;
        At<f32>(obj, 0x11f8) = previous_keep_time + FRAMETIME;
        SpecialMove_Cancel(obj);
    } else {
        At<f32>(obj, 0x11f8) = 0.0f;
    }
}

struct GAMEPAD_s {
    struct FRAME_PAD *bound_pad; // 0x0
    u32 buttons_held;            // 0x4
    u32 buttons_pressed;         // 0x8
    u8 padc[0x25 - 0xc];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x54 - 0x40];
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union {
        u16 runtime_flags;

        struct {
            u16 allocated : 1;
            u16 : 2;
            u16 waggle : 1;
            u16 : 12;
        };

        struct {
            u16 : 6;
            u16 magnitude_changed : 1;
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
    u8 pad5e[0x60 - 0x5e];
};

u16 SeekRot(u16 current, u16 target, f32 rate);
extern f32 g_unk009092d4;
f32 SeekValF(f32 current, f32 target, f32 rate);
extern f32 g_unk009092d8;
f32 FUN_004b85e0(GameObject_s *obj, f32 *out);
void SeekVec(nuvec_s *result, nuvec_s *current, nuvec_s *target, f32 rate);
extern f32 g_unk009092d0;
extern f32 g_unk009092dc;

f32 FUN_004b82f0(GameObject_s *object);
extern level_data_s *g_unk009c3b3c;

// from lb1 batman/unk_0041d1c0.cpp
void FUN_0041c200(GameObject_s *obj) {
    GameObject_s *object = obj;
    GAMEPAD_s *pad = object->p1114;
    f32 speed;
    f32 distance;
    f32 hover;
    nuvec_s position;
    nuvec_s offset;
    u32 pitch;
    u32 angle;
    i32 diff;
    i32 roll;

    object->previous_floor_height = object->f21c;
    object->start_position = object->position;
    object->v98 = object->collision_position;
    object->previous_ground_flags = object->ground_flags;
    pad->previous_input_angle = pad->input_angle;
    pad->previous_input_magnitude = pad->input_magnitude;
    object->previous_movement_angle = object->movement_angle;
    object->flags1374 &= ~0x10000;

    if (object->b254 != 0) {
        object->offscreen_time = 0.0f;
    } else {
        object->offscreen_time += FRAMETIME;
    }
    if (object->character_context == 0x2b) {
        object->context_timer += FRAMETIME;
    }

    if ((f64)object->run_speed_override != 1000000000.0) {
        speed = object->run_speed_override;
    } else {
        speed = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->run_speed;
    }
    distance = FRAMETIME * speed;
    MoveSplinePosition(&object->movement_spline_position, distance);
    PointAlongSpline(object->movement_spline_position.spline, object->movement_spline_position.along, &position, (u16 *)&angle,
                     (u16 *)&pitch, object->movement_spline_position.looping);
    if (distance < 0.0f) {
        angle += 0x8000;
        pitch = (u16)-pitch;
    }
    object->movement_facing_angle = angle;
    object->movement_angle = object->facing_angle = SeekRot(object->facing_angle, angle, g_unk009092d4);
    object->pitch_angle = SeekRot(object->pitch_angle, -pitch, g_unk009092d4);

    object->movement_spline_lateral_speed =
        SeekValF(object->movement_spline_lateral_speed, -object->movement_spline_offset.x, g_unk009092d8);
    object->movement_spline_offset.x += object->movement_spline_lateral_speed * FRAMETIME;
    if (object->movement_spline_offset.x != 0.0f || object->movement_spline_offset.y != 0.0f || object->movement_spline_offset.z != 0.0f) {
        NuVecRotateX(&offset, &object->movement_spline_offset, object->pitch_angle);
        NuVecRotateY(&offset, &offset, object->movement_angle);
        NuVecAdd(&position, &position, &offset);
    }

    if ((object->flags1378 & 0x2000) != 0) {
        hover = FUN_004b85e0(obj, 0);
        hover += object->collision_position.y - object->lower_position.y;
        object->f21c = GameShadow((struct gameobject_s *)obj, &position, 5.0f, 0x1f);
        if (object->f21c == 2000000.0) {
            position.y = SeekValF(object->position.y, hover, 5.0f);
        } else {
            hover += object->f21c;
            position.y = SeekValF(object->position.y, hover, 5.0f);
            if (position.y < object->f21c) {
                position.y = object->f21c;
            }
        }
    }
    if (object->delayed_turn_timer > 0.0f && object->character_context != 0x2a && object->character_context != 0x36 &&
        object->character_context != 0x3a) {
        object->delayed_turn_timer -= FRAMETIME;
    }

    if (WORLD->current_level == g_unk009c3b3c) {
        position.y += FUN_004b82f0(obj);
    }
    SeekVec(&object->position, &object->position, &position, g_unk009092d0);
    NuVecSub(&object->velocity, &object->position, &object->start_position);
    NuVecScale(&object->velocity, &object->velocity, 1.0f / FRAMETIME);
    object->b151e = 0;

    if (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->flags13c & 1) {
        if (object->character_context != 0x2a && object->character_context != 0x36 && object->character_context != 0x3a) {
            roll = (i32)((f32)RotDiff(object->previous_movement_angle, object->movement_angle) / FRAMETIME);
            f32 lateral = object->movement_spline_lateral_speed;
            roll += (i32)(lateral * g_unk009092dc);
        } else {
            roll = 0;
        }
        if (roll < -0x10000) {
            roll = -0x10000;
        } else if (roll > 0x10000) {
            roll = 0x10000;
        }
        roll /= 4;
        if (roll < -0x2000) {
            roll = -0x2000;
        } else if (roll > 0x2000) {
            roll = 0x2000;
        }
        object->movement_lean_angle = SeekRot(object->movement_lean_angle, roll, 8.0f);
    }
    APIObjectVelocities((struct gameobject_s *)obj);
    GameObjectOrigin((struct gameobject_s *)obj);
}

struct FRAME_PAD;

struct FramePad_0041c800 {
    u8 pad0[0x92];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
};

struct Techno_0041c800 {
    u8 pad0[0x7f];
    u8 target_mode; // 0x7f
    u8 pad80[0xb4 - 0x80];
    GameObject_s *controlled_player; // 0xb4
};

i32 GetUnk009084e0();
extern "C" u32 GAMEPAD_DUP;
extern "C" u32 GAMEPAD_DDOWN;
extern "C" u32 GAMEPAD_DLEFT;
extern "C" u32 GAMEPAD_DRIGHT;
extern f32 g_unk00a927dc[2];
extern f32 g_unk00a927cc[2];
extern u16 g_unk00a90fb0[2];
extern f32 g_unk00a927c0[2];
extern u16 g_unk00a927c8[2];
extern f32 g_unk00933180;
i32 GamePad_Waggle(GAMEPAD_s *pad);
f32 FUN_005980b0(GameObject_s *object);
extern f32 g_unk0090d508;
extern f32 g_unk00ace848[2];
extern u16 g_unk00ace830[2];
extern f32 g_unk00ac16a0;
extern i16 g_unk0090887c;
extern i16 g_unk00908850;
extern "C" f32 ai_moveradius;
extern f32 drop_back_in_timer;
extern u32 GAMEPAD_LIFT;
i32 MovePlayer_Rails(GameObject_s *obj);
void ShoveSystemCheckGameObject(GameObject_s *game_object);
void FUN_004ba4d0(GameObject_s *go);
i32 FUN_004ba4c0(GameObject_s *object);
i32 Unk_004d6e70(GameObject_s *obj);
void FUN_004d4b30(GameObject_s *obj);
void FUN_004d1050(GameObject_s *object);

// from lb1 batman/unk_0041d1c0.cpp
extern "C" void MovePlayer(struct gameobject_s *obj_) {
    struct GameObject_s *obj = (struct GameObject_s *)obj_;
    GameObject_s *object = obj;
    GAMEPAD_s *pad = object->p1114;
    i32 analog_x;
    i32 analog_y;
    i32 menu_id;
    i32 index;
    f32 x;
    f32 z;
    f32 magnitude;
    f32 inverse;
    f32 speed;
    f32 run_speed;
    f32 walk_speed;
    nuvec_s input;
    nuvec_s axis;
    nuvec_s delta;
    i32 angle;

    FramePad_0041c800 *bound_pad = (FramePad_0041c800 *)pad->bound_pad;
    object->flags1288 &= ~0x400000;
    if (bound_pad != NULL) {
        analog_x = bound_pad->analog_left_x;
        analog_y = bound_pad->analog_left_y;
    } else {
        analog_x = analog_y = 0;
    }
    if (pad->input_magnitude != pad->previous_input_magnitude) {
        pad->magnitude_changed = 1;
    }
    object->previous_floor_height = object->f21c;
    object->start_position = object->position;
    object->v98 = object->collision_position;
    object->previous_ground_flags = object->ground_flags;
    pad->previous_input_angle = pad->input_angle;
    pad->previous_input_magnitude = pad->input_magnitude;
    object->previous_movement_angle = object->movement_angle;
    object->flags1374 &= ~0x10000;
    if (object->b254 != 0) {
        object->offscreen_time = 0.0f;
    } else {
        object->offscreen_time += FRAMETIME;
    }
    if (object->character_context == 0x2b) {
        object->context_timer = (f32)(FRAMETIME + object->context_timer);
    }
    if (!object->b1378_26) {
        if (object->b257) {
            if (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->flags148 & 0x200000) {
                MovePlayer_Rails(obj);
            }
            return;
        }
        pad->waggle = 0;
        pad->waggle_magnitude = 0.0f;
        object->excluded_platform_id = -1;
        object->catch_up = 0;
        menu_id = GetMenuID();
        if (object->player_active && !object->ai_override_control) {
            if (g_unk00ac16a0 > 0.0f || newgamecam != 0 || MiniCutCam == 2 ||
                (menu_id != -1 && menu_id != 14 && menu_id != 15 && menu_id != 16)) {
                input.x = input.z = 0.0f;
                pad->input_mode = 1;
                pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
            } else if ((i32)object->p1114 == GetUnk009084e0()) {
                pad->input_magnitude = 0.0f;
            } else {
                if ((pad->buttons_held & (GAMEPAD_DUP | GAMEPAD_DDOWN | GAMEPAD_DLEFT | GAMEPAD_DRIGHT)) != 0) {
                    x = (pad->buttons_held & GAMEPAD_DLEFT) != 0 ? -127.5f : (pad->buttons_held & GAMEPAD_DRIGHT) != 0 ? 127.5f : 0.0f;
                    z = (pad->buttons_held & GAMEPAD_DDOWN) != 0 ? -127.5f : (pad->buttons_held & GAMEPAD_DUP) != 0 ? 127.5f : 0.0f;
                    if (x != 0.0f || z != 0.0f) {
                        pad->input_mode = 1;
                    }
                } else {
                    x = (f32)((f64)analog_x - 127.5);
                    z = (f32) - ((f64)analog_y - 127.5);
                    if (x * x + z * z < 1806.25) {
                        z = x = 0.0f;
                    } else if (x != 0.0f || z != 0.0f) {
                        pad->input_mode = 2;
                    }
                }
                input.x = (f32)(x * (f64)0.007843138f);
                input.z = (f32)(z * (f64)0.007843138f);
                angle = NuAtan2D(input.x, input.z);
                axis.x = axis.y = 0.0f;
                axis.z = NuFabs(input.x) > NuFabs(input.z) ? NuFabs(input.x) : NuFabs(input.z);
                NuVecRotateY(&input, &axis, angle);
                magnitude = NuFsqrt(input.x * input.x + input.z * input.z);
                if (magnitude < (f64)0.2f) {
                    speed = 0.0f;
                } else if (((CHARACTERDATA *)object->p54)->protocol &&
                           ((object->b24c != -1 && object->shield_state < 3) || (object->b24c == -1 && object->current_hp < 3))) {
                    speed = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->walk_speed;
                } else if (magnitude < 0.5f && !((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->no_tiptoe) {
                    speed = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->tiptoe_speed;
                } else if (magnitude < (f64)0.8f) {
                    speed = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->walk_speed;
                } else {
                    speed = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->run_speed;
                }
                index = -1;
                if (object == ((GameObject_s **)Player)[0]) {
                    index = 0;
                } else if (object == ((GameObject_s **)Player)[1]) {
                    index = 1;
                }
                if (index != -1) {
                    if (pad->input_mode == 1) {
                        if (g_unk00a927dc[index] <= 0.0f ||
                            (speed != 0.0f && (speed != g_unk00a927cc[index] || pad->input_angle != g_unk00a90fb0[index]))) {
                            g_unk00a927c0[index] = g_unk00a927cc[index];
                            g_unk00a927c8[index] = g_unk00a90fb0[index];
                            g_unk00a927cc[index] = pad->input_magnitude;
                            g_unk00a90fb0[index] = pad->input_angle;
                            g_unk00a927dc[index] = g_unk00933180;
                        }
                    } else {
                        g_unk00a927c0[index] = g_unk00a927cc[index];
                        g_unk00a927c8[index] = g_unk00a90fb0[index];
                        g_unk00a927cc[index] = pad->input_magnitude;
                        g_unk00a90fb0[index] = pad->input_angle;
                        g_unk00a927dc[index] = 0.0f;
                    }
                }
                pad->input_magnitude = speed;
                pad->input_direction_z = input.x;
                pad->input_direction_x = input.z;
                if (pad->input_magnitude > 0.0f) {
                    pad->input_angle = NuAtan2D(pad->input_direction_z, input.z);
                }
                pad->waggle = GamePad_Waggle(object->p1114);
                pad->waggle_magnitude =
                    object == ((GameObject_s **)Player)[0] || object == ((GameObject_s **)Player)[1] ? FUN_005980b0(object) : 0.0f;
            }
        } else {
            if (object->dont_move) {
                pad->input_magnitude = 0.0f;
                object->p1114->buttons_held = 0;
                object->p1114->buttons_pressed = 0;
            } else if (object->control_rotational == 1) {
                pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
                pad->input_mode = 1;
            } else if (object->character_context == 0x17 && !object->can_move_when_deactivated) {
                pad->input_magnitude = 0.0f;
            } else {
                delta.x = object->movement_position.x - object->position.x;
                delta.z = object->movement_position.z - object->position.z;
                if (delta.x == 0.0f && delta.z == 0.0f) {
                    pad->input_angle = 0;
                    pad->input_direction_x = pad->input_direction_z = pad->input_magnitude = 0.0f;
                } else {
                    magnitude = NuFsqrt(delta.x * delta.x + delta.z * delta.z);
                    pad->input_magnitude = magnitude / ai_moveradius;
                    if (pad->input_magnitude > 1.0f) {
                        pad->input_magnitude = 1.0f;
                    }
                    inverse = 1.0f / magnitude;
                    pad->input_direction_x = inverse * delta.x;
                    inverse *= delta.z;
                    pad->input_direction_z = inverse;
                    pad->input_angle = NuAtan2D(pad->input_direction_x, inverse);
                    pad->input_angle = NuAngSub(pad->input_angle, At<NUANG>(GameCam, 0x1fc));
                }
                pad->input_mode = 1;
            }
            if (object->context_target_position != NULL) {
                pad->input_magnitude = 0.0f;
            } else {
                run_speed = object->run_speed_override != 1000000000.0
                                ? object->run_speed_override
                                : ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->run_speed;
                walk_speed = object->walk_speed_override != 1000000000.0
                                 ? object->walk_speed_override
                                 : ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->walk_speed;
                if (object->zero_acceleration) {
                    pad->input_magnitude = 0.0f;
                } else {
                    pad->input_magnitude *= run_speed;
                }
                if (!object->ai_intermediate_target &&
                    pad->input_magnitude <
                        ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->tiptoe_speed * 0.5) {
                    pad->input_magnitude = 0.0f;
                }
                if (!object->ai_following_formation) {
                    if (object->goal_speed_mode != 0) {
                        if (object->goal_speed_mode == 1) {
                            if (pad->input_magnitude > walk_speed) {
                                pad->input_magnitude = walk_speed;
                            }
                        } else if (object->goal_speed_mode == 2) {
                            if (pad->input_magnitude >
                                ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->tiptoe_speed) {
                                pad->input_magnitude =
                                    ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->tiptoe_speed;
                            }
                        }
                    }
                }
                if (!object->creature && !object->catch_up_forbidden &&
                    (object->offscreen_time >= g_unk0090d508 ||
                     (object->b254 == 0 && !object->tag_disabled && drop_back_in_timer > 0.0f)) &&
                    (pad->input_magnitude + (f64)0.001f >= walk_speed || object->character_id == g_unk0090887c)) {
                    object->catch_up = 1;
                }
            }
            object->p1114->operator_data = object->look_target;
        }
        if (object->player_active && (object == ((GameObject_s **)Player)[0] || object == ((GameObject_s **)Player)[1]) &&
            (menu_id == 14 || menu_id == 15 || menu_id == 16)) {
            index = object != ((GameObject_s **)Player)[0];
            g_unk00ace848[index] = pad->input_magnitude;
            g_unk00ace830[index] = pad->input_angle;
            pad->input_mode = 1;
            pad->input_magnitude = 0.0f;
            pad->input_direction_x = pad->input_direction_z = 0.0f;
        }
        if (pad->input_magnitude > 0.0f) {
            pad->animation_input_magnitude = pad->input_magnitude;
        }
        if (object->character_context == 0x3b || object->character_context == 0x39) {
            return;
        }
        object->b151e = 2;
        ShoveSystemCheckGameObject(obj);
        if (object->character_id == g_unk00908850) {
            FUN_004ba4d0(obj);
        } else if (!Unk_004d6e70(obj) && !FUN_004ba4c0(obj) && !MovePlayer_Rails(obj)) {
            if (((CHARACTERDATA *)object->p54)->vehicle) {
                FUN_004d4b30(obj);
            } else {
                FUN_004d1050(obj);
            }
        }
        if (LIFTPLAYER != 0 && menu_id == -1 && !object->b257 && object->character_context != 0x2b &&
            !((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)object->p54)->game_character)->dont_move_character && object->player_active &&
            (pad->buttons_held & GAMEPAD_LIFT) != 0 && (i32)pad != GetUnk009084e0()) {
            if (object->character_context == 0x51 && object->context_object != NULL &&
                ((Techno_0041c800 *)object->context_object)->target_mode == 1 &&
                ((Techno_0041c800 *)object->context_object)->controlled_player != NULL) {
                ((Techno_0041c800 *)object->context_object)->controlled_player->position.y += FRAMETIME * 1.5;
                ((Techno_0041c800 *)object->context_object)->controlled_player->velocity.y = 0.0f;
                ((Techno_0041c800 *)object->context_object)->controlled_player->ground_flags = 0;
                ((Techno_0041c800 *)object->context_object)->controlled_player->terrain_contact_mask = 0;
                if (((Techno_0041c800 *)object->context_object)->controlled_player->character_context == 0x33) {
                    ((Techno_0041c800 *)object->context_object)->controlled_player->character_context = -1;
                }
            } else {
                object->position.y += FRAMETIME * 1.5;
                object->velocity.y = 0.0f;
                object->ground_flags = 0;
                object->terrain_contact_mask = 0;
                if (object->character_context == 0x33) {
                    object->character_context = -1;
                }
            }
        }
        object->b1fc_16 = 1;
        object->previous_velocity.x = object->velocity.x;
        object->previous_velocity.y = object->velocity.y;
        object->previous_velocity.z = object->velocity.z;
    }
    APIObjectVelocities((struct gameobject_s *)obj);
    GameObjectOrigin((struct gameobject_s *)obj);
}

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_0041d640(GameObject_s *obj) {
    obj->surface = 0;
    obj->raw_surface_id = 0;
    obj->surface_normal = v010;
    obj->water_height = 2000000.0f;
    obj->f224 = 2000000.0f;
    obj->ground_layer = -1;
    obj->b250 = -1;
    obj->s1514 = -1;
}

struct nupad_s;
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 unused);

extern i32 g_unk009369e8;

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_0041d6c0(GameObject_s *obj) {
    if (ParticlesPerSecond(3.0f, FRAMETIME) > 0) {
        NewBuzzFrames((nupad_s *)obj->p1114->bound_pad, 1, 0);
    }
    if (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->flags148 & 0x4) {
        Hint_SetComplete(g_unk009369e8);
    }
}

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 0x4];
};

struct TERRSURFACE_s {
    char name[16]; // 0x00
    f32 f0;        // 0x10
    u32 flags;     // 0x14
    i16 sfx;       // 0x18
    i16 padA;      // 0x1a
};
extern struct TERRSURFACE_s SurfaceTypes[32];
i32 Unk_0060cef0(f32 *pos, GameObject_s *o);
struct SUIT_s;

struct SUIT_s {
    char *character;       // 0x00
    char *other_character; // 0x04
    char *name;            // 0x08

    union {
        i32 flags14; // 0x14
        u8 b14;      // 0x14 low byte

        struct {
            u32 : 7;
            u32 b14_7 : 1; // 0x14 bit 7
        };
    }; // 0x0c

    u8 type;                  // 0x10
    char key;                 // 0x11
    i16 model_id;             // 0x12
    u32 layer_masks[5];       // 0x14
    u32 other_layer_masks[4]; // 0x28
    i32 i38;                  // 0x38
    u32 character_flags;      // 0x3c
    i16 character_id;         // 0x40
    i16 other_character_id;   // 0x42
    u8 b44;                   // 0x44
};

void FUN_0043a0b0(GameObject_s *o, int a, f32 f);
u32 FUN_0048bf00(GameObject_s *obj, i32 type);
#define ClimbTypes ((struct ClimbType_s *)&SurfaceTypes[0].flags)

struct Unk41f150Model {
    u8 pad00[0xc];
    void **animations; // 0x0c, indexed by animation
};

struct Unk41f150GameChar {
    u8 pad0[0x48 - 0x0];
    f32 stop_speed;
    u8 pad4c[0x50 - 0x4c];
    f32 tiptoe_speed;
    f32 walk_speed;
    f32 run_speed;
    u8 pad5c[0x64 - 0x5c];
    f32 hover_height;
    u8 pad68[0xd8 - 0x68];
    f32 banking;
    u8 paddc[0xf0 - 0xdc];

    union {
        u32 flags13c;

        struct {
            u32 flags13c_0 : 3;
            u32 no_tiptoe : 1;
            u32 flags13c_4 : 3;
            u32 dont_move : 1;
            u32 flags13c_8 : 24;
        };
    };

    u8 padf4[0xf8 - 0xf4];

    union {
        u32 flags144;

        struct {
            u32 flags144_0 : 3;
            u32 flag144_8 : 1;
            u32 flags144_4 : 28;
        };
    };

    u32 flags148_0 : 29;
    u32 on_rails : 1;
    u32 flags148_30 : 2;
};

struct Unk41f150CharData {
    u8 pad00[1];

    union {
        u32 model_flags; // 0x1

        struct {
            u32 model_flags_0 : 5;
            u32 protocol : 1;
            u32 model_flags_6 : 7;
            u32 vehicle : 1;
            u32 model_flags_14 : 18;
        };
    };

    u8 pad08[0x18 - 8];
    void (*move_fn)(GameObject_s *obj); // 0x18
    u8 pad1c[0x24 - 0x1c];
    Unk41f150GameChar *game_character; // 0x24
};

struct Unk4208f0PathNode {
    u8 pad00[0x2b];
    u8 runtime_flags; // 0x2b
    u8 pad2c[0x5c - 0x2c];
};

struct Unk4208f0Path {
    u8 pad00[0x7c];
    Unk4208f0PathNode *nodes; // 0x7c
};

struct Unk4208f0PathCnx {
    u32 traversal_flags; // 0x00
    u8 pad04[4];
    u32 original_traversal_flags; // 0x08
    u8 pad0c[4];
    u8 node_indices[2]; // 0x10
};
struct Unk41f150Obj;

struct Unk41f700Techno {
    u8 pad0[0x7f - 0x0];
    u8 target_mode;
    u8 pad80[0xb4 - 0x80];
    Unk41f150Obj *controlled_player;
};

struct Unk41f150Coins {
    u32 coins; // 0x00
    f32 scale; // 0x04
};

// MovePlayerSpline
// Fields of GameObject_s that FUN_0041c200 and MovePlayer use.
struct Unk41f700BoundPad {
    u8 pad00[0x92];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
};

struct Unk41f150Pad {
    Unk41f700BoundPad *bound_pad; // 0x00
    u32 buttons_held;             // 0x04
    u32 buttons_pressed;          // 0x08
    u8 pad0c[0x25 - 0xc];
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    u8 pad40[0x54 - 0x40];
    void *operator_data;      // 0x54
    u16 previous_input_angle; // 0x58

    union {
        u16 flags5a; // 0x5a

        struct {
            u16 flags5a_0 : 3;
            u16 waggle : 1;
            u16 flags5a_4 : 2;
            u16 magnitude_changed : 1;
            u16 flags5a_7 : 9;
        };
    };

    u16 animation_input_angle; // 0x5c
};

struct Unk41f150SplinePos {
    void *spline; // 0x00
    u8 pad04[2];
    i8 looping; // 0x06
    u8 pad07[0x1c - 7];
    f32 along; // 0x1c
};

struct Unk41f150Obj {
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x42 - 8];
    i16 requested_animation;
    u8 gap44[0x50 - 0x44];
    Unk41f150Model *character_model;
    Unk41f150CharData *character_data;
    u16 facing_angle;
    u16 movement_facing_angle;
    nuvec_s position;
    nuvec_s velocity;
    nuvec_s previous_velocity;
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u8 gapa4[0xa8 - 0xa4];
    f32 origin_scale;
    f32 collision_radius;
    u8 gapb0[0x17c - 0xb0];
    f32 collision_min_y;
    u8 gap180[0x188 - 0x180];
    f32 collision_max_y;
    u8 gap18c[0x190 - 0x18c];
    nuvec_s upper_position;

    union {
        nuvec_s lower_position;

        struct {
            f32 lower_position_x;
            f32 lower_position_y;
        };
    };

    u8 gap1a8[0x1d8 - 0x1a8];
    f32 respawn_timer;
    f32 radius;
    f32 height;
    u8 gap1e4[0x1f8 - 0x1e4];

    union {
        u32 flags1f8;

        struct {
            u32 flags1f8_0 : 10;
            u32 creature : 1;
            u32 flags1f8_11 : 21;
        };
    };

    union {
        u32 flags1fc;

        struct {
            u32 flags1fc_0 : 7;
            u32 player_active : 1;
            u32 flag1fc_100 : 1;
            u32 flags1fc_9 : 7;
            u32 flag1fc_10000 : 1;
            u32 flags1fc_17 : 15;
        };

        struct {
            u32 : 3;
            u32 flag1fc_3 : 1;
            u32 flag1fc_4 : 1;
            u32 : 1;
            u32 flag1fc_6 : 1;
        };
    };

    f32 movement_direction_x;
    u8 gap204[0x208 - 0x204];
    f32 movement_direction_z;
    u8 gap20c[0x218 - 0x20c];
    f32 previous_floor_height;
    f32 floor_height;
    f32 water_height;
    u8 gap224[0x244 - 0x224];
    u16 pitch_angle;
    u16 movement_angle;
    u8 gap248[0x24a - 0x248];
    i16 supporting_platform_id;
    i8 player_index;
    u8 ground_flags;
    u8 previous_ground_flags;
    i8 ground_layer;
    u8 gap250[0x251 - 0x250];
    i8 floor_surface;
    u8 is_underwater;
    u8 water_intersects;
    u8 model_draw_result;
    u8 gap255[0x257 - 0x255];
    u8 dead;
    u8 gap258[0x3a4 - 0x258];
    nuvec_s ai_movement_position;
    u8 gap3b0[0x3cf - 0x3b0];
    u8 ai_goal_speed_mode;
    u8 ai_movement_stopped;
    u8 gap3d1[0x3e8 - 0x3d1];
    Unk4208f0Path *path;
    Unk4208f0PathCnx *path_connection;
    u8 path_direction;
    u8 gap3f1[0x3f6 - 0x3f1];
    u16 path_flags;
    u8 gap3f8[0x418 - 0x3f8];
    void *ai_path_target;
    u8 gap41c[0x47c - 0x41c];
    void *ai_movement_look_target;

    union {
        u32 ai_flags;

        struct {
            u32 ai_flags_0 : 3;
            u32 ai_following_formation : 1;
            u32 ai_flags_4 : 14;
            u32 ai_zero_acceleration : 1;
            u32 ai_intermediate_target : 1;
            u32 ai_flags_20 : 12;
        };
    };

    u8 gap484[0x8a8 - 0x484];
    nuvec_s contact_position;
    nuvec_s contact_normal;
    i8 contact_material[4];
    i32 i8c4;
    u8 gap8c8[0x958 - 0x8c8];
    nuvec_s context_position;
    u8 gap964[0x97c - 0x964];
    f32 f97c;
    f32 turn_braking;
    u8 pad984[0x9a8 - 0x984];
    Unk41f700Techno *techno;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 character_context;
    u8 pad9c6[0x9c7 - 0x9c6];
    u8 context_state;
    u8 action_movement_state;
    u8 pad9c9[0x9d5 - 0x9c9];
    u8 tag_flags_0 : 1;
    u8 tag_disabled : 1;
    u8 tag_flags_2 : 6;
    u8 pad9d6[0xb3c - 0x9d6];
    i16 sb54;
    u8 padb3e[0xb70 - 0xb3e];
    Unk41f150Coins *coin_packet;
    u8 padb74[0x1114 - 0xb74];
    Unk41f150Pad *pad;
    u8 pad1118[0x112c - 0x1118];
    u8 *p112c;
    u8 gap1130[0x1140 - 0x1130];
    void *takeover_source;
    u8 pad1144[0x1184 - 0x1144];
    Unk41f150Obj *p1184;
    i32 i1188;
    u8 pad118c[0x1198 - 0x118c];
    f32 shield_scale;
    u8 pad119c[0x11b0 - 0x119c];
    f32 delayed_turn_timer;
    u8 pad11b4[0x124c - 0x11b4];
    f32 f1280;
    u8 pad1250[0x1280 - 0x1250];
    u16 movement_lean_angle;
    u8 pad1282[0x1288 - 0x1282];
    u32 flags130c;
    u8 pad128c[0x1298 - 0x128c];
    u8 jump_variant_state;
    u8 pad1299[0x129e - 0x1299];
    u8 vehicle_secondary_hp;
    u8 pad129f[0x12e4 - 0x129f];
    Unk41f150SplinePos movement_spline_position;
    nuvec_s movement_spline_offset;
    f32 movement_spline_lateral_speed;
    u8 pad1314[0x132c - 0x1314];
    void *context_target_position;
    u8 pad1330[0x1354 - 0x1330];
    f32 run_speed_override;
    f32 walk_speed_override;
    u8 pad135c[0x1370 - 0x135c];

    union {
        u32 flags140c;

        struct {
            u32 portal_flags_0 : 29;
            u32 catch_up_forbidden : 1;
            u32 portal_flags_30 : 2;
        };
    };

    union {
        u32 flags_ef0;

        struct {
            u32 flags1410_0 : 8;
            u32 dont_move : 1;
            u32 flags1410_9 : 5;
            u32 catch_up : 1;
            u32 flags1410_15 : 17;
        };
    };

    union {
        u32 flags_ef4;

        struct {
            u32 flags1414_0 : 24;
            u32 flag1414_24 : 1;
            u32 flags1414_25 : 3;
            u32 flag1414_10000000 : 1;
            u32 flags1414_29 : 3;
        };
    };

    union {
        u32 flags1418;

        struct {
            u8 flags1418_0 : 2;
            u8 can_move_when_deactivated : 1;
            u8 flags1418_3 : 5;
        };

        struct {
            u32 : 14;
            u32 flag1418_14 : 1;
            u32 : 13;
            u32 flag1418_28 : 1;
        };
    };

    u8 pad1380[0x139c - 0x1380];
    f32 offscreen_time;
    char *doomed_escape_locator;
    u8 pad13a4[0x13b0 - 0x13a4];
    nuvec_s surface_normal;
    u8 pad13bc[0x13c8 - 0x13bc];
    f32 facing_direction[3];
    u8 pad13d4[0x1488 - 0x13d4];
    f32 character_bottom;
    f32 character_top;
    u8 pad1490[0x1498 - 0x1490];
    f32 f1498;
    f32 collision_y_scale;
    u8 pad14a0[0x14ac - 0x14a0];
    f32 reflection_height;
    f32 flicker_time;
    u8 pad14b4[0x14c8 - 0x14b4];
    f32 terrain_impact_speed;
    u8 pad14cc[0x14dc - 0x14cc];
    void *p14dc;
    u8 pad14e0[0x14f8 - 0x14e0];

    union {
        u16 lift_clear_state;
        u8 terrain_contact[2];
    };

    u8 pad14fa[0x1506 - 0x14fa];
    u16 previous_movement_angle;
    u8 pad1508[0x150c - 0x1508];
    i16 character_id;
    u8 pad150e[0x1514 - 0x150e];
    i16 terrain_platform_id;
    i16 excluded_platform_id;
    i16 platform_id;
    u8 pad151a[0x151c - 0x151a];
    u8 contact_count;
    u8 b151d;
    u8 movement_mode;
    u8 b151f;
    u8 pad1520[0x1523 - 0x1520];
    i8 current_hp;
    u8 pad1524[0x1550 - 0x1524];
    void *p15f4;
    void *move_callback; // 0x1554
};

// from lb1 batman/unk_0041d1c0.cpp
static i32 FUN_0041d730(i32 idx, GameObject_s *obj, f32 *p) {
    u32 flags = ClimbTypes[idx].flags;
    i32 blocked = 0;
    if (flags & 0x80000) {
        if (Unk_0060cef0(&obj->position.x, obj) == 0) {
            blocked = 1;
        }
    }
    flags = ClimbTypes[idx].flags;
    if (!(flags & 1) && !blocked &&
        (!(flags & 0x4000) || (*(u8 *)&((CHARACTERDATA *)obj->p54)->model_flags & 0x10) ||
         (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->flags13c & 0x8000))) {
        if (!(flags & 0x8000)) {
            goto fail;
        }
        if (obj->b24c != -1 && !(p[1] > 0.0f)) {
            goto fail;
        }
    }
    if ((u8)obj->ground_layer == 6 && (((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->flags13c & 0x4000000)) {
        goto fail;
    }
    FUN_0043a0b0(obj, 1, 0.0f);
    if ((obj->b1fc & 0x80) && BonusWinner == -1) {
        u32 t = FUN_0048bf00(obj, 1);
        AddPickups(t, 0, 0, 0, &obj->collision_position, 0, 2.0f, -1, 1.0f, 2000000.0f, (struct gameobject_s *)obj, 1, 0);
    }
    KillPlayer((struct gameobject_s *)obj, 2, 1, 0);
    return 1;
fail:
    return 0;
}

struct Impact_0041d890 { // one TerrainSetImpactData record
    nuvec_s position;    // 0x00
    nuvec_s normal;      // 0x0c
    i8 material[4];      // 0x18, [0] = surface
};

struct CharPlatform_0041d890 {
    u8 pad00[0x10];
    Unk41f150Obj *object; // 0x10
};

struct CharPlatformSys_0041d890 {
    i32 pad0;
    i32 count;                          // 0x04
    CharPlatform_0041d890 platforms[1]; // 0x08
};

struct Terrain_0041d890 {
    u8 pad00[0x1bac];
    i32 minimum_height; // 0x1bac
};

struct Blowup_0041d890 {
    u8 pad00[0xa0];
    u32 flagsa0; // 0xa0
    u8 pada4[0x10e - 0xa4];
    i16 platform_id; // 0x10e
};

struct Grabber_0041d890 {
    u8 pad00[0x650];
    f32 timer; // 0x650
    u8 pad654[0x65e - 0x654];
    i16 platform_id; // 0x65e
};

struct LEVELDATA_s;
struct AREADATA_s;
struct Object_004350d0;
extern u32 g_unk00933134;
extern u32 g_unk00935634;
extern u32 g_unk00acc314;
extern AREADATA_s *g_unk009c3c74;
extern LEVELDATA_s *g_unk009c3924;
extern u32 PickupFlickerFrame;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
i32 StartBigJump(struct gameobject_s *object, nuvec_s *destination, i32 mode, f32 height, f32 duration_scale, i32 animation, i32 use_dest);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
void NewRumble(nupad_s *pad, f32 strength, i32 unused);
void NewBuzz(nupad_s *pad, f32 duration, i32 unused);
extern u32 g_aiMask;
extern u32 g_unk00aab1e4;
extern u32 LEGO_AIPATHCNX_FULLTERRAIN;
extern "C" f32 g_unk009f24b8;
extern f32 g_unk0081dfe4;
extern i32 g_unk00933cf0;
extern i32 g_unk00933cfc;
extern i32 g_unk009b5598;
extern i32 g_unk009c41a0;
void TakeOverCode(GameObject_s *object, i32 pressed);
extern i32 g_unk00accd60;
extern u32 g_unk009359cc[][7];
extern "C" struct TERRAIN_SET *CurTerr;
extern "C" i32 BonusArea;
extern "C" struct area_data_s *DAGOBAH_ADATA;
i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
void FUN_0060e310(char *obj);
void FUN_004350d0(Object_004350d0 *obj, nuvec_s *pos);
void FUN_004b8c70(GameObject_s *object);
void FUN_004dc920(GameObject_s *object);
void FUN_005b8cf0(struct gameobject_s *object);
void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);

#define CTX_FLAGS(object) CInfo[(object)->character_context].flags
#define GAMECHAR(object) (object)->character_data->game_character
#define ON_LAND_TRACTOR(object)                                                                                                            \
    ((object)->ground_layer == 9 && (object)->character_id == id_Tractor && WORLD->area != NULL && WORLD->area == DAGOBAH_ADATA)

// from lb1 batman/unk_0041d1c0.cpp
// Terrain movement and hazards of one character per frame.
void TerrainPlayer(GameObject_s *obj) {
    Unk41f150Obj *object = (Unk41f150Obj *)obj;
    f32 movement_scale = 1.0f;
    Unk41f150Pad *entry_pad = object->pad;
    i32 entry_underwater = object->is_underwater;
    i32 entry_intersects_water = object->water_intersects;
    i32 entry_menu_id = GetMenuID();
    i32 entry_platform = object->supporting_platform_id;
    i32 terrain_moved = 0;
    i32 impact_count = -1;
    nuvec_s test_position;
    Impact_0041d890 impact_records[8];

    if (object->dead == 0) {
        if (object->takeover_source != NULL && object->character_context == 0x3b) {
            u32 tag_buttons = object->pad->buttons_pressed & g_unk00933134;
            TakeOverCode((GameObject_s *)obj, tag_buttons);
        } else {
            i32 terrain_mask = g_unk00935634;
            f32 floor;
            i32 excluded_count;
            f32 movement_threshold = 0.0f;
            i32 ai_controlled;
            f32 entry_vertical_velocity;
            i32 special_path_endpoints;
            i32 shadow_grounding;
            i32 retain_floor;
            i32 player_edge_probe;
            nuvec_s incoming_velocity;
            Unk4208f0Path *path;

            if ((object->character_data->model_flags & 0x10) == 0 && (GAMECHAR(object)->flags13c & 0x8000) == 0) {
                terrain_mask |= g_unk00acc314;
            }
            ai_controlled = object->flags1f8 & 0x400;
            if (ai_controlled && object->character_id != g_unk00908850 &&
                (WORLD->area != (area_data_s *)g_unk009c3c74 || GAMECHAR(object)->hover_height != 0.0f)) {
                terrain_mask |= 0x40;
            }
            entry_vertical_velocity = object->velocity.y;
            object->flags130c &= ~8;
            special_path_endpoints = 0;
            path = object->path;
            if (path != NULL && object->path_connection != NULL) {
                if (((object->path->nodes[object->path_connection->node_indices[object->path_direction == 0]].runtime_flags |
                      object->path->nodes[object->path_connection->node_indices[object->path_direction]].runtime_flags) &
                     0x82) != 0) {
                    special_path_endpoints = 1;
                }
            }
            if ((GAMECHAR(object)->flags13c & 0x80) != 0) {
                object->velocity.x = 0.0f;
                object->velocity.z = 0.0f;
                retain_floor = 0;
                shadow_grounding = 1;
            } else if (object->flag1fc_6 == 0 && (CTX_FLAGS(object) & 0x8000) == 0) {
                if (ai_controlled) {
                    if (object->movement_spline_position.spline == NULL && (object->path_flags & 1) != 0 && (object->path_flags & 8) == 0 &&
                        object->character_context != 0x1c && (GAMECHAR(object)->flags13c & 0x40) == 0 &&
                        object->context_target_position == NULL && !special_path_endpoints &&
                        Technos_FindControllingTechno((GAMEOBJECT *)obj) == NULL && (object->flags1fc & 0x40000) == 0 &&
                        !(object->path_connection != NULL && (object->path_connection->original_traversal_flags & g_aiMask) != 0) &&
                        !(object->path_connection != NULL && (object->path_connection->traversal_flags & g_unk00aab1e4) != 0) &&
                        !(object->path_connection != NULL &&
                          (object->path_connection->traversal_flags & LEGO_AIPATHCNX_FULLTERRAIN) != 0) &&
                        (object->character_context != 0x5a || object->context_phase != 0)) {
                        retain_floor = object->flag1fc_4;
                        shadow_grounding = 1;
                    } else {
                        retain_floor = 0;
                        if ((object->flags_ef4 & 0x80) != 0) {
                            shadow_grounding = 1;
                            object->flags_ef4 &= ~0x80;
                        } else {
                            shadow_grounding = object->flag1fc_3;
                        }
                    }
                } else {
                    retain_floor = object->flag1fc_4;
                    if ((object->flags_ef4 & 0x80) != 0) {
                        shadow_grounding = 1;
                        object->flags_ef4 &= ~0x80;
                    } else {
                        shadow_grounding = object->flag1fc_3;
                    }
                }
            } else {
                retain_floor = 0;
                shadow_grounding = 0;
            }

            player_edge_probe = object->player_active != 0 && object->f1498 > 1.25f;

            if (VehicleArea == 0 && object->dead == 0 &&
                (object->ground_flags != 0 || (player_edge_probe && object->character_context == -1 && object->jump_variant_state != 1)) &&
                object->floor_height != 2000000.0f) {
                f32 slope = NuSinApprox(0x471c);
                if (object->surface_normal.y > slope &&
                    (player_edge_probe || (CTX_FLAGS(object) & 0x100000000) != 0 ||
                     (object->character_context == 0x58 &&
                      PushingTowardsAngle(GamePad_InputAngle(obj, (GAMEPAD_s *)object->pad), object->movement_facing_angle) < 0.0f)) &&
                    object->movement_direction_x == 0.0f && object->movement_direction_z == 0.0f &&
                    (object->velocity.x != 0.0f || object->velocity.z != 0.0f)) {
                    test_position.x = object->position.x + FRAMETIME * obj->velocity.x;

                    test_position.y = object->position.y;
                    test_position.z = object->velocity.z * FRAMETIME + object->position.z;
                    floor = GameShadow((GAMEOBJECT *)obj, &test_position, g_unk0081dfe4, terrain_mask | 0x1f);
                    if (floor != 2000000.0f && g_unk009f24b8 > slope) {
                        if (player_edge_probe) {
                            if (object->collision_min_y - floor > 0.2f) {
                                object->velocity.x = object->velocity.z = 0.0f;
                            }
                        } else if (object->floor_height - floor > 0.2f) {
                            object->velocity.x = object->velocity.z = 0.0f;
                        }
                    }
                }
            }

            if (!(object->pad->input_magnitude > 0.0f) && object->character_context != 0x33 &&
                !(object->ground_flags != 0 && object->floor_surface >= 0 && object->floor_surface < 32 &&
                  (SurfaceTypes[object->floor_surface].f0 < 1.0f || Cheats_CheckFlags(0x20000000) != 0)) &&
                AnimSpeedXZ((CHARACTERMODEL_s *)object->character_model, CurrentAnim((ANIMPACKET *)object->anim_packet), NULL, NULL) == 0 &&
                (object->character_data->model_flags & 0x800) == 0) {
                movement_threshold = GAMECHAR(object)->stop_speed * object->origin_scale;
            } else {
                movement_threshold = 0.0f;
            }

            f32 speed_sq =
                object->velocity.x * object->velocity.x + object->velocity.y * object->velocity.y + object->velocity.z * object->velocity.z;
            if ((object->flags_ef0 & 0x80) == 0 && (object->flags_ef4 & 0x400000) != 0 && !special_path_endpoints &&
                object->ai_path_target == 0 && object->player_active == 0 && (object->flags130c & 0x20000000) == 0 &&
                object->jump_variant_state == 0 && object->character_context != 0 && object->character_context != 0x1c &&
                object->floor_surface != 8 && (PickupFlickerFrame >= 2 || (object->flags1f8 & 5) != 0) && (object->ground_flags & 3) != 0 &&
                object->supporting_platform_id == -1 && speed_sq <= movement_threshold * movement_threshold &&
                object->character_context != 0xf && object->character_context != 0x68 && object->character_context != 0xb &&
                (object->flags1418 & 0x1000) == 0 && !(g_unk00933cf0 != -1 && object->character_context == g_unk00933cf0)) {
                object->flags1fc |= 4;
            } else {
                object->flags1fc &= ~4;
            }
            object->contact_count = 0;
            incoming_velocity = object->velocity;
            if ((object->flags1fc & 0x20) != 0 || (object->flags130c & 0x20) != 0 || object->movement_spline_position.spline != NULL ||
                object->move_callback != NULL ||
                (object->character_context == 0xf && (object->context_phase == 1 || object->context_phase == 0)) ||
                (object->character_context == 0x68 && object->context_phase == 1) ||
                (object->character_context == 0x2c && object->context_phase == 0) ||
                (object->character_context == 0x47 && object->action_movement_state == 1)) {
                object->respawn_timer = 0.0f;
                object->flags130c |= 2;
                object->position.x += object->velocity.x * FRAMETIME;
                object->position.y += object->velocity.y * FRAMETIME;
                object->position.z += object->velocity.z * FRAMETIME;
                object->ground_flags = 0;
                object->supporting_platform_id = -1;
                object->contact_material[0] = 0;
            } else if (retain_floor || shadow_grounding || (WORLD->current_level->flags & 0x10) != 0) {
                object->respawn_timer = 0.0f;
                if ((object->flags1fc & 4) == 0) {
                    f32 bottom;

                    object->flags130c |= 2;
                    object->position.x += object->velocity.x * FRAMETIME;
                    object->position.y += object->velocity.y * FRAMETIME;
                    object->position.z += object->velocity.z * FRAMETIME;
                    object->supporting_platform_id = -1;
                    if (shadow_grounding) {
                        if (g_unk009092e0 != 0) {
                            test_position.x = object->collision_position.x;
                            test_position.z = object->collision_position.z;
                            test_position.y = object->initial_position.y > object->collision_position.y ? object->initial_position.y
                                                                                                        : object->collision_position.y;
                            object->floor_height = GameShadow((GAMEOBJECT *)obj, &test_position, g_unk0081dfe4, terrain_mask | 0x1f);
                        } else {
                            object->floor_height =
                                GameShadow((GAMEOBJECT *)obj, &object->collision_position, g_unk0081dfe4, terrain_mask | 0x1f);
                        }
                        object->supporting_platform_id = NewShadowOnPlatform();
                        if (object->floor_height != 2000000.0f) {
                            GetSurfaceInfo((GAMEOBJECT *)obj, 1, object->floor_height);
                        } else {
                            GetSurfaceInfo((GAMEOBJECT *)obj, 0, object->floor_height);
                            FUN_0041d640(obj);
                        }
                        object->is_underwater = UnderWater((GAMEOBJECT *)obj);
                        object->water_intersects = IntersectWater((GAMEOBJECT *)obj);
                        if (object->supporting_platform_id == -1 && object->ground_flags != 0 && object->terrain_platform_id != -1) {
                            object->supporting_platform_id = object->terrain_platform_id;
                        }
                    }
                    bottom = object->character_bottom * object->origin_scale;
                    if (object->floor_height != 2000000.0f && object->position.y + bottom < object->floor_height) {
                        object->position.y = object->floor_height - bottom;
                        object->velocity.y = 0.0f;
                    }
                    object->ground_flags = 0;
                    if (GameObjectNearFloor((GAMEOBJECT *)obj, 1.0f, NULL) != 0) {
                        object->ground_flags |= 2;
                    }
                    if (object->collision_min_y <= object->floor_height) {
                        object->ground_flags |= 1;
                    }
                    if ((object->ground_flags & 1) != 0) {
                        object->contact_count = 1;
                        object->contact_position.x = object->position.x;
                        object->contact_position.y = object->floor_height;
                        object->contact_position.z = object->position.z;
                        object->contact_material[0] = object->floor_surface;
                        if (shadow_grounding) {
                            object->contact_normal = object->surface_normal;
                        } else {
                            object->contact_normal = v010;
                        }
                        object->terrain_impact_speed = -object->velocity.y;
                    } else {
                        object->contact_material[0] = 0;
                    }
                }
            } else {
                i32 excluded_platforms[32];
                excluded_count = 0;
                i32 i;

                if ((object->flags1fc & 4) != 0) {
                    object->velocity.x = object->velocity.y = object->velocity.z = 0.0f;
                } else {
                    nuvec_s movement;
                    i32 object_index;

                    test_position.x = object->position.x;
                    test_position.y = object->character_bottom * object->origin_scale + object->position.y;
                    test_position.z = object->position.z;
                    u32 object_offset = (u32)object - (u32)Obj;
                    object_index = object_offset / sizeof(GAMEOBJECT);
                    nuvec_s *velocity = &object->velocity;
                    NuVecScale(&movement, velocity, FRAMETIME);
                    object->contact_material[0] = 0;
                    object->contact_material[1] = 0;
                    object->contact_material[2] = 0;
                    object->contact_material[3] = 0;

                    if (object->b151d > 0 && object->ground_flags != 0 && (movement.x != 0.0f || movement.z != 0.0f)) {
                        i32 mode = 0;
                        if (VehicleArea != 0 && (object->character_data->model_flags & 0x2000) != 0 &&
                            GAMECHAR(object)->hover_height != 0.0f) {
                            mode = 2;
                        } else if (object->character_context == -1 && object->pad->input_magnitude > 0.0f) {
                            mode = 1;
                        }
                        if (mode != 0) {
                            nuvec_s deflected;
                            Surface_Deflect(&object->surface_normal, &movement, &deflected, mode);
                            if (deflected.y > movement.y) {
                                movement = deflected;
                                if (mode == 1) {
                                    object->flags130c |= 8;
                                }
                            }
                        }
                    }
                    TerrainSetPlatConnectTol((object->character_data->model_flags & 0x800) != 0 ? 0.0f : g_unk009092cc);
                    if ((object->ai_flags & 0x80) != 0) {
                        IgnoreWallSplines = 1;
                    }
                    Impact_0041d890 *records = impact_records;
                    TerrainSetImpactData(records, &impact_count, 8);
                    if ((object->flags_ef0 & 0x1000) != 0) {
                        if (object->character_id == g_unk0090887c) {
                            if (object->ai_goal_speed_mode == 1) {
                                movement_scale = g_unk009086f0 / GAMECHAR(object)->walk_speed;
                            } else if (object->ai_goal_speed_mode == 2) {
                                movement_scale = g_unk009086f0 / GAMECHAR(object)->tiptoe_speed;
                            } else {
                                movement_scale = g_unk009086f0 / GAMECHAR(object)->run_speed;
                            }
                        } else {
                            movement_scale = g_unk009086ec / GAMECHAR(object)->run_speed;
                        }
                        movement.x *= movement_scale;
                        movement.z *= movement_scale;
                    }
                    if (object->excluded_platform_id != -1) {
                        excluded_platforms[excluded_count++] = object->excluded_platform_id;
                    }
                    if (object->platform_id != -1) {
                        excluded_platforms[excluded_count++] = object->platform_id;
                    }
                    if (object->sb54 != -1) {
                        excluded_platforms[excluded_count++] = object->sb54;
                    }
                    if (object->character_context == 0 && object->p1184 != NULL && object->p1184->platform_id != -1) {
                        excluded_platforms[excluded_count++] = object->p1184->platform_id;
                    } else if (object->character_context == 0x58 && object->context_phase == 1 &&
                               ((Blowup_0041d890 *)object->techno)->platform_id != -1 &&
                               (((Blowup_0041d890 *)object->techno)->flagsa0 & 0x800000) != 0) {
                        excluded_platforms[excluded_count++] = ((Blowup_0041d890 *)object->techno)->platform_id;
                    } else if (object->character_context == g_unk00933cfc && object->context_phase == 0 && object->techno != NULL &&
                               ((Blowup_0041d890 *)object->techno)->platform_id != -1) {
                        excluded_platforms[excluded_count++] = ((Blowup_0041d890 *)object->techno)->platform_id;
                    }
                    if (WORLD->shadow_platform_list != NULL && VehicleArea == 0) {
                        i32 player = object->player_active;
                        if (!object->player_active || object->character_context == 0x3d || object->takeover_source != NULL ||
                            object->character_context == 0x3b || (GAMECHAR(object)->flags13c & 0x8040) != 0) {
                            for (i = 0; i < ((CharPlatformSys_0041d890 *)WORLD->shadow_platform_list)->count; i++) {
                                Unk41f150Obj *platform_object =
                                    ((CharPlatformSys_0041d890 *)WORLD->shadow_platform_list)->platforms[i].object;
                                if (platform_object != NULL && ((object->flags_ef4 & 0x80000) == 0 || player)) {
                                    excluded_platforms[excluded_count++] = platform_object->platform_id;
                                }
                            }
                        }
                    }
                    for (i32 i = 0; i < excluded_count; i++) {
                        PlatOnOff(excluded_platforms[i], 0);
                    }

                    if (object->character_context == 0x2b && object->action_movement_state == 2 && object->f97c != 2000000.0f) {
                        NuVecAdd(&test_position, &test_position, &movement);
                        object->lift_clear_state = 0;
                        object->ground_flags = 0;
                    } else {
                        NewTerrainScaleYMask(&test_position, &movement, object->terrain_contact, object_index,
                                             entry_pad->input_magnitude > 0.0f ? 0.0f : movement_threshold * FRAMETIME,
                                             object->collision_radius, object->collision_y_scale, 0, 0, terrain_mask);
                        terrain_moved = 1;
                    }
                    IgnoreWallSplines = 0;
                    if ((object->flags_ef0 & 0x1000) != 0) {
                        movement.x /= movement_scale;
                        movement.z /= movement_scale;
                    }

                    object->supporting_platform_id = NewShadowOnPlatform();
                    object->contact_count = TerrImpact;
                    object->i8c4 = TerrainPlatId();
                    if (object->contact_count != 0 && impact_count > 0) {
                        (*(Impact_0041d890 *)&object->contact_position.x) = impact_records[impact_count - 1];
                        object->terrain_impact_speed = -NuVecDot(&object->contact_normal, &incoming_velocity);
                    } else {
                        object->contact_count = 0;
                    }
                    NuVecScale(&object->velocity, &movement, 1.0f / FRAMETIME);
                    object->position.x = test_position.x;
                    object->position.y = test_position.y - (object->character_bottom * object->origin_scale);
                    object->position.z = test_position.z;
                    if (object->velocity.y == 0.0f && object->terrain_contact[0] == 0 && object->terrain_contact[1] != 0 &&
                        object->ground_flags == 1) {
                        object->terrain_contact[1] = 0;
                        object->velocity.y = -0.01f;
                    }

                    if (object->dead == 0 && object->supporting_platform_id != -1 &&
                        WORLD->current_level != (level_data_s *)g_unk009c3924) {
                        NUMTX *previous = NULL;
                        NUMTX *current = NULL;
                        TerrainPlatGetMtx(object->supporting_platform_id, &previous, &current);
                        if (previous != NULL && current != NULL) {
                            nuvec_s forward;
                            nuvec_s previous_forward;
                            nuvec_s current_forward;
                            i32 previous_heading;
                            i32 current_heading;
                            NUANG rotation;

                            forward.x = 0.0f;
                            forward.y = 0.0f;
                            forward.z = 1.0f;
                            NuVecMtxRotate(&previous_forward, &forward, previous);
                            previous_heading = NuAtan2D(previous_forward.x, previous_forward.z);
                            NuVecMtxRotate(&current_forward, &forward, current);
                            current_heading = NuAtan2D(current_forward.x, current_forward.z);
                            rotation = NuAngSub(current_heading, previous_heading);
                            if (rotation != 0) {
                                object->movement_angle = NuAngAdd(rotation, object->movement_angle);
                                object->facing_angle = NuAngAdd(rotation, object->facing_angle);
                                object->movement_facing_angle = NuAngAdd(rotation, object->movement_facing_angle);
                            }
                        }
                    }
                    if (object->dead == 0) {
                        i32 wall_impact = 0;
                        if (object->contact_count != 0 && (object->flags1fc & 4) == 0 && object->player_active == 0 &&
                            (CTX_FLAGS(object) & 0x8000000000) == 0) {
                            for (i32 i = 0; i < impact_count; i++) {
                                if (impact_records[i].normal.y < 0.707f) {
                                    wall_impact = 1;
                                    break;
                                }
                            }
                        }
                        if (wall_impact) {
                            f32 timer = FRAMETIME + object->respawn_timer;
                            object->respawn_timer = timer;
                        } else {
                            object->respawn_timer -= FRAMETIME;
                            if (object->respawn_timer < 0.0f) {
                                object->respawn_timer = 0.0f;
                            }
                        }
                    }
                }
                floor = (object->flags1fc & 4) == 0 ? GameShadow((GAMEOBJECT *)obj, &object->position, g_unk0081dfe4, terrain_mask | 0x1f)
                                                    : object->floor_height;
                for (i32 i = 0; i < excluded_count; i++) {
                    PlatOnOff(excluded_platforms[i], 1);
                }
                if (floor == 2000000.0f) {
                    object->flags130c &= ~2;
                    if (g_unk009c41a0 != 0) {
                        object->position.x = object->start_position.x;
                        object->position.z = object->start_position.z;
                        object->velocity.x = 0.0f;
                        object->velocity.z = 0.0f;

                        goto stopped_here;
                    }
                } else {
                    object->flags130c |= 2;
                    if (terrain_moved) {
                        f32 top = object->character_top * object->origin_scale + object->position.y;
                        f32 bottom = object->character_bottom * object->origin_scale + object->position.y;
                        if ((top - bottom) * 0.1f + bottom < floor) {
                            f32 height = top - bottom;
                            if (height + floor - top <= height + 0.01f) {
                                f32 grounded_y = floor - object->character_bottom * object->origin_scale;
                                object->position.y = grounded_y;
                            }
                        }
                    }
                }
                if ((object->flags1fc & 4) == 0) {
                    object->floor_height = 2000000.0f;
                    if (floor != 2000000.0f) {
                        object->floor_height = floor;
                        GetSurfaceInfo((GAMEOBJECT *)obj, 1, floor);
                    } else {
                        GetSurfaceInfo((GAMEOBJECT *)obj, 0, floor);
                    }
                    if (object->supporting_platform_id == -1 && object->ground_flags != 0 && object->terrain_platform_id != -1) {
                        object->supporting_platform_id = object->terrain_platform_id;
                    }
                    if ((GAMECHAR(object)->flags13c & 0x8000) == 0 && object->reflection_height == 2000000.0f &&
                        object->terrain_platform_id != -1) {
                        f32 reflection = FindReflectionNoPlatforms(&object->position);
                        if (reflection != 2000000.0f) {
                            object->reflection_height = reflection;
                            object->b151f = 2;
                        }
                    }
                }
            stopped_here:
                object->ground_flags = 0;
                if (object->lift_clear_state != 0) {
                    object->ground_flags = 1;
                }
                if (GameObjectNearFloor((GAMEOBJECT *)obj, 1.0f, NULL) != 0) {
                    object->ground_flags |= 2;
                }
                if (object->ground_flags != 0) {
                    object->flags_ef0 |= 0x8000000;
                }
            }

            if (object->ground_flags != 0 && entry_platform == -1 && object->supporting_platform_id != -1 &&
                object->terrain_platform_id == object->supporting_platform_id && entry_vertical_velocity < 0.0f) {
                if (WORLD->grabber != NULL && ((Grabber_0041d890 *)WORLD->grabber)->platform_id == object->supporting_platform_id) {
                    if (((Grabber_0041d890 *)WORLD->grabber)->timer <= 0.0f) {
                        ((Grabber_0041d890 *)WORLD->grabber)->timer = 0.25f;
                    }
                } else {
                    Unk41f150Obj *owner =
                        (Unk41f150Obj *)CharPlatform_FindObjFromPlatID(WORLD->shadow_platform_list, object->supporting_platform_id);
                    if (owner != NULL && (GAMECHAR(owner)->hover_height > 0.0f || owner->character_context == 0x4b)) {
                        owner->velocity.y += (entry_vertical_velocity * 0.5f);
                    }
                }
            }
            if (object->ground_flags == 0 && entry_platform != -1 && object->supporting_platform_id == -1 &&
                object->terrain_platform_id == entry_platform) {
                if (WORLD->grabber != NULL && ((Grabber_0041d890 *)WORLD->grabber)->platform_id == entry_platform) {
                    if (((Grabber_0041d890 *)WORLD->grabber)->timer <= 0.0f) {
                        ((Grabber_0041d890 *)WORLD->grabber)->timer = 0.25f;
                    }
                } else {
                    Unk41f150Obj *owner = (Unk41f150Obj *)CharPlatform_FindObjFromPlatID(WORLD->shadow_platform_list, entry_platform);
                    if (owner != NULL && (GAMECHAR(owner)->hover_height > 0.0f || owner->character_context == 0x4b)) {
                        owner->velocity.y -= entry_vertical_velocity * 0.5f;
                    }
                }
            }

            if (object->dead != 0) {
                if (object->ground_flags != 0) {
                    object->velocity.y = 0.0f;
                    object->flags1fc |= 4;
                }
                if ((object->flags1fc & 4) == 0) {
                    ApplyGravity((GAMEOBJECT *)obj, NULL, 0.0f, 0.0f, NULL);
                }
            } else {
                u32 held_buttons;
                u32 pressed_buttons;

                if (object->character_context == 0x2b) {
                    if (object->model_draw_result == 0 || object->turn_braking >= 5.0f ||
                        (object->action_movement_state == 2 && object->collision_max_y < object->f97c) ||
                        (object->action_movement_state != 2 && object->ground_flags != 0) ||
                        (object->action_movement_state == 3 && object->contact_count != 0)) {
                        if (object->model_draw_result != 0) {
                            FUN_0043a0b0(obj, 0, 0.0f);
                        }
                        KillPlayer((GAMEOBJECT *)obj, 3, 1, NULL);
                    }
                } else if ((object->flags1fc & 4) == 0 && g_unk00accd60 == 0) {
                    Impact_0041d890 *impacts;
                    i32 count;
                    i32 i;

                    if (impact_count == -1) {
                        impacts = (Impact_0041d890 *)&object->contact_position.x;
                        count = 1;
                    } else {
                        impacts = impact_records;
                        count = impact_count;
                    }
                    if (CannotKill((GAMEOBJECT *)obj) == 0 && object->dead == 0 && (VehicleArea == 0 || object->player_active != 0) &&
                        (object->flags_ef0 & 0x100000) != 0 && (object->flags140c & 0x100000) == 0 && object->character_context != 0x5d) {
                        if (object->contact_count != 0) {
                            for (i = 0; i < count; i++) {
                                i32 surface = impacts[i].material[0];
                                nuvec_s *normal = &impacts[i].normal;
                                if ((u32)surface <= 31) {
                                    if (((object->character_data->model_flags & 0x2000) != 0 ||
                                         (GAMECHAR(object)->flags13c & 0x4000000) != 0) &&
                                        object->ground_layer == 6) {
                                        break;
                                    }
                                    if ((ClimbTypes[surface].flags & 0x80) != 0) {
                                        NewRumble((nupad_s *)object->pad->bound_pad, 0.6f, 0);
                                        NewBuzz((nupad_s *)object->pad->bound_pad, 0.1f, 0);
                                        if (object->shield_scale != 1.0f && CannotKill((GAMEOBJECT *)obj) == 0) {
                                            ObjHitObj(NULL, (GAMEOBJECT *)obj, 1, 0, 0, 1);
                                        }
                                        break;
                                    }
                                    if (FUN_0041d730(surface, obj, &impacts[i].normal.x) != 0) {
                                        break;
                                    }
                                    if ((ClimbTypes[surface].flags & 0x80) != 0) {
                                        NewRumble((nupad_s *)object->pad->bound_pad, 0.6f, 0);
                                        NewBuzz((nupad_s *)object->pad->bound_pad, 0.1f, 0);
                                        if (object->shield_scale != 1.0f && CannotKill((GAMEOBJECT *)obj) == 0) {
                                            ObjHitObj(NULL, (GAMEOBJECT *)obj, 1, 0, 0, 1);
                                        }
                                        break;
                                    }
                                }
                            }
                        } else if ((object->ground_flags & 2) != 0) {
                            i32 surface = object->floor_surface;
                            if ((u32)surface <= 31) {
                                FUN_0041d730(surface, obj, &object->surface_normal.x);
                            }
                        }
                    }
                    if (object->ground_layer == 6 && (GAMECHAR(object)->flags13c & 0x4000000) != 0) {
                        FUN_0041d6c0(obj);
                    }
                    if (CannotKill((GAMEOBJECT *)obj) == 0 && (object->flags140c & 0x100000) == 0 && object->dead == 0 &&
                        object->water_height != 2000000.0f &&
                        (object->ground_layer == 3 || ON_LAND_TRACTOR(object) || (g_unk009359cc[object->ground_layer][0] & 0x20) != 0 ||
                         ((object->character_data->model_flags & 0x2000) == 0 && (GAMECHAR(object)->flags13c & 0x4000000) == 0)) &&
                        NoLayerKill((GAMEOBJECT *)obj) == 0 && object->character_context != 0x5d) {
                        i32 sinking = 0;
                        u32 layer_flags = g_unk009359cc[object->ground_layer][0];
                        if ((((layer_flags & 1) != 0 || ON_LAND_TRACTOR(object)) && object->position.y < object->water_height &&
                             !(VehicleArea != 0 && BonusArea != 0 && GAMECHAR(object)->hover_height > 0.0f) &&
                             (object->player_active != 0 || (object->character_context != 0x47 && object->character_context != 0x46 &&
                                                             object->character_context != 0x6b && object->character_context != 0x6c)))) {
                            sinking = 1;
                        } else if (((layer_flags & 0x20) != 0 && object->collision_max_y > object->water_height &&
                                    (object->player_active != 0 ||
                                     (object->character_context != 0x47 && object->character_context != 0x46 &&
                                      object->character_context != 0x6b && object->character_context != 0x6c)))) {
                            sinking = 1;
                        }
                        if (!sinking) {
                            if ((object->character_data->model_flags & 0x40) == 0 && object->character_id != id_snake &&
                                object->ground_layer == 9 && object->collision_max_y < object->water_height) {
                                if (BonusWinner == -1) {
                                    i32 coins = FUN_0048bf00(obj, 2);
                                    if (coins > 0) {
                                        AddPickups(coins, 0, 0, 0, &object->upper_position, NULL, 2.0f, object->player_index, 1.0f,
                                                   2000000.0f, NULL, 1, 0);
                                    }
                                }
                                FUN_0043a0b0(obj, 1, 2.0f);
                                KillPlayer((GAMEOBJECT *)obj, 3, 1, NULL);
                            }
                        } else {
                            AILOCATOR_s *escape = (AILOCATOR_s *)object->doomed_escape_locator;
                            if (escape != NULL && object->player_active == 0) {
                                if ((object->flags_ef0 & 0x2000) != 0) {
                                    ObjHitObj(NULL, (GAMEOBJECT *)obj, 1, 0, 0, 1);
                                }
                                if (object->dead == 0) {
                                    StartBigJump((GAMEOBJECT *)obj, &((AILOCATOR_s *)object->doomed_escape_locator)->position, 0, 1.0f,
                                                 1.0f, 0, 0);
                                }
                            } else {
                                i32 deadly_surface = 0;
                                i32 doom = 1;
                                if (g_unk009b5598 != 0 && object->ground_layer == 6 && object->floor_surface >= 0 &&
                                    object->floor_surface < 32) {
                                    if ((ClimbTypes[object->floor_surface].flags & 1) != 0) {
                                        deadly_surface = 1;
                                    } else {
                                        if (object->flicker_time <= 0.0f) {
                                            ObjHitObj(NULL, (GAMEOBJECT *)obj, 1, 0, 0, 1);
                                        }
                                        doom = 0;
                                    }
                                }
                                if (doom) {
                                    FUN_0060e310((char *)obj);
                                    Player_ClearContext((GAMEOBJECT *)obj, 1);
                                    object->context_animation = 5;
                                    if (object->character_context != -1) {
                                        i16 animation = object->requested_animation;
                                        if (object->character_model->animations[animation] != NULL) {
                                            object->context_animation = animation;
                                        }
                                    }
                                    object->character_context = 0x2b;
                                    object->jump_variant_state = 0;
                                    object->f97c = object->water_height;
                                    if ((g_unk009359cc[object->ground_layer][0] & 0x20) != 0) {
                                        object->action_movement_state = 3;
                                    } else if (deadly_surface || object->ground_layer == 6) {
                                        object->velocity.y = -0.25f;
                                        object->action_movement_state = 2;
                                        NewBuzz((nupad_s *)object->pad->bound_pad, 0.1f, 0);
                                    } else {
                                        object->action_movement_state = 1;
                                    }
                                    object->turn_braking = 0.0f;
                                    PlayDieSfx((GAMEOBJECT *)obj);
                                    object->current_hp = 0;
                                    if (object->player_active != 0) {
                                        Unk41f150Coins *packet = object->coin_packet;
                                        if (packet != NULL && packet->coins > 0 && BonusWinner == -1) {
                                            i32 coins = FUN_0048bf00(obj, 2);
                                            if (coins > 0) {
                                                AddPickups(
                                                    coins, 0, 0, 0, &object->collision_position, NULL, 2.0f, object->player_index, 1.0f,
                                                    object->water_height != 2000000.0f && (g_unk009359cc[object->ground_layer][0] & 1) != 0
                                                        ? object->water_height
                                                        : 2000000.0f,
                                                    NULL, 1, 0);
                                            }
                                            object->coin_packet->scale = 1.5f;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    object->is_underwater = UnderWater((GAMEOBJECT *)obj);
                    object->water_intersects = IntersectWater((GAMEOBJECT *)obj);
                }

                if (object->water_intersects != 0 && entry_intersects_water == 0 && entry_underwater == 0) {
                    i32 splash = object->character_context == 0 || object->character_context == 0x1f || (CTX_FLAGS(object) & 4) != 0 ||
                                 object->character_context == 0xe || object->character_context == 0xd;
                    if (!splash) {
                        i32 animation = CurrentAnim((ANIMPACKET *)object->anim_packet);
                        splash = animation == 5 || animation == 0x28 || animation == 0x4b || animation == 0x4c;
                    }
                    if (splash) {
                        FUN_004350d0((Object_004350d0 *)obj, &object->collision_position);
                    }
                }
                if (object->model_draw_result != 0 && object->character_context != 0x2c && object->character_context != 0x40) {
                    GameObjectRotation((GAMEOBJECT *)obj, 2);
                }

                held_buttons = object->pad->buttons_held;
                pressed_buttons = object->pad->buttons_pressed;
                if (object->player_active != 0 && (object->flags1fc & 0x100) == 0 && (entry_menu_id != -1 || MiniCutCam == 2)) {
                    object->pad->buttons_held = 0;
                    object->pad->buttons_pressed = 0;
                }
                Tag_Check((GAMEOBJECT *)obj);
                FUN_004b8c70(obj);
                object->character_data->move_fn(obj);
                FUN_004dc920(obj);
                if ((object->character_data->model_flags & 0x200000) == 0) {
                    FUN_005b8cf0((GAMEOBJECT *)obj);
                }
                object->pad->buttons_held = held_buttons;
                object->pad->buttons_pressed = pressed_buttons;
            }

            if ((object->flags140c & 0x100000) == 0 && (Terrain_0041d890 *)CurTerr != NULL && object->dead == 0 &&
                (WORLD->current_level->flags & 0xe0) == 0 && object->position.y < ((Terrain_0041d890 *)CurTerr)->minimum_height - 5.0f) {
                if (object->model_draw_result != 0) {
                    FUN_0043a0b0(obj, 0, 0.0f);
                }
                KillPlayer((GAMEOBJECT *)obj, 3, 1, NULL);
            }
        }
    }

    entry_pad->flags5a &= ~0x16;
    object->i1188 = 0;
    entry_pad->operator_data = NULL;
    NuVecSinCosScale(object->facing_direction, 1.0f, object->movement_angle);
}

i32 Unk_InlineUser_0041d730(i32 idx, GameObject_s *obj, f32 *p) {
    return FUN_0041d730(idx, obj, p);
}

void Unk_InlineUser_0041d6c0(GameObject_s *obj) {
    FUN_0041d6c0(obj);
}

void Unk_InlineUser_0041d640(GameObject_s *obj) {
    FUN_0041d640(obj);
}

struct IdleAnimFlags_0041b660;

struct AnimConfig_00420570 {
    u8 pad0[0xe];
    i8 playback_rate; // 0x0e
};

struct AnimModel_00420570 {
    u8 pad0[0x8];
    AnimConfig_00420570 **animation_configs; // 0x08
    void **animations;                       // 0x0c
};

struct GameCharacter_00420570 {
    u8 pad0[0x54];
    f32 walk_speed; // 0x54
    u8 pad58[0x5c - 0x58];
    f32 backwards_factor; // 0x5c
    u8 pad60[0xf0 - 0x60];
    u32 flagsf0; // 0xf0
};

struct CharacterData_00420570 {
    u8 pad0[0x1c];
    void (*animate_fn)(GameObject_s *); // 0x1c
    u8 pad20[0x24 - 0x20];
    GameCharacter_00420570 *game_character; // 0x24
};

struct Pad_00420570 {
    u8 pad0[0x28];
    f32 f28;
    u8 pad2c[0x34 - 0x2c];
    f32 f34;
};

struct Parity_00420570 {
    u32 : 14;
    u32 parity : 1;
};
struct Unk5a7970Obj;
struct DigObjView;
struct HeadObj;
struct CHEAT_s;
extern i32 g_unk00933cf0;
extern i16 g_unk00908a94;
extern CHEAT_s g_unk00909a54;
extern f32 g_unk0093557c;
i32 Cheat_IsOn(CHEAT_s *cheat);
void FUN_00420080(GameObject_s *obj, i32 flag);
i32 FUN_0059a1c0(Unk5a7970Obj *object, i32 action, f32 *out);
f32 GizDig_GetSpeed(DigObjView *object);
void AddFootSteps(HeadObj *object);
void FUN_005d8e50(GameObject_s *object);
void FUN_005dded0(GameObject_s *object);

// from lb1 batman/unk_0041d1c0.cpp
void FUN_00420570(GameObject_s *obj) {
    f32 mul;
    Pad_00420570 *pad = (Pad_00420570 *)obj->p1114;
    f32 speed_mul = 1.0f;
    f32 sign;
    f32 speed;
    AnimModel_00420570 *model;
    if ((At<u32>(obj, 0x137c) & 0x1000) != 0 || (g_unk00933cf0 != -1 && obj->character_context == g_unk00933cf0)) {
        return;
    }
    FUN_00420080(obj, 0);
    model = (AnimModel_00420570 *)obj->p50;
    At<u16>(obj, 0x40) = At<u16>(obj, 0x3e);
    At<u16>(obj, 0xa00) = At<u16>(obj, 0x9fe);
    if ((obj->flags1f8 & 0x40000) == 0) {
        ((CharacterData_00420570 *)obj->p54)->animate_fn(obj);
    }
    if (obj->s3b6 != -1 && ((obj->s3b6 == 0x1ef && obj->character_context != 0x1c) || obj->requested_anim == obj->s3b6)) {
        obj->requested_anim = obj->s3b8;
    }
    if (model == NULL) {
        return;
    }
    if ((obj->b257 != 0 && At<f32>(obj, 0x14a4) == 0.0f) || obj->b257 == 1) {
        return;
    }
    sign = 1.0f;
    if (obj->b1374_16) {
        sign = -1.0f;
    }
    if (((AnimModel_00420570 *)obj->p50)->animations[obj->idle_anim] != NULL && obj->character_id != g_unk00908a94) {
        if (obj->character_context == 0x4b) {
            speed = pad->f28;
        } else {
            speed = pad->f34;
        }
        if (speed > 0.0f && obj->character_id == id_GONKDROID && Cheat_IsOn(&g_unk00909a54) == 0) {
            speed = ((CharacterData_00420570 *)obj->p54)->game_character->walk_speed;
        }
    } else if ((((CharacterData_00420570 *)obj->p54)->game_character->flagsf0 & 0x100000) != 0) {
        speed = At<f32>(obj, 0x13d0) * obj->velocity.z + At<f32>(obj, 0x13c8) * obj->velocity.x;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = pad->f28;
    }
    if (obj->character_context == 0x2d && obj->context_object != NULL) {
        mul = GizBuildItMul((GAMEOBJECT *)obj);
    } else if (obj->character_context == 0x64 && obj->context_object != NULL) {
        mul = GizDig_GetSpeed((DigObjView *)obj);
    } else if (FUN_0059a1c0((Unk5a7970Obj *)obj, 0xe9, &mul) == 0) {
        mul = 1.0f;
    }
    f32 frames = FRAMETIME * 30.0 * mul;
    f32 seconds = FRAMETIME * mul;
    if ((At<u32>(obj, 0x137c) & 0x8000) != 0 && obj->character_context == 0x26) {
        speed_mul = g_unk0093557c;
    }
    UpdateAnimPacket((CHARACTER_MODEL_LAYERS *)model, (ANIMPACKET *)&obj->anim_time, frames * speed_mul, speed * sign, seconds,
                     ((CharacterData_00420570 *)obj->p54)->game_character->backwards_factor);
    if ((At<u8>(obj, 0x38) & 4) != 0) {
        f32 *time = NULL;
        if (At<u8>(obj, 0x39) != 0) {
            if (At<i16>(obj, 0x3c) == 0x5f) {
                time = &At<f32>(obj, 0x1c);
            }
        } else if (At<i16>(obj, 0x3e) == 0x5f) {
            time = &obj->anim_time;
        }
        if (time != NULL) {
            f32 duration = AnimDuration(obj->character_id, 0x5f, 0.0f, 0.0f, 0);
            i32 count = (i32)(duration / (f64)0.3f);
            if (NuFmod(duration, 3.0f) > 0.15f) {
                count++;
            }
            i32 step = qrand() / (0xffff / count + 1);
            f32 start = ((AnimModel_00420570 *)obj->p50)->animation_configs[0x5f]->playback_rate * 0.3f * step + 1.0f;
            if ((f64)start < NuAnimEndFrame(((AnimModel_00420570 *)obj->p50)->animations[0x5f])) {
                *time = start;
            }
            At<Parity_00420570>(obj, 0x1288).parity = step;
        }
    }
    FUN_005d8e50(obj);
    FUN_005dded0(obj);
    AddFootSteps((HeadObj *)obj);
}

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 padf;              // 0x0f
};

extern i16 g_unk009087b4;

static void FUN_00420a30(GameObject_s *obj, i32 a, i32 *out, i32 b, i32 c, i32 d, i32 *out2) {
    if (a == 0 && b == 0 && c == 0 && d == 0) {
        return;
    }
    if (obj->character_id == g_unk009087b4) {
        *out2 = 0x12;
        *out = 0x12;
    } else if (obj->character_id == id_countdooku && ((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[0x13].active != 0) {
        *out2 = 0x13;
        *out = 0x13;
    } else {
        *out2 = 0x11;
        *out = 0x11;
    }
    if (a != 0) {
        if (obj->character_id == g_unk009087b4) {
            if (obj->b257 != 0) {
                return;
            }
            out[1] = 0x97;
            out[2] = 0x98;
            if (obj->flags1288 & 0x100000) {
                out[3] = 0x98;
            }
        } else {
            if (obj->b257 != 0) {
                return;
            }
            out[1] = 0x8f;
            out[2] = 0x90;
            if (obj->flags1288 & 0x100000) {
                out[3] = 0x90;
            }
        }
    } else if (b != 0) {
        if (obj->b257 != 0) {
            return;
        }
        out[1] = 0x91;
        out[2] = 0x92;
        if (obj->flags1288 & 0x100000) {
            out[3] = 0x92;
        }
    } else if (c != 0) {
        if (obj->b257 != 0) {
            return;
        }
        out[1] = 0x93;
        out[2] = 0x94;
        if (obj->flags1288 & 0x100000) {
            out[3] = 0x94;
        }
    } else {
        if (d == 0 || obj->b257 != 0) {
            return;
        }
        out[1] = 0x95;
        out[2] = 0x96;
        if (obj->flags1288 & 0x100000) {
            out[3] = 0x96;
        }
    }
}

void Unk_InlineUser_00420a30(GameObject_s *obj, i32 a, i32 *out, i32 b, i32 c, i32 d, i32 *out2) {
    FUN_00420a30(obj, a, out, b, c, d, out2);
}

struct ItemType_00420080 {
    u8 pad0[0xc2];
    i16 idle_action;       // 0xc2
    i16 in_action;         // 0xc4
    i16 out_action;        // 0xc6
    i16 shoot_action;      // 0xc8
    i16 shootback_action;  // 0xca
    i16 shootleft_action;  // 0xcc
    i16 shootright_action; // 0xce
    i16 run_action;        // 0xd0
    i16 walk_action;       // 0xd2
    i16 tiptoe_action;     // 0xd4
    i16 jump_action;       // 0xd6
    i16 land_action;       // 0xd8
};

struct Item_00420080 {
    u8 pad0[0x8];
    ItemType_00420080 *type; // 0x08
};

struct Batarang_00420080 {
    u8 pad0[0x7d];
    u8 active; // 0x7d
};
struct Unk5f1330Mid;
struct Unk5f1330Obj;
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *object);
extern i16 g_unk00908aa4;
extern i32 g_unk009b5598;

static inline void SetItemAction_00420080(GameObject_s *object, i16 *out, i16 action) {
    if (action != -1 && ((IdleAnimModel_0041b660 *)object->p50)->animations[action] != NULL) {
        *out = action;
    }
}

// from lb1 batman/unk_0041d1c0.cpp
void FUN_00420080(GameObject_s *obj, i32 flag) {
    Item_00420080 *item;
    Batarang_00420080 *batarang;
    IdleCharacterData_0041b660 *data;
    i32 weapon_idle;
    obj->idle_anim = 1;
    obj->tiptoe_anim = 4;
    obj->walk_anim = 0;
    obj->run_anim = 3;
    obj->in_anim = 0x10;
    obj->out_anim = 0x11;
    obj->shoot_anim = 0x16;
    obj->jump_anim = 6;
    obj->land_anim = 7;
    obj->shootback_anim = 0x5c;
    obj->shootleft_anim = 0x5a;
    obj->shootright_anim = 0x5b;
    if ((At<u32>(obj, 0x137c) & 0x8000) != 0) {
        obj->idle_anim = 0x1a6;
        obj->walk_anim = 0x1a5;
        obj->tiptoe_anim = 0x1a5;
        obj->run_anim = 0x1a5;
    }
    if (obj->character_id == g_unk00908aa4 && obj->b24c == -1) {
        obj->run_anim = 0x1bc;
    }
    if (flag != 0) {
        return;
    }
    item = (Item_00420080 *)PlayerItems_CurrentItem((Unk5f1330Obj *)obj);
    if (item != NULL) {
        SetItemAction_00420080(obj, &obj->idle_anim, item->type->idle_action);
        SetItemAction_00420080(obj, &obj->tiptoe_anim, item->type->tiptoe_action);
        SetItemAction_00420080(obj, &obj->walk_anim, item->type->walk_action);
        SetItemAction_00420080(obj, &obj->run_anim, item->type->run_action);
        SetItemAction_00420080(obj, &obj->jump_anim, item->type->jump_action);
        SetItemAction_00420080(obj, &obj->land_anim, item->type->land_action);
        SetItemAction_00420080(obj, &obj->in_anim, item->type->in_action);
        SetItemAction_00420080(obj, &obj->out_anim, item->type->out_action);
        SetItemAction_00420080(obj, &obj->shoot_anim, item->type->shoot_action);
        SetItemAction_00420080(obj, &obj->shootback_anim, item->type->shootback_action);
        SetItemAction_00420080(obj, &obj->shootleft_anim, item->type->shootleft_action);
        SetItemAction_00420080(obj, &obj->shootright_anim, item->type->shootright_action);
    } else if (g_unk009b5598 != 0) {
        data = (IdleCharacterData_0041b660 *)obj->p54;
        weapon_idle = data->game_character->b1a0 == 0 && (data->model_flags & 0x80) != 0 ? 0x76 : 0x19;
        batarang = (Batarang_00420080 *)obj->p1130;
        if (batarang != NULL && batarang->active != 0) {
            obj->idle_anim = 0x97;
        } else {
            void **animations = ((IdleAnimModel_0041b660 *)obj->p50)->animations;
            if (animations[1] != NULL && animations[weapon_idle] == NULL) {
                obj->idle_anim = 1;
            } else if (animations[weapon_idle] != NULL && animations[1] == NULL) {
                obj->idle_anim = weapon_idle;
            } else if (((obj->flags1288 & 0x40000) != 0 || obj->weapon_state == 1) && animations[weapon_idle] != NULL) {
                obj->idle_anim = weapon_idle;
            }
        }
        if ((obj->weapon_scale == 1.0f || obj->weapon_state == 1) && ((IdleAnimModel_0041b660 *)obj->p50)->animations[0x3f] != NULL) {
            obj->tiptoe_anim = 0x3f;
        }
        if ((obj->weapon_scale == 1.0f || obj->weapon_state == 1) && ((IdleAnimModel_0041b660 *)obj->p50)->animations[0x40] != NULL) {
            obj->walk_anim = 0x40;
        } else if (((IdleAnimModel_0041b660 *)obj->p50)->animations[0x50] != NULL && obj->b1374_16) {
            obj->walk_anim = 0x50;
        }
        if ((obj->weapon_scale == 1.0f || obj->weapon_state == 1) && ((IdleAnimModel_0041b660 *)obj->p50)->animations[0x17] != NULL) {
            obj->run_anim = 0x17;
        }
    }
}

struct CharAnimEnt41e930 {
    i32 f0;
    u32 flags;
};
struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;
void FUN_0041e790(char *obj, i32 arg);

// from lb1 legogame/unk_0041d1c0.cpp
// UpdateCharacterIdle; LB1 has no weapon-idle special case, 0x1598 holds the
// forced default idle (-1 when none).

extern f32 g_unk0093690c;
extern f32 g_unk00936910;
f32 FUN_004b8940(GameObject_s *obj, f32 *out);
extern f32 g_unk0081dfe4;
struct Unk631c30Obj;
i32 FUN_00631c30(Unk631c30Obj *o);
extern f32 g_unk00936908;
extern f32 g_unk00936914;

extern i32 g_unk009cae58;
i32 GetUnk0093618c();
extern u32 g_unk0095f740;
extern u32 g_unk0095f744;
extern u32 g_unk00933148;
extern u32 g_unk0093314c;

extern f32 g_unk00a97bac[2];
extern f32 g_unk00a97b9c[2];
extern u16 g_unk00a96380[2];
extern f32 g_unk00a97b90[2];
extern u16 g_unk00a97b98[2];
extern f32 g_unk0095f780;

struct PlayerObj005a2b30;
f32 FUN_005a2b30(PlayerObj005a2b30 *object);

extern f32 g_unk0093af9c;
extern f32 g_unk00acb6b4[2];
extern u16 g_unk00acb6a0[2];
void FUN_004bc680(GameObject_s *go);
i32 Unk_004d5280(GameObject_s *obj);
i32 FUN_004bcae0(char *o);
void FUN_004ba1a0(GameObject_s *obj);
void FUN_004d1100(struct Unk4d1100Obj *object);

void MovePlayer(GameObject_s *obj);

AREA_DATA *JEDI_ADATA = 0;
AREA_DATA *DOOKU_ADATA = 0;

i32 AnakinGreenSabre(GAMEOBJECT *object) {
    if (FreePlay == 0 && object->id == id_ANAKINPADAWAN && WORLD->area != NULL &&
        (WORLD->area == JEDI_ADATA || WORLD->area == DOOKU_ADATA)) {
        return 1;
    }
    return 0;
}

struct PLAYERITEM_s;
struct PLAYERITEMTYPE_s;

struct BLOWUPREF_s {
    u32 flags;      // 0x00
    u32 plug_flags; // 0x04
};
struct PLAYERITEMPLACE_s;

struct PLAYERITEM_s {
    NULISTLNK link;           // 0x00
    PLAYERITEMTYPE_s *type;   // 0x08
    BLOWUPREF_s id;           // 0x0c
    PLAYERITEMPLACE_s *place; // 0x14
    f32 hold_timer;           // 0x18
    f32 scale;                // 0x1c
    f32 lifetime;             // 0x20
    u8 ammo;                  // 0x24
    u8 b25;                   // 0x25
    u8 state;                 // 0x26
    u8 flags;                 // 0x27
};

struct PLAYERITEMPLACE_s {
    i16 id;    // 0x00
    u16 mask;  // 0x02
    f32 off0;  // 0x04
    f32 off1;  // 0x08
    f32 off2;  // 0x0c
    i32 rot0;  // 0x10
    i32 rot1;  // 0x14
    i32 rot2;  // 0x18
    f32 scale; // 0x1c
    u8 flags;  // 0x20
    u8 pad21;  // 0x21
    u8 pad22;  // 0x22
    u8 pad23;  // 0x23
};

struct PLAYERITEMTYPE_s {
    char name[0x20];              // 0x00
    char bolt_type[0x10];         // 0x20
    u64 flags;                    // 0x30
    f32 hold_time;                // 0x38
    f32 respawn_time;             // 0x3c
    f32 lifetime;                 // 0x40
    nuvec_s shoot_offset;         // 0x44
    PLAYERITEMPLACE_s hold;       // 0x50
    PLAYERITEMPLACE_s putaway[2]; // 0x74
    i16 level_object;             // 0xbc
    i16 throw_action;             // 0xbe
    i16 bash_action;              // 0xc0
    i16 idle_action;              // 0xc2
    i16 in_action;                // 0xc4
    i16 out_action;               // 0xc6
    i16 shoot_action;             // 0xc8
    i16 shootback_action;         // 0xca
    i16 shootleft_action;         // 0xcc
    i16 shootright_action;        // 0xce
    i16 run_action;               // 0xd0
    i16 walk_action;              // 0xd2
    i16 tiptoe_action;            // 0xd4
    i16 jump_action;              // 0xd6
    i16 land_action;              // 0xd8
    i16 sfx_pickup;               // 0xda
    i16 sfx_putdown;              // 0xdc
    i16 sfx_shoot;                // 0xde
    i16 sfx_smash;                // 0xe0
    i16 sfx_update;               // 0xe2
    i16 sfx_putaway;              // 0xe4
    i16 sfx_takeout;              // 0xe6
    i16 sfx_bash;                 // 0xe8
    u16 plug_mask;                // 0xea
    i16 terrain_id;               // 0xec
    u8 max_ammo;                  // 0xee
    u8 bolt_id;                   // 0xef
    i8 rating;                    // 0xf0
    i8 putaway_count;             // 0xf1
    u8 index;                     // 0xf2
    u8 padff;                     // 0xf3
    nuhspecial_s special;         // 0xf4
    i16 gdeb_kill[3];             // 0x100
    i16 pdeb_kill[3];             // 0x106
};

// from lb1 batman/unk_0041d1c0.cpp
extern f32 g_unk00938510;
extern f32 g_unk00938518;
extern f32 g_unk00938514;
extern "C" void FUN_006139f0(char *obj);
extern void (*g_unklb1x00ac9ffc)(char *, numtx_s *, char *, f32);

void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *gobj, i32 object_id, nuhspecial_s *special, i32 locator, i32 second_locator,
                           numtx_s *joints, i32 reflect, u32 layers, numtx_s *rotation, nuvec_s *translation, f32 alpha, f32 scale,
                           i32 extra, numtx_s *out);

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_00420c00(GameObject_s *obj) {
    if (g_unk00935184 != 0) {
        NULISTHDR *list = &obj->items;
        for (PLAYERITEM_s *n = (PLAYERITEM_s *)NuLinkedListGetHead(list); n != 0; n = (PLAYERITEM_s *)NuLinkedListGetNext(list, &n->link)) {
            PLAYERITEMPLACE_s *q = n->place;
            if (n->state == 0) {
                if (!(n->place != 0 ? n->scale == n->place->scale : n->scale == 0.0f)) {
                    q = &n->type->hold;
                }
            }
            if (q != 0) {
                i32 locator = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->item_locators[q->id];
                u8 qflags = q->flags;
                nuvec_s *translation = 0;
                numtx_s rot;
                numtx_s out;
                f32 period;
                if (qflags & 1) {
                    translation = (nuvec_s *)&q->off0;
                }
                numtx_s *rotation = 0;
                if (qflags & 2) {
                    NuMtxSetRotateXYZVU0(&rot, (NUANGVEC *)&q->rot0);
                    rotation = &rot;
                }
                i32 pulse = 0;
                if (n->type->level_object == 0x80) {
                    if (n->lifetime < 1.0f) {
                        period = 0.1f;
                        pulse = 1;
                    } else if (n->lifetime < 3.0f) {
                        period = 0.5f;
                        pulse = 1;
                    }
                } else if ((n->type->flags & 1) != 0 && (n->b25 & 1) == 0 && n->ammo <= 2) {
                    period = n->ammo == 1 ? 0.5f : 1.0f;
                    pulse = 1;
                }
                if (pulse != 0) {
                    f32 s = (NuSinApprox((i32)(NuFmod(GameTimer.time_elapsed_mod_seconds, period) / period * 65536.0f)) + 1.0f) * 0.5f;
                    f64 r = 1.0f - s;
                    f64 d = s;
                    g_unk00938510 = d + s + r;
                    g_unk00938518 = r + s * 0.5f;
                    g_unk00938514 = r + s * 0.5f;
                    FUN_006139f0((char *)obj);
                }
                DrawObjectOnCharacter(WORLD, obj, -1, &n->type->special, locator, -1, &obj->locator_matrices[0], 0, obj->u14e8, rotation,
                                      translation, 1.0f, n->scale, 1, &out);
                if (g_unklb1x00ac9ffc != 0) {
                    g_unklb1x00ac9ffc((char *)obj, &out, (char *)n->type, n->lifetime);
                }
                if (pulse != 0) {
                    FUN_006139f0((char *)obj);
                }
                if ((n->type->flags & 1) != 0 && n->state == 2) {
                    NuVecMtxTransform(&obj->hand_position, &n->type->shoot_offset, &out);
                }
            }
        }
    }
}

void Unk_InlineUser_00420c00(GameObject_s *obj) {
    FUN_00420c00(obj);
}

// How far the hover pose of animation 0x5e is blended in: up, held and down again.
static f32 FUN_00420f00(GameObject_s *obj) {
    if (((GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->movement_type == 9) {
        f32 *frame = AnimPlaying((struct animpacket_s *)&obj->anim_time, 0x5e, 1, 0);
        if (frame != 0 && *frame >= 18.0f && *frame <= 65.0f) {
            if (*frame <= 27.0) {
                return (f32)((*frame - 18.0) / 9.0);
            }
            if (*frame < 55.0) {
                return 1.0f;
            }
            return (f32)(1.0 - (*frame - 55.0) / 10.0);
        }
    }
    return 0.0f;
}

f32 Unk_InlineUser_00420f00(GameObject_s *obj) {
    return FUN_00420f00(obj);
}

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_00420fd0(GameObject_s *obj, i32 reflect) {
    GAMECHARACTERDATA_s *ch = ((struct GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character);
    i32 idx = ch->shield_locator;
    nuvec_s s;
    if (obj->shield_hitpoints == 0 && (*(u8 *)&ch->grapple_gun_locator) > 0 && obj->f119c > 0.0f) {
        if ((GameTimer.update_count & 3) >= 2) {
            return;
        }
        s.x = 1.0f;
    } else {
        if (obj->f1198 <= 0.0f) {
            return;
        }
        s.x = obj->f1198;
    }
    numtx_s m;
    s.y = s.z = s.x;
    NuMtxSetScale(&m, &s);
    if (idx != -1 && obj->p50->points_of_interest[idx] != 0) {
        NuMtxTranslate(&m, (nuvec_s *)&obj->locator_matrices[idx].m30);
    } else {
        NuMtxTranslate(&m, &obj->collision_position);
    }
    Draw3DObjectMtx(0, obj->f119c > 0.0f ? 0x9a : 0x99, &m);
    if (reflect != 0) {
        numtx_s r;
        if (MatrixReflection(&m, obj->reflection_enabled, obj->f14ac, ((struct level_data_s *)WORLD->current_level)->reflection_y, &r) !=
            0) {
            NuRndrStartReflectionRender(0);
            Draw3DObjectMtx(0, obj->f119c > 0.0f ? 0xbd : 0xbc, &r);
            NuRndrEndReflectionRender();
        }
    }
}

void Unk_InlineUser_00420fd0(GameObject_s *obj, i32 reflect) {
    FUN_00420fd0(obj, reflect);
}

struct LevelObject_00421440 { // size 0x10
    u8 pad0[0xe];
    u8 active; // 0x0e
    u8 padf;
};

struct Level_00421440 {
    u8 pad0[0xd0];
    f32 reflection_scale; // 0xd0
};

struct World_00421440 {
    u8 pad0[0x12c];
    Level_00421440 *level; // 0x12c
    u8 pad130[0x2ad0 - 0x130];
    LevelObject_00421440 *level_objects; // 0x2ad0
};

struct Model_00421440 {
    u8 pad0[0x14];
    void *locators[16]; // 0x14
};

struct GlowCharacter_00421440 {
    u8 pad0[0xf8];
    u32 flagsf8;
    u8 padfc[0x198 - 0xfc];
    i8 locator; // 0x198
};

struct GlowData_00421440 {
    i32 name_id;
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 0x8];
    GlowCharacter_00421440 *game_character; // 0x24
};

// from lb1 batman/unk_0041d1c0.cpp
void FUN_00421440(GameObject_s *obj, i32 reflect) {
    GlowCharacter_00421440 *character = ((GlowData_00421440 *)obj->p54)->game_character;
    i32 locator = character->locator;
    i32 model;
    i32 reflection_model;
    numtx_s matrix;
    numtx_s reflected;
    nuvec_s scaling;
    nuvec_s pre_scale;

    if (locator == -1 || ((Model_00421440 *)obj->p50)->locators[locator] == NULL) {
        return;
    }
    model = -1;
    if ((((GlowData_00421440 *)obj->p54)->model_flags & 0x40) != 0) {
        model = 0x19;
        scaling.x = scaling.y = scaling.z = At<f32>(obj, 0x11a0) * At<f32>(obj, 0xa8);
        NuMtxSetScale(&matrix, &scaling);
        NuMtxRotateYInline((f32 *)&matrix, obj->movement_angle + 0x8000);
        matrix.m30 = obj->locator_matrices[locator].m30;
        matrix.m31 = obj->locator_matrices[locator].m31;
        matrix.m32 = obj->locator_matrices[locator].m32;
        if (obj->ground_layer == 9 && matrix.m31 < obj->water_height) {
            matrix.m31 = obj->water_height;
        }
    } else {
        if ((character->flagsf8 & 0x200) != 0) {
            model = 0xe;
        }
        matrix = obj->locator_matrices[locator];
        if (At<f32>(obj, 0x11a0) != 1.0f) {
            pre_scale.z = At<f32>(obj, 0x11a0);
            pre_scale.x = pre_scale.y = pre_scale.z;
            NuMtxPreScale(&matrix, &pre_scale);
        }
        if (model == -1) {
            return;
        }
    }
    if (((World_00421440 *)WORLD)->level_objects[model].active != 0) {
        NuSpecialDrawAt((struct nuhspecial_s *)&((World_00421440 *)WORLD)->level_objects[model], &matrix);
        reflection_model = LevelObject_GetReflection(model);
        if (reflection_model != -1 && ((World_00421440 *)WORLD)->level_objects[reflection_model].active != 0 && reflect != 0 &&
            MatrixReflection(&matrix, obj->reflection_enabled, obj->f14ac, ((World_00421440 *)WORLD)->level->reflection_scale,
                             &reflected) != 0) {
            NuRndrStartReflectionRender(0);
            NuSpecialDrawAt((struct nuhspecial_s *)&((World_00421440 *)WORLD)->level_objects[reflection_model], &reflected);
            NuRndrEndReflectionRender();
        }
    }
}

struct ANIMPACKET_s;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    }; // 0x00

    union {
        f32 previous_time;
        f32 field_0x04;
    }; // 0x04

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    }; // 0x10

    union {
        f32 blend_target_time;
        f32 time2;
    }; // 0x14

    u8 pad18[0x20 - 0x18];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u8 pad24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    }; // 0x38

    union {
        i16 requested_animation;
        i16 field_0x3a;
    }; // 0x3a

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f;              // 0x3f
    u8 event_mask;            // 0x40
    u8 pad_0x41;              // 0x41

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};

f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_004216d0(i32 locator, GameObject_s *obj, i32 model, i32 reflect) {
    nuvec_s scaling;
    numtx_s matrix;
    numtx_s reflected;
    f32 *frame;
    i32 extra_model;
    f32 end;
    f32 start;
    f32 marker;
    if (((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].active == 0 || locator == -1 ||
        obj->p50->points_of_interest[locator] == 0) {
        return;
    }
    frame = AnimPlaying((struct animpacket_s *)(ANIMPACKET_s *)&obj->anim_time, obj->context_animation, 1, 0);
    if (frame == 0) {
        return;
    }
    end = NuAnimEndFrame(obj->p50->animations[obj->context_animation]);
    start = AnimListFrame(obj->p50, obj->context_animation, 0);
    if (start >= end) {
        return;
    }
    if (start < 1.0f) {
        start = 1.0f;
    }
    if (*frame < start) {
        return;
    }
    marker = AnimListFrame(obj->p50, obj->context_animation, 1);
    if (marker <= start) {
        return;
    }
    if (end < marker) {
        marker = end;
    }
    if (*frame < marker) {
        scaling.x = (*frame - start) / (marker - start);
    } else {
        scaling.x = 1.0f;
    }
    scaling.y = scaling.z = scaling.x;
    matrix = obj->locator_matrices[locator];
    if (model == 0x120) {
        extra_model = 0x121;
        NuMtxPreRotateY(&matrix, obj->start_angle);
    } else {
        extra_model = -1;
    }
    NuMtxPreScale(&matrix, &scaling);
    NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].special, &matrix);
    if (extra_model != -1 && ((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].active != 0) {
        NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].special, &matrix);
    }
    if (reflect != 0 && MatrixReflection(&matrix, obj->reflection_enabled, obj->f14ac,
                                         ((struct level_data_s *)WORLD->current_level)->reflection_y, &reflected) != 0) {
        NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].special, &reflected);
        if (extra_model != -1 && ((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].active != 0) {
            NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].special, &matrix);
        }
    }
}

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_00421a20(i32 locator, GameObject_s *obj, i32 model, i32 reflect) {
    nuvec_s scaling;
    numtx_s matrix;
    numtx_s reflected;
    f32 *frame;
    i32 extra_model;
    f32 end;
    f32 start;
    f32 fade_start;
    f32 fade_end;
    if (((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].active == 0 || locator == -1 ||
        obj->p50->points_of_interest[locator] == 0) {
        return;
    }
    frame = AnimPlaying((struct animpacket_s *)(ANIMPACKET_s *)&obj->anim_time, obj->context_animation, 1, 0);
    if (frame == 0) {
        return;
    }
    end = NuAnimEndFrame(obj->p50->animations[obj->context_animation]);
    start = AnimListFrame(obj->p50, obj->context_animation, 0);
    if (start >= end) {
        return;
    }
    if (start < 1.0f) {
        start = 1.0f;
    }
    if (*frame < start) {
        return;
    }
    fade_start = AnimListFrame(obj->p50, obj->context_animation, 1);
    if (fade_start <= start) {
        return;
    }
    fade_end = AnimListFrame(obj->p50, obj->context_animation, 2);
    if (fade_end < fade_start) {
        fade_end = fade_start;
    }
    if (end < fade_start) {
        fade_start = end;
    }
    if (end < fade_end) {
        fade_end = end;
    }
    if (*frame <= fade_start) {
        scaling.x = 1.0f;
    } else {
        if (!(*frame < fade_end) || !(fade_start < fade_end)) {
            return;
        }
        scaling.x = 1.0f - (*frame - fade_start) / (fade_end - fade_start);
    }
    scaling.y = scaling.z = scaling.x;
    matrix = obj->locator_matrices[locator];
    if (model == 0x120) {
        extra_model = 0x121;
        NuMtxPreRotateY(&matrix, obj->start_angle);
    } else {
        extra_model = -1;
    }
    NuMtxPreScale(&matrix, &scaling);
    NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].special, &matrix);
    if (extra_model != -1 && ((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].active != 0) {
        NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].special, &matrix);
    }
    if (reflect != 0 && MatrixReflection(&matrix, obj->reflection_enabled, obj->f14ac,
                                         ((struct level_data_s *)WORLD->current_level)->reflection_y, &reflected) != 0) {
        NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].special, &reflected);
        if (extra_model != -1 && ((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].active != 0) {
            NuSpecialDrawAt(&((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[extra_model].special, &matrix);
        }
    }
}

extern "C" i32 StartupGameFlag0;

static void FUN_00421df0(GameObject_s *obj, i32 reflect) {
    i32 model = obj->context_model;
    i32 locator;
    u16 angle = 0;
    nuvec_s scaling;
    numtx_s matrix;
    numtx_s reflected;
    scaling.x = scaling.y = scaling.z = obj->context_scale;
    if (StartupGameFlag0 != 0) {
        angle = obj->movement_angle + 0x8000;
        locator = obj->context_locator;
    } else {
        locator = ((GAMECHARACTERDATA_s *)((CHARACTERDATA *)obj->p54)->game_character)->hand_locators[0];
    }
    if (obj->character_context == 0x5d && ((struct LEVEL_OBJECT_RUNTIME_s *)WORLD->level_objects)[model].active != 0 && locator != -1 &&
        obj->p50->points_of_interest[locator] != 0) {
        NuMtxSetTranslation(&matrix, (nuvec_s *)&obj->locator_matrices[locator].m30);
        NuMtxPreRotateY(&matrix, angle);
        NuMtxPreScale(&matrix, &scaling);
        Draw3DObjectMtx(0, model, &matrix);
        if (reflect != 0 && MatrixReflection(&matrix, obj->reflection_enabled, obj->f14ac,
                                             ((struct level_data_s *)WORLD->current_level)->reflection_y, &reflected) != 0) {
            NuRndrStartReflectionRender(0);
            Draw3DObjectMtx(0, model, &reflected);
            NuRndrEndReflectionRender();
        }
    }
}

void Unk_InlineUser_00421df0(GameObject_s *obj, i32 reflect) {
    FUN_00421df0(obj, reflect);
}

void Unk_InlineUser_00421a20(i32 locator, GameObject_s *obj, i32 model, i32 reflect) {
    FUN_00421a20(locator, obj, model, reflect);
}

void Unk_InlineUser_004216d0(i32 locator, GameObject_s *obj, i32 model, i32 reflect) {
    FUN_004216d0(locator, obj, model, reflect);
}

struct LevelObject_004211a0 { // size 0x10
    u8 pad0[0xe];
    u8 active; // 0x0e
    u8 padf;
};

struct Level_004211a0 {
    u8 pad0[0xd0];
    f32 reflection_scale; // 0xd0
};

struct World_004211a0 {
    u8 pad0[0x12c];
    Level_004211a0 *level; // 0x12c
    u8 pad130[0x2ad0 - 0x130];
    LevelObject_004211a0 *level_objects; // 0x2ad0
};

struct GameCharacter_004211a0 {
    u8 pad0[0x128];
    u32 thrust_locators; // 0x128
};

struct CharacterData_004211a0 {
    u8 pad0[0x24];
    GameCharacter_004211a0 *game_character; // 0x24
};

struct Model_004211a0 {
    u8 pad0[0x14];
    void *locators[16]; // 0x14
};

// from lb1 batman/unk_0041d1c0.cpp
void FUN_004211a0(GameObject_s *obj, i32 reflect) {
    f32 *noise_scale = &obj->thrust_effect_scale;
    i32 locator;
    i32 effect_index;
    if (((World_004211a0 *)WORLD)->level_objects[0xa1].active != 0 && ((World_004211a0 *)WORLD)->level_objects[0xa2].active != 0) {
        effect_index = 0;
        for (locator = 0; locator < 16; ++locator) {
            f32 ratio;
            nuvec_s scaling;
            numtx_s matrix;
            numtx_s reflected;
            i32 first;
            i32 second;
            if ((((CharacterData_004211a0 *)obj->p54)->game_character->thrust_locators & (1 << locator)) == 0 ||
                ((Model_004211a0 *)obj->p50)->locators[locator] == NULL) {
                continue;
            }
            ratio = (f32)((f64)obj->thrust_noise[effect_index++] / 255.0);
            scaling.x = (f32)(((f64)ratio - 0.5) * 0.5 * *noise_scale + *noise_scale);
            if (scaling.x <= 0.0f) {
                continue;
            }
            scaling.y = scaling.z = scaling.x;
            matrix = obj->locator_matrices[locator];
            NuMtxPreScale(&matrix, &scaling);
            Draw3DObjectMtx(0, 0xa1, &matrix);
            Draw3DObjectMtx(0, 0xa2, &matrix);
            if (reflect != 0 && MatrixReflection(&matrix, obj->reflection_enabled, obj->f14ac,
                                                 ((World_004211a0 *)WORLD)->level->reflection_scale, &reflected) != 0) {
                first = LevelObject_GetReflection(0xa1);
                if (((World_004211a0 *)WORLD)->level_objects[first].active == 0) {
                    first = 0xa1;
                }
                second = LevelObject_GetReflection(0xa2);
                if (((World_004211a0 *)WORLD)->level_objects[second].active == 0) {
                    second = 0xa1;
                }
                NuRndrStartReflectionRender(0);
                Draw3DObjectMtx(0, first, &matrix);
                Draw3DObjectMtx(0, second, &matrix);
                NuRndrEndReflectionRender();
            }
        }
    }
}

f32 ComplexShadowBase = 25.0f;

void ConfigureComplexShadow(GAMEOBJECT *object) {
    NUVEC direction;
    f32 distance;
    if (object != NULL) {
        direction.x = 65536.0f;
        direction.y = object->collision_position.y;
        direction.z = object->floor_height - 0.1f;
    } else {
        direction.x = 0.0f;
        direction.y = -ComplexShadowBase * 0.25;
        direction.z = 0.0f;
    }
    distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&direction, 0x17000000u, distance, distance);
}

struct ModelListEntry_00422040 { // size 0x4
    i16 id;
    u8 b2;
    u8 b3;
};

struct LoadedModel_00422040 {
    u8 pad0[0x3];
    u8 loaded; // 0x03
};

struct LevelObject_00422040 { // size 0x10
    u8 pad0[0xe];
    u8 active; // 0x0e
    u8 padf;
};

struct World_00422040 {
    u8 pad0[0x2ad0];
    LevelObject_00422040 *level_objects; // 0x2ad0
};

struct LevelObjectType_00422040 { // size 0x8
    u8 type;
    u8 pad1[0x3];
    char *name; // 0x04
};
struct ICONLISTENT_s;
extern i32 g_unk00937004;
extern i32 g_unk00937304;
extern i32 g_unk00909304;
extern i32 g_unk00909308;
extern i32 g_unk00a8f1b8;
extern i32 g_unk00a8f1bc;
extern EXTRAMODEL_s *g_unk00908700;
extern LevelObjectType_00422040 g_unk0090a928[];
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count, EXTRAMODEL_s *extra, i16 *out, i32 max);
void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buffer, VARIPTR buffer_end, i32 area_models, void *a,
                            i32 *b, i32 c);
void IconScenes_Load(ICONLISTENT_s *list, i32 unused, VARIPTR *buf_a, VARIPTR *buf_end);

// from lb1 batman/unk_0041d1c0.cpp
void FUN_00422040(BGPROCINFO *proc) {
    ModelListEntry_00422040 models[5] = {{(i16)g_unk00937004, 1, 0}, {-1}, {-1}, {-1}, {-1}};
    i16 extra[4];
    i32 first = models[0].id;
    i32 count;
    i32 i;
    struct NUGSCN_s *scene;
    LoadedModel_00422040 *model;
    count = 1;
    ExtraModels_MakeList((APICHARACTERMODELLIST_s *)models, 1, g_unk00908700, extra, 4);
    for (i = 0; extra[i] != -1; i++) {
        models[count].id = extra[i];
        models[count].b2 = 1;
        count++;
    }
    models[count].id = -1;
    g_unk00a8f1b8 = 1;
    g_unk00a8f1bc = g_unk00937304 == 0;
    APILoadCharacterModels((APICHARACTERMODELLIST_s *)models, 0, &characterbuffer_ptr, characterbuffer_end, g_unk00909304, NULL, NULL, 0);
    IconScenes_Load((ICONLISTENT_s *)models, 0, &characterbuffer_ptr, &characterbuffer_end);
    scene = IconScene_FindById(first);
    if (scene != NULL) {
        for (i = 0; i < LEVELOBJECTCOUNT; i++) {
            if (g_unk0090a928[i].type == 3 && ((World_00422040 *)WORLD)->level_objects[i].active == 0 &&
                NuSpecialFind(scene, (struct nuhspecial_s *)&((World_00422040 *)WORLD)->level_objects[i], g_unk0090a928[i].name, 1) != 0) {
                ((World_00422040 *)WORLD)->level_objects[i].active = 1;
            }
        }
    }
    model = (LoadedModel_00422040 *)APICharacterLoaded(models[0].id);
    if (model != NULL) {
        model->loaded = 1;
        g_unk00909308 = g_unk00937004;
    } else {
        g_unk00909308 = g_unk00937004;
    }
    g_unk00937004 = -1;
}

struct LevelIndex_004222e0 {
    u8 pad0[0x62];
    i16 index; // 0x62
};

struct AreaFlags_004222e0 {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct World_004222e0 {
    u8 pad0[0x12c];
    LevelIndex_004222e0 *level; // 0x12c
    AreaFlags_004222e0 *area;   // 0x130
};

struct DoorPosition_004222e0 {
    u8 pad0[0xd4];
    nuvec_s position; // 0xd4
};

struct CharacterData_004222e0 { // size 0x48
    i32 name_id;
    u32 model_flags; // 0x04
    u8 pad8[0x14 - 0x8];
    u16 animation_count; // 0x14
    u8 pad16[0x48 - 0x16];
};

// Whether the door of this world that leads to the level is within radius.
static i32 FUN_00422270(LevelIndex_004222e0 *level, nuvec_s *position, f32 radius) {
    DoorPosition_004222e0 *door;
    if (level != NULL) {
        door = (DoorPosition_004222e0 *)Door_FindByIndex(WORLD, -1, level->index, position);
        if (door != NULL && NuVecDistSqr(&door->position, position, NULL) < radius * radius) {
            return 1;
        }
    }
    return 0;
}

extern "C" i32 PCDisplaySceneList;
extern i32 g_unk009c41b0;
extern i32 g_unk00915eb0;
extern i32 g_unk00937004;
extern i32 g_unk00909308;
extern f32 g_unk0090930c;
extern i16 **g_unk00ace860;
extern i16 **g_unk00ace864;
extern u32 g_unk00ace85c;

extern f32 g_unk00995670;
extern LevelIndex_004222e0 *g_unk009c3858;
extern LevelIndex_004222e0 *g_unk009c385c;
extern LevelIndex_004222e0 *g_unk009c3860;
char *FUN_006016e0(u32 mask);
i32 FUN_00601770(u32 mask, u8 *list, i32 flag);
void FUN_00422040(BGPROCINFO *proc);

// from lb1 batman/unk_0041d1c0.cpp
void FUN_004222e0(void) {
    i32 ids[0x154];
    nuvec_s position;
    i32 pick;
    i32 count;
    i32 i;
    i32 need;
    i32 menu = GetMenuID();
    if (menu == 0xd || menu == 0x11 || menu == 0x12 || menu == 0x13 || menu == 0x10) {
        return;
    }
    if (g_unk009c41b0 != 0 || g_unk00915eb0 == 0) {
        return;
    }
    if (g_unk00937004 != -1 || g_unk00909308 != -1) {
        return;
    }
    if (bgGetProcActive() != 0) {
        g_unk0090930c = 0.1f;
        return;
    }
    if (g_unk0090930c > 0.0f) {
        g_unk0090930c = g_unk0090930c - FRAMETIME;
        return;
    }
    if (PCDisplaySceneList > 0xfd) {
        return;
    }
    if (((World_004222e0 *)WORLD)->area != NULL && (((World_004222e0 *)WORLD)->area->flags & 0x40) != 0) {
        if (Players_AveragePos(&position, NULL) == 0) {
            return;
        }
        if (((World_004222e0 *)WORLD)->level == g_unk009c3860) {
            return;
        }
        if (((World_004222e0 *)WORLD)->level == g_unk009c3858) {
            if (FUN_00422270(g_unk009c385c, &position, 5.0f) != 0) {
                return;
            }
            if (FUN_00422270(g_unk009c3860, &position, 6.0f) != 0 && APICharacterLoaded(g_unk00908818) != NULL &&
                APICharacterLoaded(g_unk0090881c) != NULL) {
                // Filler: both ways return, which keeps a copy of the function's end here; the original isn't known.
                if (menu != 0) {
                    return;
                }
                return;
            }
        } else if (((World_004222e0 *)WORLD)->level == g_unk009c385c) {
            if (FUN_00422270(g_unk009c3858, &position, 6.0f) != 0) {
                return;
            }
        }
    }
    i32 end = *(i32 *)&characterbuffer_end;
    f64 ratio = (f64)(end - *(i32 *)&characterbuffer_base) / 7077888.0;
    need = (i32)(ratio * -1048576.0);
    if (end - *(i32 *)&characterbuffer_ptr < (i32)((0x3ff - need) & 0xfffffc00)) {
        return;
    }
    count = 0;
    if (g_unk00ace860 != NULL) {
        for (i = 0; g_unk00ace860[i] != NULL; i++) {
            i32 id = *g_unk00ace860[i];
            if (id != -1 && APICharacterLoaded(id) == NULL) {
                ids[0] = id;
                pick = 0;
                goto load;
            }
        }
    }
    if (g_unk00ace85c != 0) {
        u32 bit = 1;
        for (i = 0; i < 0x20; i++, bit <<= 1) {
            if ((g_unk00ace85c & bit) != 0 && FUN_006016e0(bit) == NULL) {
                i32 id = FUN_00601770(bit, NULL, 1);
                if (id != -1) {
                    ids[0] = id;
                    pick = 0;
                    goto load;
                }
            }
        }
    }
    if (g_unk00ace864 != NULL) {
        for (i = 0; g_unk00ace864[i] != NULL; i++) {
            i32 id = *g_unk00ace864[i];
            if (id != -1 && APICharacterLoaded(id) == NULL) {
                ids[0] = id;
                pick = 0;
                goto load;
            }
        }
    }
    for (i = 0; i < CHARCOUNT; i++) {
        if (i != id_destroyer && (((CharacterData_004222e0 *)CDataList)[i].model_flags & 0x4002000) == 0 && APICharacterLoaded(i) == NULL &&
            ((CharacterData_004222e0 *)CDataList)[i].animation_count + apicharsys->loaded_animation_count <=
                apicharsys->animation_capacity &&
            Collection_Got(i) != 0) {
            ids[count] = i;
            count++;
        }
    }
    if (count <= 0) {
        return;
    }
    pick = count > 1 ? qrand() / (0xffff / count + 1) : 0;
load:
    g_unk00937004 = ids[pick];
    g_unk00995670 = 0.0f;
    bgPostRequest(FUN_00422040, NULL, NULL, 0);
}

i32 Unk_InlineUser_00422270(LevelIndex_004222e0 *level, nuvec_s *position, f32 radius) {
    return FUN_00422270(level, position, radius);
}

struct Unk426270Ent {
    i16 id;
    u8 flag;
    u8 pad3;
};

extern i32 g_unk00963c54;
extern i32 g_unk00a94750;
extern i32 g_unk00963fc4;
extern i32 g_unk00a9474c;

extern i32 g_unk0093693c;

extern EXTRAMODEL *g_unk009363ac;

struct Unk426270Sc {
    u8 type;
    char pad1[3];
    char *name;
};

extern Unk426270Sc g_unk00938378[];

struct Unk426270Spec {
    u8 special[0xe];
    u8 found;
    u8 padf;
};

struct Unk426270Model {
    char pad0[3];
    u8 loaded;
};

extern i32 g_unk00936940;
void Unk_0061f120(i32 idx);

GAMEOBJECT *GetOtherActivePlayer(GAMEOBJECT *object) {
    GAMEOBJECT *other;
    if (object == Player[0]) {
        other = Player[1];
    } else if (object == Player[1]) {
        other = Player[0];
    } else {
        return NULL;
    }
    if (other != NULL && (other->flags_1fc_word & APIOBJECT_FLAG_PLAYER_ACTIVE) != 0) {
        return other;
    }
    return NULL;
}

struct Suit_004227a0 {
    u8 pad0[0xc];
    u32 flags; // 0x0c
    u8 pad10[0x18 - 0x10];
    u32 layer_mask; // 0x18
};

struct GameCharacter_004227a0 {
    u8 pad0[0x118];
    u32 layer_mask_118; // 0x118
    u8 pad11c[0x19e - 0x11c];
    i8 layer_19e;
    i8 layer_19f;
    u8 pad1a0[0x1a6 - 0x1a0];
    i8 layer_1a6;
};

struct CharacterData_004227a0 {
    u8 pad0[0x24];
    GameCharacter_004227a0 *game_character; // 0x24
};
struct LEVELDATA_s;

struct World_004227a0 {
    u8 pad0[0x12c];
    LEVELDATA_s *level; // 0x12c
};
struct Unk5e76b0Obj;
extern LEVELDATA_s *g_unk009c3938;
extern i16 g_unk00908ab0;
extern i16 g_unk00908708;
extern "C" i16 ID_DEFAULTCHARACTER_B;
extern i16 g_unk00908a30;
i32 FUN_005c9ed0(Unk5e76b0Obj *object);
i32 FUN_004b7670(GameObject_s *object);

static inline u32 LayerMask_004227a0(i32 layer) {
    return layer != -1 ? 1 << layer : 0;
}

u32 FUN_004227a0(u32 mask, GameObject_s *object) {
    GameCharacter_004227a0 *character = ((CharacterData_004227a0 *)object->p54)->game_character;
    u32 mask_1a6 = LayerMask_004227a0(character->layer_1a6);
    u32 mask_19e = LayerMask_004227a0(character->layer_19e);
    u32 mask_19f = LayerMask_004227a0(character->layer_19f);
    Suit_004227a0 *suit;
    u32 hidden;
    if (At<i32>(object, 0x14d8) != 0 || object->character_context == 0x61) {
        mask &= ~mask_19e & ~mask_19f;
    }
    if (((World_004227a0 *)WORLD)->level == g_unk009c3938 && (At<u32>(object, 0x1370) & 0x20000000) != 0 &&
        object->character_id == g_unk00908ab0) {
        mask &= ~mask_19f;
    }
    if (mask_19e != 0 && FUN_005c9ed0((Unk5e76b0Obj *)object) != 0) {
        mask |= mask_19e;
    }
    suit = (Suit_004227a0 *)object->p112c;
    if (suit != NULL) {
        if ((suit->flags & 0x200) != 0) {
            mask &= ~mask_1a6;
        }
        if (object->character_id == g_unk00908708 || object->character_id == ID_DEFAULTCHARACTER_B) {
            mask = suit->layer_mask;
        }
    }
    if (object->character_id == g_unk00908a30) {
        if (FUN_004b7670(object) != 0) {
            mask |= 1 << g_unk009093d0;
        } else {
            mask &= ~(1 << g_unk009093d0);
        }
    } else if (object->character_id == g_unk00908a44) {
        if ((object->b1fc & 0x80) != 0) {
            if (object == ((GameObject_s **)Player)[0]) {
                mask = (mask & ~0xc) | 2;
            } else if (object == ((GameObject_s **)Player)[1]) {
                mask = (mask & ~0xa) | 4;
            } else {
                mask = (mask & ~6) | 8;
            }
        } else {
            mask = (mask & ~6) | 8;
        }
    }
    hidden = ((CharacterData_004227a0 *)object->p54)->game_character->layer_mask_118;
    if (hidden != 0 && At<i32>(object, 0x1140) != 0 && object->character_context == 0x3b) {
        mask &= ~hidden;
    }
    return mask;
}

extern u8 g_unk00909744[4];
extern u8 g_unk00909740[4];
extern u8 g_unk0090973c[4];

// from lb1 legogame/unk_0041d1c0.cpp
static void FUN_004229a0(char *obj) {
    *(u32 *)(obj + 0x14e8) = 0x81;
    *(u32 *)(obj + 0x14e8) |= 1 << g_unk00909744[qrand() / 21846];
    *(u32 *)(obj + 0x14e8) |= 1 << g_unk00909740[qrand() / 21846];
    *(u32 *)(obj + 0x14e8) |= 1 << g_unk0090973c[qrand() / 21846];
}

void Unk_InlineUser_004229a0(char *obj) {
    FUN_004229a0(obj);
}

static SPECIAL_LAYER SpecialLayer[16] = {
    {&ID_DEFAULTCHARACTER_B, "magnetic_boots", 0},      {&ID_DEFAULTCHARACTER_B, "scuba_gear", 0},
    {&ID_DEFAULTCHARACTER_B, "hack_pack", 0},           {&ID_DEFAULTCHARACTER_B, "vacuum_gun", 0},
    {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_green", 0}, {&ID_DEFAULTCHARACTER_B, "hires_limbs_green", 0},
    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_green", 0},  {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_white", 0},
    {&ID_DEFAULTCHARACTER_B, "hires_limbs_white", 0},   {&ID_DEFAULTCHARACTER_B, "lowres_limbs_white", 0},
    {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_grey", 0},  {&ID_DEFAULTCHARACTER_B, "hires_limbs_grey", 0},
    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_grey", 0},   {&ID_DEFAULTCHARACTER_B, "nextgen_limbs_blue", 0},
    {&ID_DEFAULTCHARACTER_B, "hires_limbs_blue", 0},    {&ID_DEFAULTCHARACTER_B, "lowres_limbs_blue", 0},
};

void FixUpLayers(void) {
    i32 model_index;
    i32 id;
    for (model_index = 0; model_index < apicharsys->loaded_model_count; ++model_index) {
        CHARACTER_MODEL_LAYERS *model = &apicharsys->models[model_index];
        PLAYERCHARACTERCONFIG *character = &GCDataList[model->model_id];
        i32 layer_index;
        for (layer_index = 0; layer_index < character->layer_count; ++layer_index) {
            character->layers[layer_index].hierarchy_layer_index =
                NuHGobjGetLayerIndex(character->layers[layer_index].name, model->hierarchy);
        }
    }

    for (model_index = 0; model_index < 16; ++model_index) {
        SpecialLayer[model_index].mask = 0;
        if (SpecialLayer[model_index].character_id != NULL) {
            id = *SpecialLayer[model_index].character_id;
            if (id != -1) {
                SpecialLayer[model_index].mask = 1u << LayerFromName(&GCDataList[id], SpecialLayer[model_index].name);
            }
        }
    }
}

i32 FUN_00422b70(GameObject_s *object) {
    if ((object->character_context == 0x4d || object->character_context == 0x6b || object->character_context == 0x6c) &&
        At<i8>(object, 0x9c3) == 0) {
        return 2;
    }
    return object->character_context == 0x52 ? 2 : 1;
}

struct GameObject_s;

#define OF(T, p, o) (*(T *)((char *)(p) + (o)))

struct numtx_s;
extern numtx_s vumtx_identity;

extern "C" i32 NuFParGetWord(NUFPAR *parser);

struct CHARCONFIG_RUNTIME_s {
    u8 pad0[0x1a0 - 0x0];
    i8 variant;
    u8 pad1a1[0x1a9 - 0x1a1];
    u8 security_guard;
    u8 security_access;
};

// The parser state (charconfig_unk.cpp).
struct CCState00628a70 {
    void *character;
    CHARCONFIG_RUNTIME_s *runtime;
};

extern CCState00628a70 g_unk00ace9b8;
extern "C" i32 CharVariant_Find(char *name);

struct Unk0062bf20;
void Unk0062bf20_Init(Unk0062bf20 *p);

extern i16 id_DRAGBOMBGROUND;

extern i16 id_DRAGBOMBAIR;
extern i16 id_DRAGBOMBWATER;
extern i16 id_DRAGBOMBBONUS;
extern i16 id_DRAGBOMBBONUS2;

void SetFlicker(GameObject_s *object, float duration);

struct Unk426f80Obj {
    u8 pad0[0x123c - 0x0];
    f32 powerup_time;
};

struct CHEAT_s {
    char *name;
    i16 *text_id; // the menu name
    u32 flags;
};

extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x936f10, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBLE,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};

// from lb1 legogame/unk_0041d1c0.cpp
i32 FUN_00422bb0(Unk426f80Obj *obj) {
    if (Cheat_IsOn(&g_unk009099e8[CHEAT_SUPERSABRES])) {
        return 1;
    }
    if (obj != NULL && obj->powerup_time > 0.0f) {
        return 1;
    }
    return 0;
}

static void Unk_00422bf0(f32 *dst) {
    NuMtxCopyInline(dst, (f32 *)&vumtx_identity);
}

void FUN_00420080(GameObject_s *object, i32 a);
void FUN_0041aac0(GameObject_s *object, void *data);
void FUN_004b89d0(GameObject_s *object, i32 a);
struct COINPACKET_s;
struct gameobject_s;

struct Model_00422c00 {
    u8 pad0[0xc];
    void **animations; // 0x0c
};

void ResetCoinPacket(COINPACKET_s *packet);
extern f32 TOGGLEHOLDTIME;
extern "C" nuvec_s v000;

// from lb1 batman/unk_0041d1c0.cpp
void ResetPlayerMoves(GameObject_s *object) {
    CHARACTERDATA *character_data;
    FUN_00420080(object, 1);
    FUN_0041aac0(object, OF(CHARACTERDATA *, object, 0x54));
    OF(f32, object, 0x14d4) = 0.0f;
    OF(nuvec_s, object, 0x200) = v000;
    OF(f32, object, 0x11c8) = 0.0f;
    OF(f32, object, 0x11f4) = TOGGLEHOLDTIME;
    OF(u32, object, 0x1374) |= 0x200;
    ResetCharacterIdle((gameobject_s *)object, 2, OF(i16, object, 0x1598));
    if (OF(Model_00422c00 *, object, 0x50)->animations[OF(i16, object, 0x1598)] != NULL) {
        ResetAnimPacket(&OF(ANIMPACKET, object, 0x8), OF(i16, object, 0x1598));
        SetAnimTimeRandom(OF(CHARACTER_MODEL_LAYERS *, object, 0x50), &OF(ANIMPACKET, object, 0x8));
    } else {
        ResetAnimPacket(&OF(ANIMPACKET, object, 0x8), -1);
    }
    character_data = OF(CHARACTERDATA *, object, 0x54);
    OF(u8, object, 0x24e) = 0;
    OF(u8, object, 0x24d) = 0;
    OF(f32, object, 0xa8) = character_data->model_scale;
    OF(f32, object, 0x1494) = character_data->collision_radius;
    OF(f32, object, 0x1488) = character_data->bottom;
    OF(f32, object, 0x148c) = character_data->top;
    ScaleGameObject((GAMEOBJECT *)object);
    OF(f32, object, 0x1498) = 0.0f;
    OF(f32, object, 0x14b0) = 0.0f;
    OF(u32, object, 0x128c) &= ~0x1c0000;
    ResetCoinPacket(OF(COINPACKET_s *, object, 0xb70));
    OF(u32, object, 0x1fc) &= ~0x2000;
    OF(f32, object, 0x1d8) = 0.0f;
    FUN_004b89d0(object, 1);
    OF(i32, object, 0x14f4) = 0;
}

void BuildObjectStateFlags(void *object);
i32 NuSpecialExistsFn(nuhspecial_s *special);

struct Unk427150Bits {
    u32 lo : 10;
    u32 b10 : 1;
    u32 mid : 16;
    u32 b27 : 1;
    u32 hi : 4;
};

i32 CanPullLevers(i32 character_id);
extern i32 FreePlay;
extern u64 CharacterMaskAll;
extern u8 (*SpecialRouteCharacterTypeIDFn)(char *name);
extern i32 g_unk00962144;
extern f32 DEFAULT_MOVE_RANGE;

struct InitConfig_00422d90 {
    u8 pad0[0x14 - 0x0];
    u8 icon_special[0xc]; // 0x14
    u8 pad20[0xf0 - 0x20];
    u32 flagsf0; // 0xf0
    u8 padf4[0xfc - 0xf4];

    union {
        u32 flagsfc;

        struct {
            u32 : 14;
            u32 bfc_14 : 1;
        };
    }; // 0xfc
};

struct InitCharacter_00422d90 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0xc - 0x8];
    char *file; // 0xc
    u8 pad10[0x24 - 0x10];
    InitConfig_00422d90 *game_character; // 0x24
};

struct InitSuit_00422d90 {
    u8 pad0[0x4 - 0x0];
    char *name; // 0x4
};

struct InitObject_00422d90 {
    u8 pad0[0x54 - 0x0];
    InitCharacter_00422d90 *character; // 0x54
    u8 pad58[0x1f8 - 0x58];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    u8 pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    u8 pad24d[0x264 - 0x24d];
    u32 u264;    // 0x264
    u64 mask268; // 0x268
    u64 mask270; // 0x270
    u8 pad278[0x344 - 0x278];
    u8 creature_set; // 0x344
    u8 pad345[0x364 - 0x345];
    u32 alert_target; // 0x364
    u8 pad368[0x36c - 0x368];
    u32 nearest_opponent; // 0x36c
    f32 nearest_metric;   // 0x370
    u32 pending_opponent; // 0x374
    u8 pad378[0x37c - 0x378];
    u32 opponent;        // 0x37c
    f32 opponent_metric; // 0x380
    u32 u384;            // 0x384
    u8 pad388[0x3c0 - 0x388];
    u64 mask3c0; // 0x3c0
    u8 pad3c8[0x420 - 0x3c8];
    f32 alert_target_timer; // 0x420
    u8 pad424[0x480 - 0x424];
    u32 flags480; // 0x480
    u8 pad484[0x488 - 0x484];
    f32 move_range; // 0x488
    u8 pad48c[0x9d5 - 0x48c];
    u8 flags9d5; // 0x9d5
    u8 pad9d6[0x112c - 0x9d6];
    InitSuit_00422d90 *suit; // 0x112c
    u8 pad1130[0x1140 - 0x1130];
    GameObject_s *rider; // 0x1140
    u8 pad1144[0x1330 - 0x1144];
    u64 mask1330;          // 0x1330
    u64 mask1338;          // 0x1338
    u32 u1340;             // 0x1340
    f32 f1344;             // 0x1344
    f32 current_speed_mul; // 0x1348
    f32 f134c;             // 0x134c
    u8 pad1350[0x1354 - 0x1350];
    f32 run_speed_override;  // 0x1354
    f32 walk_speed_override; // 0x1358
    u8 pad135c[0x136c - 0x135c];
    u32 u136c;     // 0x136c
    u32 flags1370; // 0x1370

    union {
        u32 flags1374;

        struct {
            u32 : 25;
            u32 can_pull_levers : 1;
        };
    }; // 0x1374

    u32 flags1378; // 0x1378

    union {
        u32 flags137c;

        struct {
            u32 : 8;
            u32 b137c_8 : 1;
        };
    }; // 0x137c

    u8 pad1380[0x1390 - 0x1380];
    u32 u1390; // 0x1390
    u32 u1394; // 0x1394
    u8 pad1398[0x13a0 - 0x1398];
    u32 u13a0; // 0x13a0
    u8 pad13a4[0x13d4 - 0x13a4];
    u8 joint_animation[0x68]; // 0x13d4
    u8 pad143c[0x1470 - 0x143c];
    u32 u1470; // 0x1470
    u8 pad1474[0x14c0 - 0x1474];
    f32 hover_height_override; // 0x14c0
    f32 scale_override;        // 0x14c4
    u8 pad14c8[0x14cc - 0x14c8];
    f32 anim_speed_mul; // 0x14cc
    f32 f14d0;          // 0x14d0
    u8 pad14d4[0x14d8 - 0x14d4];
    InitCharacter_00422d90 *hat; // 0x14d8
    u8 pad14dc[0x14ec - 0x14dc];
    u32 shadow_joint_mask; // 0x14ec
    u8 pad14f0[0x150c - 0x14f0];
    i16 character_id; // 0x150c
    u8 pad150e[0x1521 - 0x150e];
    u8 b1521; // 0x1521
    u8 pad1522[0x1527 - 0x1522];
    u8 b1527; // 0x1527
    u8 pad1528[0x152e - 0x1528];
    i16 safe_platform_id; // 0x152e
    u8 pad1530[0x1548 - 0x1530];
    u32 last_attacker; // 0x1548
    u32 u154c;         // 0x154c
    u8 pad1550[0x1558 - 0x1550];
    u32 u1558; // 0x1558
    u8 pad155c[0x1570 - 0x155c];
    u32 u1570; // 0x1570
};

extern "C" i32 StartupGameFlag1;
extern i16 g_unk00908774;
extern i16 g_unk00908778;
extern i32 g_unk00935184;
extern u8 (*Unk_ad784c)(char *name);
void FUN_004a3d80(GameObject_s *object);
void SetPathCapabilities(GameObject_s *object);
void SleepDartWake(GameObject_s *object);

// from lb1 batman/unk_0041d1c0.cpp
void InitPlayerAI(GameObject_s *object_) {
    InitObject_00422d90 *object = (InitObject_00422d90 *)object_;
    u8 type;
    if (StartupGameFlag0 != 0) {
        FUN_004a3d80(object_);
    } else if (StartupGameFlag1 != 0) {
        SetPathCapabilities(object_);
    } else {
        BuildObjectStateFlags(object_);
    }
    SleepDartWake(object_);
    object->hat = NULL;
    if (NuSpecialExistsFn((nuhspecial_s *)object->character->game_character->icon_special)) {
        object->hat = object->character;
    }
    object->b137c_8 = object->character->game_character->bfc_14;
    if (object->character_id == g_unk00908774 || object->character_id == g_unk00908778) {
        object->b137c_8 = 1;
    }
    object->can_pull_levers = CanPullLevers(object->character_id);
    object->flags480 &= ~0x10000;
    object->mask3c0 = 0;
    if (FreePlay != 0 && (object->flags1f8 & 0x400) == 0) {
        object->mask3c0 = CharacterMaskAll;
    } else if (Unk_ad784c != NULL) {
        if (object->suit != NULL) {
            type = Unk_ad784c(object->suit->name);
        } else {
            type = Unk_ad784c(object->character->file);
        }
        if (type != 0xff) {
            if (type < 64) {
                object->mask3c0 = (u64)1 << type;
            } else {
                object->mask3c0 = CharacterMaskAll;
            }
        }
    }
    object->run_speed_override = 1000000000.0f;
    object->walk_speed_override = 1000000000.0f;
    object->creature_set = 0;
    object->flags1370 |= 8;
    if (g_unk00935184 == 0 && (object->character->model_flags & 0x80) != 0) {
        object->flags1370 |= 0x10;
    } else {
        object->flags1370 &= ~0x10;
    }
    object->u13a0 = 0;
    object->flags1370 = (object->flags1370 & 0x97fff0bf) | 0x20;
    object->flags137c &= ~0x40;
    object->hover_height_override = 1000000000.0f;
    object->flags1374 &= 0x1fff9b00;
    object->scale_override = 1000000000.0f;
    object->flags1378 &= 0x31f7d2b9;
    object->flags137c &= ~5;
    if ((object->flags1f8 & 0x400) != 0) {
        object->flags1378 &= ~0x40000;
    } else {
        object->flags1378 |= 0x40000;
    }
    object->shadow_joint_mask = 0;
    object->move_range = DEFAULT_MOVE_RANGE;
    object->flags480 &= ~0x10000000;
    if (object->move_range > 0.0f) {
        object->flags480 = (object->flags480 & ~0x8000000) | 0x4000000;
    } else {
        object->flags480 &= ~0xc000000;
    }
    object->current_speed_mul = 1.0f;
    object->flags1378 &= 0xfe5fffff;
    object->flags1370 &= 0xffcfffff;
    if ((object->character->model_flags & 0x8000000) != 0) {
        object->flags1370 |= 0x400000;
    } else {
        object->flags1370 &= ~0x400000;
    }
    object->flags9d5 &= ~2;
    object->f1344 = 0.0f;
    object->flags480 &= 0xffffafff;
    object->nearest_metric = 1000000000.0f;
    object->opponent_metric = 1000000000.0f;
    object->flags137c &= 0xffcfffff;
    object->alert_target_timer = 0.0f;
    object->f134c = 0.0f;
    object->flags1374 &= ~0x4000000;
    object->u1340 = 0;
    object->alert_target = 0;
    object->nearest_opponent = 0;
    object->pending_opponent = 0;
    object->opponent = 0;
    object->mask270 = 0;
    object->mask1330 = 0;
    object->last_attacker = 0;
    object->u154c = 0;
    object->mask1338 = 0;
    object->flags1370 &= 0xeb7fdff8;
    memset(object->joint_animation, 0, sizeof(object->joint_animation));
    object->b1521 = 0;
    object->u1470 = 0;
    object->u384 = 0;
    object->u264 = 0;
    object->mask268 = 0;
    if ((object->character->model_flags & 0x4000) != 0 && (object->player_index == -1 || object->rider != NULL)) {
        object->flags1fc |= 2;
    } else {
        object->flags1fc &= ~2;
    }
    if ((object->character->game_character->flagsf0 & 0x2000) != 0) {
        object->flags1378 |= 1;
    } else {
        object->flags1378 &= ~1;
    }
    object->flags1fc &= 0xffe7f7ff;
    object->flags1378 &= ~8;
    object->anim_speed_mul = 1.0f;
    object->flags137c &= 0xffffefe7;
    object->flags1374 &= 0xeeffffff;
    object->f14d0 = 0.0f;
    object->flags137c &= 0xfff91fff;
    object->u1390 = 0;
    object->u1394 = 0;
    object->u1558 = 0;
    object->b1527 = 0;
    object->u1570 = 0;
    object->u136c = 0;
    object->safe_platform_id = -1;
    ResetPlayerAI((GAMEOBJECT *)object_);
}

nuvec_s *Player_StartPos(GameObject_s *object);
void ResetPlayerMoves(GameObject_s *object);
extern nuvec_s plr_lastpos;
void GetTopBot(GameObject_s *object);
void GameObjectDimensions(GameObject_s *object);
void GameObjectOrigin(GameObject_s *object);
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
void FUN_00613220(void *position, void *lighting, void *rtl);
extern i32 Door_NextSock;
extern i32 complexsockposition_forcesock;
extern i32 movegamecamera_forcesock;

void NuVecSinCosScale(f32 *out, f32 scale, i32 angle);
void CurrentStart(GameObject_s *object, i32 a, i32 b);
void InitSurfaceInfo(GameObject_s *obj);
f32 FUN_004b8490(GameObject_s *object);
i32 SetObjOnSurface(GameObject_s *o_, i32 mode);
void FUN_00484090(GameObject_s *object);
void FUN_0040e910(GameObject_s *object);
extern u32 ResetBits;
void SetHitPoints(GameObject_s *object, i32 hp);
i32 GetMaxHitPoints(GameObject_s *object);

f32 FUN_0041a260(i32 angle);
i32 FUN_00597ba0(GameObject_s *obj_, SOCKSYS *system, i32 level_index);
f32 FUN_004b9fd0(GameObject_s *object, f32 a);

extern u8 g_unk00933dc4;

// from lb1 legogame/unk_0041d1c0.cpp
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position, i32 snap_to_surface) {
    GameObject_s *object_ = (GameObject_s *)object;
    i32 restore_hitpoints;
    i32 player_index;
    f32 surface_y;
    u16 facing;
    if (object == NULL) {
        return;
    }
    restore_hitpoints = OF(i8, object, 0x24c) != -1 && OF(u8, object, 0x9c5) == 0x2b;
    if (reset_moves != 0) {
        if (position == NULL) {
            position = (nuvec_s *)Player_StartPos((GameObject_s *)object);
        }
        if (position != NULL) {
            OF(nuvec_s, object, 0x5c) = *position;
        }
        if (OF(i8, object, 0x24c) != -1) {
            OF(u32, object, 0x1378) |= 0x80;
        }
        ResetPlayerMoves(object_);
        OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
        OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
        plr_lastpos = OF(nuvec_s, object, 0x80);
        OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
        OF(nuvec_s, object, 0x1258) = v000;
        OF(nuvec_s, object, 0x68) = OF(nuvec_s, object, 0x1258);
        GetTopBot((GameObject_s *)object);
        GameObjectDimensions((GameObject_s *)object);
        OF(u32, object, 0x1288) &= ~0x10000000u;
        OF(u8, object, 0x151d) = 0;
        OF(u8, object, 0x258) = 0;
        GameObjectOrigin((GameObject_s *)object);
        ResetRumble((RUMBLE_PACKET_RESOURCE *)(OF(char *, object, 0x1114) + 0x40));
        FUN_00613220(object + 0x5c, object + 0x530, WORLD->rtl_set);
        ResetMiniAnimPacket((MINIANIMPACKET *)(object + 0x9e0), -1);
        OF(i8, object, 0x871) = -1;
        OF(i16, object, 0x872) = -1;
        if (WORLD->sock_sys != NULL) {
            if (Door_NextSock != -1 && WORLD->sock_sys->socks[Door_NextSock].valid != 0) {
                complexsockposition_forcesock = Door_NextSock;
                movegamecamera_forcesock = Door_NextSock;
            }
            ComplexSockPosition(WORLD->sock_sys, (nuvec_s *)(object + 0x5c), OF(i8, object, 0x871), OF(i16, object, 0x872),
                                (SOCKPOSITION *)(object + 0x870));
            ComplexSockAngles((SOCKROT *)(object + 0x9dc));
        }
        if (OF(i8, object, 0x24c) >= 0 && OF(i8, object, 0x24c) < 8) {
            player_index = OF(i8, object, 0x24c);
        } else {
            player_index = OF(u8, object, 0x259);
        }
        OF(u16, object, 0x244) = 0;
        facing = PlayerStart[player_index].angle;
        OF(u16, object, 0x5a) = facing;
        OF(u16, object, 0x58) = facing;
        OF(u16, object, 0x246) = facing;
        OF(u16, object, 0x248) = 0;
        NuVecSinCosScale(&OF(f32, object, 0x13c8), 1.0f, facing);
        OF(f32, object, 0x10c0) = 1.0f;
        OF(f32, object, 0x10c4) = 0.0f;
        CurrentStart(object_, 0, 1);
        OF(u32, object, 0x1288) &= ~0x10000000u;
        OF(u32, object, 0x1374) &= 0xf7efffff;
        OF(u8, object, 0x254) = 1;
        OF(u8, object, 0x151d) = 0;
        OF(u8, object, 0x258) = 0;
        OF(u8, object, 0x151c) = 0;
        InitSurfaceInfo(object_);
        surface_y = FUN_004b8490(object_);
        if (snap_to_surface != 0 && (OF(u32, OF(char *, object, 0x54), 4) & 0x2000) == 0) {
            SetObjOnSurface((GameObject_s *)object, 0);
        } else if ((f64)surface_y != 2000000.0) {
            OF(f32, object, 0x60) = surface_y;
            OF(nuvec_s, object, 0x80) = OF(nuvec_s, object, 0x5c);
            OF(nuvec_s, object, 0x98) = OF(nuvec_s, object, 0x5c);
            plr_lastpos = OF(nuvec_s, object, 0x80);
            OF(nuvec_s, object, 0x8c) = OF(nuvec_s, object, 0x80);
        }
        FUN_00484090(object_);
        FUN_0040e910(object_);
        PortalGameObject((GAMEOBJECT *)object_, 1, 1, -1, WORLD->current_gscn);
        if ((ResetBits & 2) != 0 || OF(u8, object, 0x257) != 0 || restore_hitpoints != 0) {
            OF(u8, object, 0x1523) = g_unk00933dc4;
            if (OF(i8, object, 0x1523) > OF(u8, object, 0x1522)) {
                OF(u8, object, 0x1523) = OF(u8, object, 0x1522);
            }
            OF(u8, object, 0x129e) = 4;
        }
        if ((ResetBits & 8) != 0) {
            player_index = OF(i8, object, 0x24c);
            if (PlayerProgress[player_index].helmet != 0) {
                OF(u8, object, 0x1298) = 1;
            }
            OF(u8, object, 0x129e) = PlayerProgress[player_index].saved_hitpoints;
        }
        ResetPlayerAI((GAMEOBJECT *)object);
        OF(nuvec_s, object, 0x1b4) = OF(nuvec_s, object, 0x5c);
        OF(nuvec_s, object, 0x1560) = OF(nuvec_s, object, 0x5c);
        if ((OF(u32, OF(char *, object, 0x54), 4) & 0x2000) != 0) {
            OF(u8, object, 0x12a1) = (u8)FUN_00597ba0(object_, WORLD->sock_sys, WORLD->level_idx);
            OF(f32, object, 0x1218) = FUN_004b9fd0(object_, 0.0f);
        } else {
            OF(f32, object, 0x1218) = 0.0f;
        }
        if (OF(f32, object, 0x1218) > 0.0f) {
            OF(f32, object, 0x68) = FUN_0041a260(OF(u16, object, 0x58)) * OF(f32, object, 0x1218);
            OF(f32, object, 0x70) = FUN_0041a260(OF(u16, object, 0x58) + 0x4000) * OF(f32, object, 0x1218);
        }
    } else {
        OF(f32, object, 0x1218) = 0.0f;
    }
    OF(u32, object, 0x1fc) &= 0xfffdfa83;
    OF(f32, object, 0x1490) = 1.0f;
    OF(u32, object, 0x1374) |= 0x200;
    OF(u32, object, 0x1288) |= 0x10000;
    OF(f32, object, 0x14a8) = 0.0f;
    OF(f32, object, 0x11f8) = 0.0f;
    OF(f32, object, 0x11e0) = 1.0f;
    OF(u8, object, 0x257) = 0;
    OF(f32, object, 0x218) = 2000000.0f;
    OF(u8, object, 0x255) = 0;
    OF(u32, object, 0x1f8) |= 0x100;
    OF(u32, object, 0x1f8) ^= 0x100;
    OF(u32, object, 0x137c) &= 0xffffefff;
    OF(i16, object, 0x152e) = -1;
    OF(f32, object, 0x120c) = 0.0f;
    OF(f32, object, 0x139c) = 0.0f;
    OF(f32, object, 0x10e0) = -1.0f;
    OF(f32, object, 0x1230) = 0.0f;
    OF(f32, object, 0xb6c) = 0.0f;
    OF(f32, object, 0x12b4) = 0.0f;
    OF(f32, object, 0x12b8) = 0.0f;
}

void Unk_InlineUser_00422bf0(f32 *dst) {
    Unk_00422bf0(dst);
}

typedef void (*PostAnimateFn)(char *);

extern "C" void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
    i32 i;
    NUVEC offset = {0.0f, 0.0f, 0.2f};
    for (i = 0; i < PLAYERCOUNT; i++) {
        NUVEC position = {x, y, z};
        NuVecAdd(&position, &position, &offset);
        ResetPlayer(Player[i], 1, &position, 1);
        NuVecRotateY(&offset, &offset, 0x2000);
    }
}

struct Config_00423a50 {
    u8 pad0[0xa0];
    f32 viewrange;      // 0xa0
    f32 heardistance;   // 0xa4
    f32 max_viewheight; // 0xa8
    f32 min_viewheight; // 0xac
    u8 padb0[0xdc - 0xb0];
    nuvec_s weapon_offset; // 0xdc
    f32 weapon_scale;      // 0xe8
    u8 padec[0xf0 - 0xec];
    u32 abilities; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flagsf8; // 0xf8
    u8 padfc[0x108 - 0xfc];
    u32 layer_mask; // 0x108
    u8 pad10c[0x17d - 0x10c];
    u8 shield_hit_points; // 0x17d
};

struct Character_00423a50 { // size 0x48
    u8 pad0[0x4];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    Config_00423a50 *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct Model_00423a50 { // size 0x6c
    u8 pad0[0x6c];
};

struct CharSys_00423a50 {
    u8 pad0[0x18];
    Model_00423a50 *models;        // 0x18
    i16 *playermodelids;           // 0x1c
    Character_00423a50 *char_data; // 0x20
};

struct World_00423a50 {
    u8 pad0[0x138];
    struct APIDEBRISSYS_s *debris_sys; // 0x138
};

struct AiPath_00423a50 { // size 0x1c
    u32 d[7];
};

struct Object_00423a50 {
    u8 pad0[0x8];
    u8 anim_packet[0x48];          // 0x8
    Model_00423a50 *model;         // 0x50
    Character_00423a50 *character; // 0x54
    u8 pad58[0x68 - 0x58];
    nuvec_s velocity; // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];

    struct {
        u32 : 13;
        u32 b1fc_13 : 1;
    }; // 0x1fc

    u8 pad200[0x230 - 0x200];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    u8 pad240[0x3cc - 0x240];
    u8 route;      // 0x3cc
    u8 next_route; // 0x3cd
    u8 pad3ce[0x3e8 - 0x3ce];
    AiPath_00423a50 path; // 0x3e8
    u8 pad404[0x490 - 0x404];
    i32 u490; // 0x490
    u8 pad494[0x9c5 - 0x494];
    i8 context; // 0x9c5
    u8 pad9c6[0x9e0 - 0x9c6];
    u8 mini_anim_packet[0x112c - 0x9e0]; // 0x9e0
    void *suit;                          // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    void *last_takeover; // 0x1144
    u8 pad1148[0x118c - 0x1148];
    f32 ground_contact_grace_timer; // 0x118c
    u8 pad1190[0x11a4 - 0x1190];
    f32 weapon_blend; // 0x11a4
    u8 pad11a8[0x11c8 - 0x11a8];
    f32 f11c8; // 0x11c8
    u8 pad11cc[0x11f4 - 0x11cc];
    f32 toggle_hold_time; // 0x11f4
    u8 pad11f8[0x1280 - 0x11f8];
    i16 movement_lean_angle; // 0x1280
    u8 pad1282[0x1288 - 0x1282];
    u32 flags1288; // 0x1288
    u8 pad128c[0x1299 - 0x128c];
    u8 weapon_state; // 0x1299
    u8 pad129a[0x129d - 0x129a];
    u8 shield_hitpoints; // 0x129d
    u8 shield_state;     // 0x129e
    u8 pad129f[0x1364 - 0x129f];
    f32 f1364; // 0x1364
    f32 f1368; // 0x1368
    u8 pad136c[0x1374 - 0x136c];

    union {
        u32 flags1374;

        struct {
            u32 : 23;
            u32 b1374_23 : 1;
        };
    }; // 0x1374

    struct {
        u32 : 12;
        u32 b1378_12 : 1;
    }; // 0x1378

    u8 pad137c[0x138c - 0x137c];
    i32 u138c; // 0x138c
    u8 pad1390[0x13a0 - 0x1390];
    i32 doomed_escape_locator; // 0x13a0
    u8 pad13a4[0x1490 - 0x13a4];
    f32 f1490; // 0x1490
    u8 pad1494[0x14e8 - 0x1494];
    u32 layer_mask; // 0x14e8
    u8 pad14ec[0x150c - 0x14ec];
    i16 character_id; // 0x150c
    u8 pad150e[0x1522 - 0x150e];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x152e - 0x1524];
    i16 safe_platform_id; // 0x152e
    u8 pad1530[0x1584 - 0x1530];
    nuvec_s weapon_offset; // 0x1584
    f32 weapon_scale;      // 0x1590
};

void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *object);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern "C" void DestroySnakeBody(GameObject_s *object);
char *Unk_FindItemByIds(i32 id);
void InitPartyCharacterScript(GameObject_s *object, i32 flag);
void FUN_005d9300(GameObject_s *object, i32 current);
i32 FUN_005df9d0(GameObject_s *object, i32 flag);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);

// from lb1 batman/unk_0041d1c0.cpp
extern "C" i32 NewPlayerCharacter(GAMEOBJECT *object, i32 id, i32 old_id, i32 unused) {
    nuvec_s velocity;
    AiPath_00423a50 path;
    i32 saved_locator;
    i32 saved_frame_state;
    u32 saved_ai_flag;
    u32 lean_enabled;
    u32 saved_flag;
    i32 lean;
    i32 context;
    i32 health;
    i32 hitpoints;
    u8 route;
    u8 next_route;
    i32 on_surface;
    i32 saved_frame;
    i32 saved_platform;
    if (id == old_id || id < 0 || id >= CHARCOUNT || ((CharSys_00423a50 *)apicharsys)->playermodelids[id] == -1) {
        return 0;
    }
    Shards_HandleLostObj((WORLDINFO_s *)WORLD, (GameObject_s *)object);
    if (VehicleArea == 0) {
        AddGameDebris(((World_00423a50 *)WORLD)->debris_sys, 0x5f, &((Object_00423a50 *)object)->collision_position);
    }
    context = ((Object_00423a50 *)object)->context;
    lean = ((Object_00423a50 *)object)->movement_lean_angle;
    lean_enabled = ((Object_00423a50 *)object)->character->model_flags & 0x2000;
    DestroySnakeBody((GameObject_s *)object);
    ((Object_00423a50 *)object)->character_id = (i16)id;
    ((Object_00423a50 *)object)->model = &((CharSys_00423a50 *)apicharsys)->models[((CharSys_00423a50 *)apicharsys)->playermodelids[id]];
    ((Object_00423a50 *)object)->character = &((CharSys_00423a50 *)apicharsys)->char_data[id];
    velocity = ((Object_00423a50 *)object)->velocity;
    health = ((Object_00423a50 *)object)->current_hp;
    hitpoints = ((Object_00423a50 *)object)->hitpoints;
    saved_flag = ((Object_00423a50 *)object)->b1fc_13;
    saved_platform = ((Object_00423a50 *)object)->safe_platform_id;
    ((Object_00423a50 *)object)->last_takeover = NULL;
    ((Object_00423a50 *)object)->suit = Unk_FindItemByIds(id);
    ((Object_00423a50 *)object)->b1378_12 = ((Object_00423a50 *)object)->character->game_character->abilities >> 17;
    ((Object_00423a50 *)object)->weapon_offset = ((Object_00423a50 *)object)->character->game_character->weapon_offset;
    ((Object_00423a50 *)object)->weapon_scale = ((Object_00423a50 *)object)->character->game_character->weapon_scale;
    saved_ai_flag = ((Object_00423a50 *)object)->b1374_23;
    saved_locator = ((Object_00423a50 *)object)->doomed_escape_locator;
    route = ((Object_00423a50 *)object)->route;
    next_route = ((Object_00423a50 *)object)->next_route;
    path = ((Object_00423a50 *)object)->path;
    saved_frame_state = ((Object_00423a50 *)object)->u138c;
    saved_frame = ((Object_00423a50 *)object)->u490;
    InitPlayerAI((GameObject_s *)object);
    InitPartyCharacterScript((GameObject_s *)object, 1);
    ((void (*)(GameObject_s *, i32, i32, i32, u64))PlayerItems_RemoveItems)((GameObject_s *)object, 1, 0, 1, 0);
    FUN_005d9300((GameObject_s *)object, 0);
    if (saved_platform != -1) {
        ((Object_00423a50 *)object)->safe_platform_id = (i16)saved_platform;
    }
    ((Object_00423a50 *)object)->f1490 = 1.0f;
    ((Object_00423a50 *)object)->b1374_23 = saved_ai_flag;
    ((Object_00423a50 *)object)->doomed_escape_locator = saved_locator;
    ((Object_00423a50 *)object)->route = route;
    ((Object_00423a50 *)object)->next_route = next_route;
    ((Object_00423a50 *)object)->path = path;
    ((Object_00423a50 *)object)->u138c = saved_frame_state;
    ((Object_00423a50 *)object)->u490 = saved_frame;
    ((Object_00423a50 *)object)->layer_mask = ((Object_00423a50 *)object)->character->game_character->layer_mask;
    ((Object_00423a50 *)object)->shield_hitpoints = ((Object_00423a50 *)object)->character->game_character->shield_hit_points;
    ((Object_00423a50 *)object)->shield_state = 4;
    Player_ClearContext((GAMEOBJECT *)object, 1);
    ResetPlayerMoves((GameObject_s *)object);
    SetGameObjectCharacterData((GAMEOBJECT *)object);
    ResetAnimPacket((ANIMPACKET *)((Object_00423a50 *)object)->anim_packet, -1);
    Player_ResetContexts((GameObject_s *)object);
    GetTopBot((GameObject_s *)object);
    GameObjectDimensions((GameObject_s *)object);
    ((Object_00423a50 *)object)->f11c8 = 2.0f;
    ((Object_00423a50 *)object)->toggle_hold_time = TOGGLEHOLDTIME;
    ((Object_00423a50 *)object)->flags1374 |= 0x200;
    InitSurfaceInfo((GameObject_s *)object);
    on_surface = SetObjOnSurface((GameObject_s *)object, 1);
    FUN_00484090((GameObject_s *)object);
    FUN_0040e910((GameObject_s *)object);
    ((Object_00423a50 *)object)->f1364 = 0.0f;
    ((Object_00423a50 *)object)->f1368 = 0.0f;
    ((Object_00423a50 *)object)->flags1374 &= 0xffdfffff;
    ((Object_00423a50 *)object)->b1fc_13 = saved_flag;
    ((Object_00423a50 *)object)->current_hp = (i8)health;
    ((Object_00423a50 *)object)->hitpoints = (u8)hitpoints;
    ResetMiniAnimPacket((MINIANIMPACKET *)((Object_00423a50 *)object)->mini_anim_packet, -1);
    ((Object_00423a50 *)object)->weapon_blend = (((Object_00423a50 *)object)->flags1288 & 0x40000) != 0 ? 1.0 : 0.0;
    ((Object_00423a50 *)object)->weapon_state = 0;
    if (on_surface == 0) {
        ((Object_00423a50 *)object)->velocity.y = velocity.y;
    } else {
        ((Object_00423a50 *)object)->ground_contact_grace_timer = 0.2f;
    }
    if (context == 0x33 && FUN_005df9d0((GameObject_s *)object, 0) != 0) {
        ((Object_00423a50 *)object)->velocity.x = velocity.x;
        ((Object_00423a50 *)object)->velocity.z = velocity.z;
    }
    if (((Object_00423a50 *)object)->velocity.y == 0.0f) {
        ((Object_00423a50 *)object)->velocity.y = -0.1f;
    }
    if (lean_enabled != 0 && (((Object_00423a50 *)object)->character->model_flags & 0x2000) != 0) {
        ((Object_00423a50 *)object)->movement_lean_angle = (i16)lean;
    }
    ((Object_00423a50 *)object)->view_distance =
        ((CharSys_00423a50 *)apicharsys)->char_data[((Object_00423a50 *)object)->character_id].game_character->viewrange;
    ((Object_00423a50 *)object)->hear_distance =
        ((CharSys_00423a50 *)apicharsys)->char_data[((Object_00423a50 *)object)->character_id].game_character->heardistance;
    ((Object_00423a50 *)object)->max_view_height =
        ((CharSys_00423a50 *)apicharsys)->char_data[((Object_00423a50 *)object)->character_id].game_character->max_viewheight;
    ((Object_00423a50 *)object)->min_view_height =
        ((CharSys_00423a50 *)apicharsys)->char_data[((Object_00423a50 *)object)->character_id].game_character->min_viewheight;
    if ((((Object_00423a50 *)object)->character->game_character->flagsf8 & 0x40) != 0) {
        FUN_004229a0((char *)object);
    }
    InitCreatureModelFlags((GameObject_s *)object);
    return 1;
}

struct ResetConfig_00424010 {
    u8 pad0[0x16e - 0x0];
    i16 default_items[5]; // 0x16e
    u8 pad178[0x17c - 0x178];
    u8 hit_points;        // 0x17c
    u8 shield_hit_points; // 0x17d
};

struct ResetCharacter_00424010 {
    u8 pad0[0x4 - 0x0];
    u32 flags; // 0x4
    u8 pad8[0x24 - 0x8];
    ResetConfig_00424010 *game_character; // 0x24
};

struct ResetModel_00424010 {
    u8 pad0[0xc - 0x0];
    void **animations; // 0xc
};

struct ResetItemType_00424010 {
    u8 pad0[0x40 - 0x0];
    f32 lifetime; // 0x40
};

struct ResetCreature_00424010 { // size 0xa8
    char name[0x10];            // 0x0
    char script_name[0x10];     // 0x10
    NUVEC position;             // 0x20
    i32 y_rotation;             // 0x2c
    AIPATHINFO path_info;       // 0x30
    i32 flags;                  // 0x4c
    i16 type;                   // 0x50
    i16 variant;                // 0x52
    u8 count;                   // 0x54
    u8 count_across;            // 0x55
    u8 set;                     // 0x56
    u8 pad57[0x58 - 0x57];
    i32 active_mask; // 0x58
    f32 x_spacing;   // 0x5c
    f32 z_spacing;   // 0x60
    u8 pad64[0x78 - 0x64];
    i32 area;            // 0x78
    i32 locator;         // 0x7c
    i32 respawn_locator; // 0x80
    u8 pad84[0x90 - 0x84];
    f32 start_stagger;   // 0x90
    f32 view_distance;   // 0x94
    f32 hear_distance;   // 0x98
    f32 max_view_height; // 0x9c
    f32 min_view_height; // 0xa0
    u8 pada4[0xa8 - 0xa4];
};

struct ResetSystem_00424010 {
    u8 pad0[0x224 - 0x0];
    ResetCreature_00424010 *creatures; // 0x224
};

struct ResetObject_00424010 {
    u8 pad0[0x8 - 0x0];
    u8 anim_packet[0x48];               // 0x8
    ResetModel_00424010 *model;         // 0x50
    ResetCharacter_00424010 *character; // 0x54
    u16 movement_facing_angle;          // 0x58
    u16 facing_angle;                   // 0x5a
    NUVEC position;                     // 0x5c
    NUVEC velocity;                     // 0x68
    u8 pad74[0x80 - 0x74];
    NUVEC collision_position; // 0x80
    NUVEC start_position;     // 0x8c
    NUVEC snapped_position;   // 0x98
    u8 pada4[0x1b4 - 0xa4];
    NUVEC last_safe_position; // 0x1b4
    u8 pad1c0[0x1fc - 0x1c0];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x230 - 0x200];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    u8 pad240[0x246 - 0x240];
    u16 movement_angle; // 0x246
    u8 pad248[0x24d - 0x248];
    i8 ground_flags; // 0x24d
    u8 pad24e[0x257 - 0x24e];
    u8 dead; // 0x257
    u8 pad258[0x290 - 0x258];
    u8 ai_packet[0xb4]; // 0x290
    u8 creature_set;    // 0x344
    u8 pad345[0x394 - 0x345];
    NUVEC movement_destination;     // 0x394
    f32 movement_stopping_distance; // 0x3a0
    u8 pad3a4[0x3b4 - 0x3a4];
    i16 s3b4; // 0x3b4
    u8 pad3b6[0x3c8 - 0x3b6];
    u8 creature_index; // 0x3c8
    u8 pad3c9[0x3cc - 0x3c9];
    u8 b3cc;       // 0x3cc
    u8 b3cd;       // 0x3cd
    u8 reset_mode; // 0x3ce
    u8 pad3cf[0x3d4 - 0x3cf];
    AIGROUP *group;        // 0x3d4
    u8 group_member_index; // 0x3d8
    u8 group_column;       // 0x3d9
    u8 group_row;          // 0x3da
    u8 pad3db[0x3e8 - 0x3db];
    AIPATHINFO path_info; // 0x3e8
    u8 pad404[0x418 - 0x404];
    u32 path_target; // 0x418
    u8 pad41c[0x444 - 0x41c];
    AILOCATOR *respawn_locator; // 0x444
    u8 pad448[0x480 - 0x448];
    u32 flags480; // 0x480
    u8 pad484[0x494 - 0x484];
    i32 respawn_count; // 0x494
    u8 pad498[0x980 - 0x498];
    f32 context_timer; // 0x980
    u8 pad984[0x9ba - 0x984];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c5 - 0x9bc];
    u8 character_context; // 0x9c5
    u8 pad9c6[0x1258 - 0x9c6];
    NUVEC reset_velocity; // 0x1258
    u8 pad1264[0x129d - 0x1264];
    u8 shield_hitpoints; // 0x129d
    u8 shield_state;     // 0x129e
    u8 pad129f[0x13c8 - 0x129f];
    NUVEC facing_direction; // 0x13c8
    u8 pad13d4[0x1522 - 0x13d4];
    u8 hitpoints;  // 0x1522
    u8 current_hp; // 0x1523
    u8 pad1524[0x152a - 0x1524];
    u8 b152a; // 0x152a
    u8 b152b; // 0x152b
    u8 pad152c[0x152e - 0x152c];
    i16 safe_platform_id; // 0x152e
    u8 pad1530[0x1534 - 0x1530];
    f32 f1534; // 0x1534
    u8 pad1538[0x1560 - 0x1538];
    NUVEC saved_position; // 0x1560
    u8 pad156c[0x1598 - 0x156c];
    i16 idle_animation; // 0x1598
};

void FUN_004b8c70(GameObject_s *object);
void FUN_004dc920(GameObject_s *object);

void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e);
struct PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
struct PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, struct GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                         i32 def, f32 f);

// from lb1 batman/unk_0041d1c0.cpp
void ResetAICreature(GAMEOBJECT *object_, AISYS *system) {
    ResetObject_00424010 *object = (ResetObject_00424010 *)object_;
    ResetCreature_00424010 *creature;
    AIPATHINFO *path_info;
    AIGROUP *group;
    AIROW *row;
    PLAYERITEMTYPE_s *item;
    NUVEC offset;
    i32 angle;
    if (object == NULL) {
        return;
    }
    FUN_004b8c70((GameObject_s *)object);
    FUN_004dc920((GameObject_s *)object);
    object->safe_platform_id = -1;
    if (system == NULL) {
        return;
    }
    InitPlayerAI(object_);
    ResetPlayerMoves(object_);
    Player_ClearContext(object_, 1);
    Player_ResetContexts((PLAYERPACKET *)object);
    object->current_hp = object->hitpoints = object->character->game_character->hit_points;
    object->shield_hitpoints = object->character->game_character->shield_hit_points;
    object->shield_state = 4;
    creature = &((ResetSystem_00424010 *)system)->creatures[object->creature_index];
    ((void (*)(GameObject_s *, i32, i32, i32, u64))PlayerItems_RemoveItems)((GameObject_s *)object, 1, 1, 1, 0);
    if (creature->variant >= 0 && creature->variant < 5) {
        item = PlayerItemType_FindFromIx(object->character->game_character->default_items[creature->variant]);
        if (item != NULL) {
            PlayerItems_AddItem((GameObject_s *)object, item, NULL, 1, 1, 1, ((ResetItemType_00424010 *)item)->lifetime);
        }
    }
    object->creature_set = creature->set;
    if ((creature->flags & 1) != 0) {
        object->flags480 |= 0x80;
    } else {
        object->flags480 &= ~0x80;
    }
    object->flags480 &= ~0x40000;
    object->view_distance = creature->view_distance;
    object->hear_distance = creature->hear_distance;
    object->max_view_height = creature->max_view_height;
    object->min_view_height = creature->min_view_height;
    offset.x = (f32)((object->group_column + 1) / 2) * creature->x_spacing;
    if ((object->group_column & 1) != 0) {
        offset.x = -offset.x;
    }
    offset.y = 0.0f;
    offset.z = -creature->z_spacing * (f32)object->group_row;
    if (object->respawn_count != 0 && object->respawn_locator != NULL) {
        angle = object->respawn_locator->rotation;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->position, &offset, &object->respawn_locator->position);
        path_info = &object->respawn_locator->path_info;
        object->respawn_locator = NULL;
    } else {
        angle = creature->y_rotation;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->position, &offset, &creature->position);
        path_info = &creature->path_info;
    }
    object->collision_position = object->position;
    object->snapped_position = object->collision_position;
    plr_lastpos = object->collision_position;
    object->start_position = object->collision_position;
    object->reset_velocity = v000;
    object->velocity = object->reset_velocity;
    InitSurfaceInfo(object_);
    SetObjOnSurface(object_, 0);
    object->facing_angle = object->movement_facing_angle = object->movement_angle = (u16)angle;
    NuVecSinCosScale(&object->facing_direction.x, 1.0f, (u16)angle);
    AISysCharacterSetPath((AIPACKET *)object->ai_packet, path_info->path);
    AISysCharacterSetPathCnx((AIPACKET *)object->ai_packet, &object->position, path_info->connection, path_info->direction);
    object->dead = 0;
    AIScriptProcessorInit(WORLD->ai_sys, (AIPACKET *)object->ai_packet, (AISCRIPTPROCESS *)object->ai_packet, (AICREATURE *)creature,
                          creature->script_name, NULL, 1, NULL, NULL);
    object->s3b4 = -1;
    object->b3cc = 0xff;
    object->b3cd = 0;
    AISysGetCharacterPathPos(WORLD->ai_sys, (struct APIOBJECT *)object, (AIPACKET *)object->ai_packet, 0xff, object->ground_flags);
    ResetAnimPacket((ANIMPACKET *)object->anim_packet, object->idle_animation);
    SetAnimTimeRandom((CHARACTER_MODEL_LAYERS *)object->model, (ANIMPACKET *)object->anim_packet);
    object->movement_destination = object->position;
    object->movement_stopping_distance = 0.0f;
    object->f1534 = 0.0f;
    object->flags480 &= ~0x1000000;
    object->path_target = 0;
    object->b152a = 0;
    object->b152b = 0;
    PortalGameObject(object_, 1, 1, -1, WORLD->current_gscn);
    object->flags1fc |= 0x1000;
    ++object->respawn_count;
    object->reset_mode = 2;
    group = object->group;
    if (group != NULL) {
        group->member_is_alive |= (u32)((u64)1 << object->group_member_index);
        row = &object->group->rows[object->group_row];
        row->is_alive |= (u8)((u64)1 << (object->group_member_index - creature->count_across * object->group_row));
        if (object->group_column == 0) {
            row->position = object->position;
            row->path_info = object->path_info;
            row->rotation = object->movement_angle;
            row->flags &= ~2u;
            row->next_connection = 0;
        }
    }
    object->last_safe_position = object->position;
    object->saved_position = object->position;
    if ((object->character->flags & 0x20000000) != 0 && object->model->animations[0x41] != 0) {
        object->context_timer = 1000000000.0f;
        object->character_context = 0x17;
        object->context_animation = 0x41;
        ResetAnimPacket((ANIMPACKET *)object->anim_packet, 0x41);
    }
}

void ResetAICreatures(AISYS *system) {
    GAMEOBJECT *object;
    AICREATURE *creature;
    i32 index;
    if (system == NULL || (system->reset_flags & 1) != 0) {
        return;
    }
    system->reset_flags |= 1;
    object = Obj;
    for (index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        if ((object->flags_1fc_word & APIOBJECT_FLAG_IN_USE) == 0 || !object->creature) {
            continue;
        }
        object->flags_1fc_word &= ~APIOBJECT_FLAG_CHARACTER;
        if (WORLD->level_progress != NULL && (((u64)1 << index) & WORLD->level_progress->disabled_ai_objects) != 0) {
            object->dead = 1;
        } else {
            creature = &system->creatures[object->ai_packet.creature_index];
            object->ai_packet.respawn_count = 0;
            object->ai_packet.reset_mode = AIPACKET_RESET_INACTIVE;
            AIScriptProcessorInit(WORLD->ai_sys, &object->ai_packet, &object->ai_packet.script_processor, creature, creature->script_name,
                                  "InActive", 1, NULL, NULL);
            if (object->ai_packet.script_processor.state != NULL && object->ai_packet.script_processor.state->name != NULL &&
                NuStrICmp(object->ai_packet.script_processor.state->name, "InActive") == 0) {
                creature->activation_type = 2;
            }
            if (creature->activation_type != 0) {
                continue;
            }
            if (Game.difficulty >= creature->activation_difficulty) {
                if (creature->count > 1 && creature->start_stagger > 0.0f && object->ai_packet.group_member_index != 0) {
                    object->ai_packet.spawn_delay = (f32)object->ai_packet.group_member_index * creature->start_stagger;
                    object->ai_packet.reset_mode = AIPACKET_RESET_STAGGERED;
                } else {
                    ResetAICreature(object, system);
                }
                continue;
            }
        }
        object->ai_packet.reset_mode = AIPACKET_RESET_DISABLED;
    }
}

struct InitConfig_004248b0 {
    u8 pad0[0xdc - 0x0];
    nuvec_s weapon_offset; // 0xdc
    f32 weapon_scale;      // 0xe8
    u8 padec[0xf0 - 0xec];
    u32 abilities; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flagsf8; // 0xf8
    u8 padfc[0x108 - 0xfc];
    u32 layer_mask; // 0x108
    u8 pad10c[0x17c - 0x10c];
    u8 hit_points;        // 0x17c
    u8 shield_hit_points; // 0x17d
};

struct InitCharacter_004248b0 {
    u8 pad0[0x24 - 0x0];
    InitConfig_004248b0 *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct InitModel_004248b0 {
    u8 pad0[0xc - 0x0];
    void **animations; // 0xc
    u8 pad10[0x6c - 0x10];
};

struct InitCharSys_004248b0 {
    u8 pad0[0x18 - 0x0];
    InitModel_004248b0 *models;        // 0x18
    i16 *playermodelids;               // 0x1c
    InitCharacter_004248b0 *char_data; // 0x20
};

struct InitLevel_004248b0 {
    u8 pad0[0x64 - 0x0];
    u32 flags; // 0x64
};

struct InitWorld_004248b0 {
    u8 pad0[0x12c - 0x0];
    InitLevel_004248b0 *current_level; // 0x12c
    u8 pad130[0x2ac4 - 0x130];
    void *rtl_set; // 0x2ac4
};

struct InitObject_004248b0 {
    u8 pad0[0x8 - 0x0];
    ANIMPACKET_s anim_packet;          // 0x8
    InitModel_004248b0 *model;         // 0x50
    InitCharacter_004248b0 *character; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    nuvec_s previous_position;  // 0x8c
    nuvec_s snapped_position;   // 0x98
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position; // 0x1b4
    u8 pad1c0[0x1dc - 0x1c0];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1f8 - 0x1e0];
    u32 flags1f8; // 0x1f8
    u8 pad1fc[0x200 - 0x1fc];
    nuvec_s v200; // 0x200
    u8 pad20c[0x24c - 0x20c];
    i8 player_index; // 0x24c
    u8 pad24d[0x3b0 - 0x24d];
    f32 mover_height; // 0x3b0
    u8 pad3b4[0x3c8 - 0x3b4];
    u8 b3c8; // 0x3c8
    u8 pad3c9[0x530 - 0x3c9];
    u8 lighting_packet[0x10]; // 0x530
    u8 pad540[0x8c8 - 0x540];

    union {
        u8 player[0x9f8]; // 0x8c8

        struct {
            u8 pad8c8[0x9d7 - 0x8c8];
            i8 b9d7; // 0x9d7
            u8 pad9d8[0xa08 - 0x9d8];
            char link[0x1114 - 0xa08]; // 0xa08
            GAMEPAD_s *pad;            // 0x1114
            u8 pad1118[0x112c - 0x1118];
            void *suit; // 0x112c
            u8 pad1130[0x129d - 0x1130];
            u8 shield_hitpoints; // 0x129d
            u8 shield_state;     // 0x129e
        };
    };

    u8 pad12c0[0x1378 - 0x12c0];

    union {
        u32 flags1378;

        struct {
            u32 : 12;
            u32 b1378_12 : 1;
        };
    }; // 0x1378

    u8 pad137c[0x14a4 - 0x137c];
    f32 death_delay; // 0x14a4
    u8 pad14a8[0x14e8 - 0x14a8];
    u32 layer_mask; // 0x14e8
    u8 pad14ec[0x150c - 0x14ec];
    i16 character_id; // 0x150c
    u8 pad150e[0x1518 - 0x150e];
    i16 platform_id; // 0x1518
    u8 pad151a[0x1522 - 0x151a];
    u8 hitpoints;  // 0x1522
    u8 current_hp; // 0x1523
    u8 pad1524[0x1560 - 0x1524];
    nuvec_s saved_position; // 0x1560
    u8 pad156c[0x1584 - 0x156c];
    nuvec_s weapon_offset; // 0x1584
    f32 weapon_scale;      // 0x1590
    u8 pad1594[0x1598 - 0x1594];
    i16 idle_animation; // 0x1598
    u8 pad159a[0x15b0 - 0x159a];
};

struct ANIMPACKET_s;
struct RTL_DATA;
extern "C" GAMEPAD_s *GamePad_Allocate(void);
void FUN_004c3e70(GameObject_s *object);
void FUN_00420080(GameObject_s *object, i32 a);
void FUN_00613220(void *position, void *packet, void *set);
void FUN_005d5410(char *link);
extern i16 g_unk00908a64;
extern f32 g_unk009092c0;
extern i32 g_unk0099571c;

// from lb1 batman/unk_0041d1c0.cpp
extern "C" i32 InitCreature(GAMEOBJECT *object, i32 id, i32 parameter) {
    nuvec_s start;
    void **animations;
    GAMEPAD_s *pad;
    i32 animation;
    g_unk0099571c = 0;
    if (id < 0) {
        return 0;
    }
    if (id >= 0x154) {
        return 0;
    }
    if (((InitCharSys_004248b0 *)apicharsys)->playermodelids[id] == -1) {
        return 0;
    }
    ((InitObject_004248b0 *)object)->character = &((InitCharSys_004248b0 *)apicharsys)->char_data[id];
    ((InitObject_004248b0 *)object)->layer_mask = ((InitObject_004248b0 *)object)->character->game_character->layer_mask;
    ((InitObject_004248b0 *)object)->flags1f8 = 0;
    ((InitObject_004248b0 *)object)->platform_id = -1;
    memset(((InitObject_004248b0 *)object)->player, 0, sizeof(((InitObject_004248b0 *)object)->player));
    ((InitObject_004248b0 *)object)->player_index = -1;
    ((InitObject_004248b0 *)object)->b9d7 = -1;
    start = *Player_StartPos((GAMEOBJECT *)object);
    ((InitObject_004248b0 *)object)->flags1f8 |= 2;
    if (parameter != 0) {
        ((InitObject_004248b0 *)object)->flags1f8 |= 0x4000;
    }
    if ((((InitWorld_004248b0 *)WORLD)->current_level->flags & 0x40000) == 0) {
        ((InitObject_004248b0 *)object)->flags1f8 |= 0x40;
    }
    pad = GamePad_Allocate();
    ((InitObject_004248b0 *)object)->pad = pad;
    pad->input_mode = 1;
    ((InitObject_004248b0 *)object)->current_hp = ((InitObject_004248b0 *)object)->hitpoints =
        ((InitObject_004248b0 *)object)->character->game_character->hit_points;
    FUN_004c3e70((GameObject_s *)object);
    FUN_0041aac0((GameObject_s *)object, ((InitObject_004248b0 *)object)->character);
    ((InitObject_004248b0 *)object)->v200 = v000;
    ((InitObject_004248b0 *)object)->shield_hitpoints = ((InitObject_004248b0 *)object)->character->game_character->shield_hit_points;
    ((InitObject_004248b0 *)object)->shield_state = 4;
    ((InitObject_004248b0 *)object)->character_id = (i16)id;
    ((InitObject_004248b0 *)object)->model =
        &((InitCharSys_004248b0 *)apicharsys)->models[((InitCharSys_004248b0 *)apicharsys)->playermodelids[id]];
    ((InitObject_004248b0 *)object)->suit = Unk_FindItemByIds((i16)id);
    ((InitObject_004248b0 *)object)->b3c8 = 0xff;
    SetGameObjectCharacterData((GAMEOBJECT *)object);
    ((InitObject_004248b0 *)object)->death_delay = 0.5f;
    ((InitObject_004248b0 *)object)->previous_position = start;
    ((InitObject_004248b0 *)object)->position = start;
    ((InitObject_004248b0 *)object)->snapped_position = start;
    ((InitObject_004248b0 *)object)->collision_position = start;
    GetTopBot((GAMEOBJECT *)object);
    GameObjectDimensions((GAMEOBJECT *)object);
    FUN_00420080((GameObject_s *)object, 1);
    ((InitObject_004248b0 *)object)->anim_packet.animation_index = ((InitObject_004248b0 *)object)->idle_animation;
    if (((InitObject_004248b0 *)object)->model != NULL) {
        animations = ((InitObject_004248b0 *)object)->model->animations;
        if (animations[((InitObject_004248b0 *)object)->anim_packet.animation_index] == NULL) {
            for (animation = 0; animation < 0x1ef; ++animation, ++animations) {
                if (*animations != NULL) {
                    break;
                }
            }
            if (animation < 0x1ef) {
                ((InitObject_004248b0 *)object)->anim_packet.animation_index = (i16)animation;
            }
        }
    }
    ResetAnimPacket((ANIMPACKET *)&((InitObject_004248b0 *)object)->anim_packet,
                    ((InitObject_004248b0 *)object)->anim_packet.animation_index);
    ResetCharacterIdle((GAMEOBJECT *)object, 2, ((InitObject_004248b0 *)object)->idle_animation);
    FUN_00613220(&((InitObject_004248b0 *)object)->position, ((InitObject_004248b0 *)object)->lighting_packet,
                 ((InitWorld_004248b0 *)WORLD)->rtl_set);
    if (((InitObject_004248b0 *)object)->character_id == g_unk00908a64) {
        ((InitObject_004248b0 *)object)->mover_height = ((InitObject_004248b0 *)object)->radius + 0.3f;
    } else {
        ((InitObject_004248b0 *)object)->mover_height = ((InitObject_004248b0 *)object)->radius + g_unk009092c0;
    }
    GameObjectOrigin((GAMEOBJECT *)object);
    ((InitObject_004248b0 *)object)->last_safe_position = ((InitObject_004248b0 *)object)->position;
    ((InitObject_004248b0 *)object)->saved_position = ((InitObject_004248b0 *)object)->position;
    ((InitObject_004248b0 *)object)->b1378_12 = ((InitObject_004248b0 *)object)->character->game_character->abilities >> 17;
    ((InitObject_004248b0 *)object)->weapon_offset = ((InitObject_004248b0 *)object)->character->game_character->weapon_offset;
    ((InitObject_004248b0 *)object)->weapon_scale = ((InitObject_004248b0 *)object)->character->game_character->weapon_scale;
    if (((InitObject_004248b0 *)object)->character->game_character->flagsf8 & 0x40) {
        FUN_004229a0((char *)object);
    }
    InitCreatureModelFlags((GameObject_s *)object);
    FUN_005d5410(((InitObject_004248b0 *)object)->link);
    return 1;
}

struct ModelConfig_00424ce0 {
    i32 (*make_layer_list)(struct CHARACTER_MODEL_LAYERS *, i16 *, u32); // 0x0
    u8 pad4[0xc8 - 0x4];
    f32 blobshadow_size; // 0xc8
    u8 padcc[0x17e - 0xcc];
    u8 blobshadow_alpha; // 0x17e
    u8 pad17f[0x1cc - 0x17f];
};

struct ModelCharacter_00424ce0 {
    u8 pad0[0x4 - 0x0];
    u32 model_flags; // 0x4
    u8 pad8[0x24 - 0x8];
    ModelConfig_00424ce0 *game_character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 collision_radius; // 0x30
};

struct ModelHierarchy_00424ce0 {
    u8 pad0[0x1a0 - 0x0];
    u8 suppress_shadow_points; // 0x1a0
};

struct Model_00424ce0 {
    i16 model_id; // 0x0
    u8 pad2[0x4 - 0x2];
    ModelHierarchy_00424ce0 *hierarchy; // 0x4
    u8 pad8[0x14 - 0x8];
    void *points_of_interest[20]; // 0x14
};

struct ModelLevel_00424ce0 {
    u8 pad0[0xa9 - 0x0];
    u8 blobshadow_alpha; // 0xa9
};

struct ModelWorld_00424ce0 {
    u8 pad0[0x12c - 0x0];
    ModelLevel_00424ce0 *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    void *debris; // 0x138
    u8 pad13c[0x2ad0 - 0x13c];
    struct LEVEL_OBJECT_RUNTIME_s *level_objects; // 0x2ad0
};

struct ModelObject_00424ce0 {
    u8 pad0[0x54 - 0x0];
    ModelCharacter_00424ce0 *character; // 0x54
    u8 pad58[0x80 - 0x58];
    NUVEC collision_position; // 0x80
    u8 pad8c[0xa8 - 0x8c];
    f32 scale; // 0xa8
    u8 padac[0xb8 - 0xac];
    NUMTX matrix; // 0xb8
    u8 padf8[0x220 - 0xf8];
    f32 shadow_y; // 0x220
    u8 pad224[0x24f - 0x224];
    i8 surface_type; // 0x24f
    u8 pad250[0x1374 - 0x250];
    u32 flags1374; // 0x1374
    u8 pad1378[0x13b4 - 0x1378];
    f32 surface_normal_y; // 0x13b4
    u8 pad13b8[0x13d4 - 0x13b8];
    u8 joint_animation[0x68]; // 0x13d4
    u8 pad143c[0x1488 - 0x143c];
    f32 bottom; // 0x1488
    f32 top;    // 0x148c
    u8 pad1490[0x14b8 - 0x1490];
    f32 shadow_opacity; // 0x14b8
    u8 pad14bc[0x14fa - 0x14bc];
    u16 shadow_pitch; // 0x14fa
    u16 shadow_roll;  // 0x14fc
    u8 pad14fe[0x150c - 0x14fe];
    i16 character_id; // 0x150c
    u8 pad150e[0x1521 - 0x150e];
    u8 joint_count; // 0x1521
};

struct ModelMatrices_00424ce0 {
    NUMTX matrices[0x100];
};

struct Unk42e480;
extern CHEAT_s g_unk00909a24;
extern i16 id_MOUSEDROID;
extern i32 g_unk00995724;
extern i32 g_unk00934bcc;
extern i32 g_unk00937ec4;
extern u32 g_unk009359cc[][7];
extern i32 drawcharactermodel_keepmergeaction;
void ResetShadowMapRendering(void);
void EnableShadowMapRendering(i32 enable);
i32 FUN_00591690(void *model, void *character, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *locators, void *object, u32 flags, void *joint_animation, i32 joint_count, i32 paused, f32 elapsed, void *matrices,
                 void *draw_layers, void *debris);
void FUN_00435240(i32 count, GameObject_s **object);
f32 FUN_00429da0(Unk42e480 *object);
void FUN_006f5710(nuvec_s *position, f32 radius, i32 alpha, u16 pitch, u16 yaw, u16 roll);

// from lb1 batman/unk_0041d1c0.cpp
i32 GameDrawCharacterModel(char *model_, void *animation, NUMTX *matrix, NUMTX *secondary, NUMTX *reflection, NUMTX *locators,
                           char *object_, u32 flags, void *character) {
    Model_00424ce0 *model = (Model_00424ce0 *)model_;
    ModelObject_00424ce0 *object = (ModelObject_00424ce0 *)object_;
    NUMTX special_matrix;
    NUMTX scaled_matrix;
    NUMTX scaled_reflection;
    ModelMatrices_00424ce0 output_matrices;
    i32 drag_bomb;
    i32 complex_shadow;
    i32 result;
    i32 i;
    i32 alpha;
    f32 radius;
    u8 level_alpha;
    ModelConfig_00424ce0 *config;
    drag_bomb = 0;
    if (object != NULL && object->character_id == g_unk00908850 && Cheat_IsOn(&g_unk00909a24) &&
        ((ModelWorld_00424ce0 *)WORLD)->level_objects[367].active != 0) {
        ResetShadowMapRendering();
        special_matrix = *matrix;
        drag_bomb = 1;
        NuSpecialDrawAt(&((ModelWorld_00424ce0 *)WORLD)->level_objects[367].special, &special_matrix);
        if (reflection != NULL) {
            special_matrix = *reflection;
            NuRndrStartReflectionRender(1);
            NuSpecialDrawAt(&((ModelWorld_00424ce0 *)WORLD)->level_objects[367].special, &special_matrix);
            NuRndrEndReflectionRender();
        }
        NUVEC half_scale;
        half_scale.x = half_scale.y = half_scale.z = 0.5f;
        scaled_matrix = *matrix;
        matrix = &scaled_matrix;
        NuMtxPreScale(matrix, &half_scale);
        if (reflection != NULL) {
            scaled_reflection = *reflection;
            reflection = &scaled_reflection;
            NuMtxPreScale(reflection, &half_scale);
        }
    }
    complex_shadow = 0;
    if (object != NULL && (object->character->model_flags & 0x10000) != 0) {
        model->hierarchy->suppress_shadow_points = 0;
        if (reflection != NULL) {
            ConfigureComplexShadow((GAMEOBJECT *)object);
            complex_shadow = 1;
        }
    } else {
        model->hierarchy->suppress_shadow_points = 1;
    }
    drawcharactermodel_keepmergeaction = g_unk00995724;
    MakeLayerList = ((ModelConfig_00424ce0 *)GCDataList)[model->model_id].make_layer_list;
    if (character == NULL && object != NULL) {
        character = object->character;
    }
    result = FUN_00591690(model, character, animation, matrix, secondary, reflection, NULL, locators, object, flags,
                          object != NULL && g_unk00934bcc != 0 ? object->joint_animation : NULL,
                          object != NULL && g_unk00934bcc != 0 ? object->joint_count : 0, Paused, FRAMETIME, &output_matrices,
                          (void *)FUN_00435240, ((ModelWorld_00424ce0 *)WORLD)->debris);
    if (result == 0) {
        if (object != NULL && locators != NULL) {
            for (i = 0; i < 20; i++) {
                if (model->points_of_interest[i] != NULL) {
                    locators[i] = object->matrix;
                    *(NUVEC *)&locators[i].m30 = object->collision_position;
                    locators[i].m31 = locators[i].m31 - (object->top + object->bottom) * object->scale * 0.5;
                }
            }
        }
    } else if (object == NULL || ((object->flags1374 & 0x10000000) == 0 && (object->character->model_flags & 0x10000) == 0)) {
        if (secondary != NULL && object != NULL) {
            level_alpha = ((ModelWorld_00424ce0 *)WORLD)->current_level->blobshadow_alpha;
            if (level_alpha > 0 && object->shadow_opacity > 0.0f && object->surface_normal_y > 0.0f &&
                (object->shadow_y == -1.0f || (g_unk009359cc[object->surface_type][0] & 1) == 0)) {
                if (object->character_id == id_MOUSEDROID && ((ModelWorld_00424ce0 *)WORLD)->level_objects[204].active != 0) {
                    special_matrix = *secondary;
                    NuSpecialDrawAtAlpha(&((ModelWorld_00424ce0 *)WORLD)->level_objects[204].special, &special_matrix,
                                         object->shadow_opacity * object->surface_normal_y);
                } else if (g_unk00937ec4 != 0) {
                    config = object->character->game_character;
                    if (config->blobshadow_alpha < 0xff) {
                        alpha = config->blobshadow_alpha;
                    } else {
                        alpha = level_alpha;
                    }
                    if (alpha > 0) {
                        if (config->blobshadow_size < 99.0f) {
                            radius = config->blobshadow_size;
                        } else {
                            radius = object->character->collision_radius;
                        }
                        if (radius > 0.0f) {
                            radius = FUN_00429da0((Unk42e480 *)object) * radius;
                            FUN_006f5710((nuvec_s *)&secondary->m30, object->scale * radius,
                                         (i32)(alpha * object->shadow_opacity * object->surface_normal_y), object->shadow_pitch, 0,
                                         object->shadow_roll);
                        }
                    }
                }
            }
        }
    }
    if (complex_shadow != 0) {
        ConfigureComplexShadow(NULL);
    }
    if (drag_bomb != 0) {
        EnableShadowMapRendering(0);
    }
    return result;
}

struct DrawCharacterConfig_00425790 {
    u8 pad0[0x124];
    void *shadow_locators; // 0x124
};

struct DrawCharacter_00425790 {
    u8 pad0[0x24];
    DrawCharacterConfig_00425790 *game_character; // 0x24
    u8 pad28[0x30 - 0x28];
    f32 model_scale; // 0x30
    u8 pad34[0x3c - 0x34];
    f32 collision_radius; // 0x3c
};

struct DrawObject_00425790 {
    u8 pad0[0x54 - 0x0];
    DrawCharacter_00425790 *p54; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0xa8 - 0x68];
    f32 scale; // 0xa8
    u8 padac[0xb8 - 0xac];
    numtx_s matrix;           // 0xb8
    numtx_s shadow_matrix;    // 0xf8
    numtx_s reflected_matrix; // 0x138
    u8 pad178[0x1f8 - 0x178];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    u8 pad200[0x21c - 0x200];
    f32 shadow_height; // 0x21c
    u8 pad220[0x244 - 0x220];
    u16 pitch_angle; // 0x244
    u16 yaw_angle;   // 0x246
    u16 roll_angle;  // 0x248
    u8 pad24a[0x254 - 0x24a];
    u8 on_screen; // 0x254
    u8 pad255[0x257 - 0x255];
    u8 dead; // 0x257
    u8 b258; // 0x258
    u8 pad259[0x9a8 - 0x259];
    u8 *techno; // 0x9a8
    u8 pad9ac[0x9c3 - 0x9ac];
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    u8 context; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u32 flags9cc; // 0x9cc
    u8 pad9d0[0x1080 - 0x9d0];
    numtx_s orientation; // 0x1080
    u8 pad10c0[0x1280 - 0x10c0];
    i16 movement_lean_angle;  // 0x1280
    i16 secondary_lean_angle; // 0x1282
    i16 tertiary_lean_angle;  // 0x1284
    u8 pad1286[0x1288 - 0x1286];

    union {
        u32 flags1288;

        struct {
            u32 : 28;
            u32 was_b258 : 1;
        };
    }; // 0x1288

    u32 flags128c; // 0x128c
    u8 pad1290[0x1314 - 0x1290];
    nuvec_s render_offset; // 0x1314
    u8 pad1320[0x1374 - 0x1320];
    u32 flags1374; // 0x1374

    union {
        u32 flags1378;

        struct {
            u32 : 9;
            u32 was_on_screen : 1;
        };
    }; // 0x1378

    u8 pad137c[0x1488 - 0x137c];
    f32 bottom; // 0x1488
    u8 pad148c[0x14a4 - 0x148c];
    f32 death_delay;       // 0x14a4
    f32 death_time;        // 0x14a8
    f32 reflection_height; // 0x14ac
    u8 pad14b0[0x14b4 - 0x14b0];
    f32 camera_distance; // 0x14b4
    u8 pad14b8[0x14fa - 0x14b8];
    u16 shadow_pitch; // 0x14fa
    u16 shadow_roll;  // 0x14fc
    u8 pad14fe[0x150c - 0x14fe];
    i16 character_id; // 0x150c
    u8 pad150e[0x151b - 0x150e];
    u8 dont_draw_frames; // 0x151b
    u8 pad151c;
    u8 b151d;              // 0x151d
    u8 orientation_mode;   // 0x151e
    u8 reflection_enabled; // 0x151f
    u8 reflection_active;  // 0x1520
    u8 pad1521[0x15b0 - 0x1521];
};

struct DrawLevel_00425790 {
    u8 pad0[0xd0];
    f32 reflect_y; // 0xd0
    u8 padd4[0xdd - 0xd4];
    u8 reflect_range; // 0xdd
};

struct CamPosView;
void FUN_005cc1d0(GameObject_s *object, nuvec_s *out);
void FUN_0059fdc0(GameObject_s *object, nuvec_s *out);
void FUN_005e64e0(CamPosView *view, nuvec_s *out);
void FUN_004bcd90(GameObject_s *object, numtx_s *matrix);
void FUN_00669ec0(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern i16 id_ATST;

// from lb1 batman/unk_0041d1c0.cpp
i32 DrawGameObjectsProcess(void) {
    DrawObject_00425790 *object;
    i32 index;
    nuvec_s position;
    nuvec_s scale;
    f32 drop_scale;
    numtx_s matrix;
    numtx_s orientation;
    numtx_s reflected;
    numtx_s shadow;
    nuvec_s displacement;
    f32 offset;
    i32 angle;
    object = (DrawObject_00425790 *)Obj;
    for (index = 0; index < HIGHGAMEOBJECT; index++, object++) {
        object->flags1f8 |= 0x800;
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0) {
            continue;
        }
        if (object->dont_draw_frames != 0) {
            object->dont_draw_frames--;
            continue;
        }
        object->flags128c &= ~0x10u;
        object->was_b258 = object->b258;
        object->b258 = 0;
        if (object->dead != 0 && (object->death_time > 0.0f || object->death_delay == 0.0f)) {
            continue;
        }
        if ((object->flags1288 & 0x20) != 0 && object->context != 0x23 && object->context != 0x24) {
            continue;
        }
        if (object->context == 0xf && object->context_phase == 1 && object->techno != NULL && (object->techno[0xae] & 4) == 0) {
            continue;
        }
        if (object->context == 0x68 && object->context_phase == 1) {
            continue;
        }
        if (object->context == 0x3b) {
            continue;
        }
        if (object->context == 0x39) {
            continue;
        }
        if (object->context == 0x71 && (object->flags9cc & 1) != 0) {
            continue;
        }
        if (object->context == 0x5b) {
            FUN_005cc1d0((GameObject_s *)object, &position);
        } else if (object->context == 0x46 || object->context == 0x6b || object->context == 0x6c) {
            FUN_0059fdc0((GameObject_s *)object, &position);
        } else if (object->context == 0x62) {
            FUN_005e64e0((CamPosView *)object, &position);
        } else {
            position = object->position;
        }
        if ((object->flags1f8 & 0x100) != 0) {
            position.y = object->bottom * object->scale + position.y;
        }
        NuVecAdd(&position, &position, &object->render_offset);
        object->was_on_screen = object->on_screen;
        object->on_screen = 1;
        scale.x = object->scale;
        drop_scale = FUN_00429da0((Unk42e480 *)object);
        scale.x = drop_scale * scale.x;
        scale.y = scale.z = scale.x;
        NuMtxSetScale(&matrix, &scale);
        switch (object->orientation_mode) {
            case 0:
                NuMtxSetRotationYInline(&orientation.m00, 0x8000);
                if (object->pitch_angle != 0) {
                    NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
                }
                angle = object->yaw_angle;
                if (angle != 0) {
                    NuMtxRotateYInline(&orientation.m00, angle);
                }
                if (object->roll_angle != 0) {
                    NuMtxRotateZInline(&orientation.m00, object->roll_angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
            case 1:
                NuMtxSetRotationYInline(&orientation.m00, object->yaw_angle + 0x8000);
                if (object->pitch_angle != 0) {
                    NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
                }
                if (object->roll_angle != 0) {
                    NuMtxRotateZInline(&orientation.m00, object->roll_angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
            case 3:
                NuMtxSetRotationYInline(&orientation.m00, 0x8000);
                if (object->roll_angle != 0) {
                    NuMtxRotateZInline(&orientation.m00, object->roll_angle);
                }
                if (object->pitch_angle != 0) {
                    NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
                }
                angle = object->yaw_angle;
                if (angle != 0) {
                    NuMtxRotateYInline(&orientation.m00, angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
            case 4:
                matrix = object->orientation;
                NuMtxPreScale(&matrix, &scale);
                NuMtxPreRotateY(&matrix, 0x8000);
                NuMtxTranslate(&matrix, &position);
                break;
            case 5:
                matrix = object->orientation;
                NuMtxPreScale(&matrix, &scale);
                NuMtxPreRotateY(&matrix, 0x8000);
                break;
            default:
                NuMtxSetRotationYInline(&orientation.m00, object->yaw_angle + 0x8000);
                if (object->roll_angle != 0) {
                    NuMtxRotateZInline(&orientation.m00, object->roll_angle);
                }
                if (object->pitch_angle != 0) {
                    NuMtxRotateXInline(&orientation.m00, object->pitch_angle);
                }
                NuMtxMulVU0(&matrix, &matrix, &orientation);
                NuMtxTranslate(&matrix, &position);
                break;
        }
        if (object->movement_lean_angle != 0) {
            NuMtxPreRotateZ(&matrix, object->movement_lean_angle);
        }
        if (object->secondary_lean_angle != 0) {
            NuMtxPreRotateX(&matrix, object->secondary_lean_angle);
        }
        if (object->tertiary_lean_angle != 0) {
            NuMtxPreRotateY(&matrix, object->tertiary_lean_angle);
        }
        FUN_004bcd90((GameObject_s *)object, &matrix);
        if (object->orientation_mode != 4 && (object->context == 0x23 || object->context == 0x24)) {
            offset = object->p54->model_scale * object->p54->collision_radius * 7.5;
            if (object->context == 0x23) {
                offset = (1.0f - drop_scale) * offset;
            } else {
                offset = -((1.0f - drop_scale) * offset);
            }
            FUN_00669ec0(&displacement, &v001, &orientation);
            NuVecScale(&displacement, &displacement, offset);
            NuVecAdd((nuvec_s *)&matrix.m30, (nuvec_s *)&matrix.m30, &displacement);
        }
        if (object->b151d < 2 &&
            (object->character_id == id_ATST || object->character_id == id_ATST_LOWRES || object->character_id == id_ATAT)) {
            matrix.m31 += object->bottom * object->scale;
        }
        object->matrix = matrix;
        if (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f) {
            object->on_screen = 0;
            continue;
        }
        object->flags1f8 ^= 0x800;
        object->flags1374 &= ~0x80000u;
        object->reflection_active = 0;
        if (object->reflection_enabled != 0 && object->reflection_height != 2000000.0 &&
            object->camera_distance < (f32)((DrawLevel_00425790 *)WORLD->current_level)->reflect_range) {
            object->reflection_active = (u8)MatrixReflection(&matrix, object->reflection_enabled, object->reflection_height,
                                                             ((DrawLevel_00425790 *)WORLD->current_level)->reflect_y, &reflected);
            object->reflected_matrix = reflected;
        }
        if (object->dead == 0 && object->shadow_height != 2000000.0 && (object->flags1f8 & 0x40) != 0 &&
            object->p54->game_character->shadow_locators == NULL) {
            NuMtxCopyInline(&shadow.m00, &vumtx_identity.m00);
            NuMtxRotateYInline(&shadow.m00, object->yaw_angle + 0x8000);
            if (object->shadow_roll != 0) {
                NuMtxRotateZInline(&shadow.m00, object->shadow_roll);
            }
            if (object->shadow_pitch != 0) {
                NuMtxRotateXInline(&shadow.m00, object->shadow_pitch);
            }
            shadow.m30 = object->position.x;
            object->flags1374 |= 0x80000;
            shadow.m31 = object->shadow_height + (f64)0.005f;
            shadow.m32 = object->position.z;
            object->shadow_matrix = shadow;
        }
    }
    return 0;
}

struct Config_00426120 { // size 0x1cc
    u8 pad0[0xf8 - 0x0];
    u32 flagsf8; // 0xf8
    u8 padfc[0x16c - 0xfc];
    i16 weapon_model; // 0x16c
    u8 pad16e[0x180 - 0x16e];
    i8 weapon_locator[4]; // 0x180
    u8 pad184[0x1a1 - 0x184];
    u8 sabre_color; // 0x1a1
    u8 pad1a2[0x1cc - 0x1a2];
};

struct Character_00426120 { // size 0x48
    u8 pad0[0x4 - 0x0];
    u32 flags; // 0x04
    u8 pad8[0x24 - 0x8];
    Config_00426120 *config; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct Model_00426120 {
    u8 pad0[0x14 - 0x0];
    void *points_of_interest[1]; // 0x14
};

struct Object_00426120 {
    u8 pad0[0x50 - 0x0];
    Model_00426120 *model;         // 0x50
    Character_00426120 *character; // 0x54
    u8 pad58[0x24c - 0x58];
    i8 player_index; // 0x24c
    u8 pad24d[0x9c5 - 0x24d];
    u8 character_context; // 0x9c5
    u8 pad9c6[0xb80 - 0x9c6];
    numtx_s locator_matrices[20]; // 0xb80
    u8 pad1080[0x10cc - 0x1080];
    nuvec_s weapon_shake; // 0x10cc
    u8 pad10d8[0x123c - 0x10d8];
    f32 powerup_time; // 0x123c
    u8 pad1240[0x1374 - 0x1240];
    u32 flags1374; // 0x1374
    u8 pad1378[0x14ac - 0x1378];
    f32 reflection_y; // 0x14ac
    u8 pad14b0[0x150c - 0x14b0];
    i16 character_id; // 0x150c
    u8 pad150e[0x151f - 0x150e];
    u8 reflection_enabled; // 0x151f
};

struct Level_00426120 {
    u8 pad0[0xd0 - 0x0];
    f32 reflect_y; // 0xd0
};

struct World_00426120 {
    u8 pad0[0x12c - 0x0];
    Level_00426120 *current_level; // 0x12c
    u8 pad130[0x2ad0 - 0x130];
    LEVEL_OBJECT_RUNTIME_s *level_objects; // 0x2ad0
};

struct ItemType_00426120 {
    u8 pad0[0xf4 - 0x0];
    nuhspecial_s special; // 0xf4
};

struct Unk5f1330Obj;
extern i32 g_unk00995728;
i32 LevelObject_GetReflection(i32 index);

// from lb1 batman/unk_0041d1c0.cpp
static void DrawWeapons(GameObject_s *obj, i32 draw_reflection, f32 scale) {
    Object_00426120 *object = (Object_00426120 *)obj;
    u16 angle = 0;
    i32 ids[4] = {-1, -1, -1, -1};
    i32 main_id = -1;
    i32 reflections[4] = {-1, -1, -1, -1};
    nuhspecial_s *specials[4] = {NULL, NULL, NULL, NULL};
    i32 sabre = 0;
    PLAYERITEM_s *item;
    i32 slot;
    if (g_unk00935184 != 0) {
        return;
    }
    item = (PLAYERITEM_s *)PlayerItems_CurrentItem((Unk5f1330Obj *)object);
    if (scale <= 0.0f || (object->character->config->flagsf8 & 0x800000) != 0) {
        return;
    }
    for (slot = 0; slot < 4; slot++) {
        Config_00426120 *config = object->character->config;
        i32 locator = config->weapon_locator[slot];
        if (locator != -1 && object->model->points_of_interest[locator] != NULL) {
            i32 red = 0;
            i32 blue = 0;
            i32 purple = 0;
            i32 green = 0;
            i32 count;
            i32 i;
            if (item == NULL) {
                ids[0] = config->weapon_model;
            }
            if (ids[0] != -1) {
                if (object->character_id == id_JangoFett) {
                    angle = 0xd1c8;
                } else if (ids[0] == 0x8f || ids[0] == 0x91 || ids[0] == 0x93 || ids[0] == 0x95) {
                    if (object->player_index != -1 && Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE])) {
                        red = 1;
                    } else if (object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object)) {
                        blue = 1;
                    } else if (ids[0] == 0x8f) {
                        red = 1;
                    } else if (ids[0] == 0x91) {
                        green = 1;
                    } else if (ids[0] == 0x93) {
                        purple = 1;
                    } else {
                        blue = 1;
                    }
                    FUN_00420a30((GameObject_s *)object, red, ids, green, purple, blue, &main_id);
                    sabre = 1;
                }
            } else if (StartupGameFlag0) {
                if (item != NULL) {
                    ids[0] = item->type->level_object;
                    specials[0] = &((ItemType_00426120 *)item->type)->special;
                }
                if (g_unk00995728 != 0 && ids[0] != -1 && ((World_00426120 *)WORLD)->level_objects[ids[0]].active != 0) {
                    specials[0] = &((World_00426120 *)WORLD)->level_objects[ids[0]].special;
                    ids[0] = -1;
                }
                if (ids[0] == -1 && specials[0] == NULL) {
                    continue;
                }
            } else if (StartupGameFlag1) {
                if ((object->character->flags & 0x90) == 0x80) {
                    ids[0] = 0xd;
                } else {
                    if (object->character_id == g_unk00908910) {
                        if (object->flags1374 & 0x800) {
                            green = 1;
                        } else {
                            purple = 1;
                        }
                    } else if (AnakinGreenSabre((GAMEOBJECT *)object)) {
                        green = 1;
                    } else if (config->sabre_color == 0) {
                        red = 1;
                    } else if (config->sabre_color == 1) {
                        green = 1;
                    } else if (config->sabre_color == 2) {
                        purple = 1;
                    } else if (config->sabre_color == 3) {
                        blue = 1;
                    }
                    if ((red || green || purple || blue) && object->player_index != -1 && Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE])) {
                        red = 1;
                        blue = 0;
                        purple = 0;
                        green = 0;
                    } else if ((red || green || purple || blue) && object->player_index != -1 && FUN_00422bb0((Unk426f80Obj *)object)) {
                        blue = 1;
                        purple = 0;
                        green = 0;
                        red = 0;
                    } else if (green && object->character_id == g_unk0090889c && (slot == 0 || slot == 3)) {
                        green = 0;
                        purple = 1;
                    }
                    if (red || green || purple || blue) {
                        FUN_00420a30((GameObject_s *)object, red, ids, green, purple, blue, &main_id);
                        sabre = 1;
                    }
                }
            } else if (object->character_id == id_henchman) {
                ids[0] = 0xc;
            } else if (object->character_context == 0x56) {
                ids[0] = 0x12f;
            } else if (object->character->flags & 0x80) {
                ids[0] = 0xc;
            }
            count = 0;
            for (i = 0; i < 4; i++) {
                if (ids[i] != -1) {
                    if (i != 3) {
                        count++;
                    }
                    reflections[i] = LevelObject_GetReflection(ids[i]);
                } else if (specials[i] != NULL && i != 3) {
                    count++;
                }
            }
            if (count > 0) {
                numtx_s weapon_matrix;
                numtx_s main_matrix;
                numtx_s original;
                numtx_s reflected;
                nuvec_s size;
                i32 second_blade;
                i32 passes;
                size.x = size.y = size.z = scale;
                weapon_matrix = object->locator_matrices[locator];
                if (main_id != -1) {
                    nuvec_s main_size;
                    main_matrix = object->locator_matrices[locator];
                    main_size.x = scale + scale;
                    main_size.x = main_size.x > 1.0f ? 1.0f : main_size.x;
                    main_size.y = main_size.z = main_size.x;
                    NuMtxPreScale(&main_matrix, &main_size);
                }
                second_blade = 0;
                if (angle != 0) {
                    NuMtxPreRotateX(&weapon_matrix, angle);
                }
                NuMtxPreScale(&weapon_matrix, &size);
                original = weapon_matrix;
                for (passes = 1; passes > 0; passes--) {
                    for (i = 0; i < 4; i++) {
                        if (second_blade && ids[i] == main_id) {
                            continue;
                        }
                        if (ids[i] != -1) {
                            numtx_s *m;
                            if (i == 3) {
                                weapon_matrix.m30 = object->weapon_shake.x + weapon_matrix.m30;
                                weapon_matrix.m31 = object->weapon_shake.y + weapon_matrix.m31;
                                weapon_matrix.m32 = object->weapon_shake.z + weapon_matrix.m32;
                            }
                            m = (ids[i] == main_id) ? &main_matrix : &weapon_matrix;
                            Draw3DObjectMtx(0, ids[i], m);
                            if (draw_reflection != 0) {
                                i32 reflection = reflections[i];
                                if (reflection == -1 || ((World_00426120 *)WORLD)->level_objects[reflection].active == 0) {
                                    reflection = ids[i];
                                }
                                if (MatrixReflection(m, object->reflection_enabled, object->reflection_y,
                                                     ((World_00426120 *)WORLD)->current_level->reflect_y, &reflected) != 0) {
                                    NuRndrStartReflectionRender(0);
                                    Draw3DObjectMtx(0, reflection, &reflected);
                                    NuRndrEndReflectionRender();
                                }
                            }
                        } else if (specials[i] != NULL) {
                            if (i == 3) {
                                weapon_matrix.m30 = object->weapon_shake.x + weapon_matrix.m30;
                                weapon_matrix.m31 = object->weapon_shake.y + weapon_matrix.m31;
                                weapon_matrix.m32 = object->weapon_shake.z + weapon_matrix.m32;
                            }
                            NuSpecialDrawAt(specials[i], &weapon_matrix);
                        }
                    }
                    if (!second_blade && object->character_id == g_unk009087b4 && object->player_index != -1 &&
                        (Cheat_IsOn(&g_unk009099e8[CHEAT_DARKSIDE]) ||
                         (object->player_index != -1 && (Cheat_IsOn(&g_unk009099e8[CHEAT_SUPERSABRES]) || object->powerup_time > 0.0f)))) {
                        weapon_matrix = original;
                        size.x = size.z = 1.0f;
                        size.y = -1.0f;
                        second_blade = 1;
                        NuMtxPreScale(&weapon_matrix, &size);
                        passes++;
                    }
                }
            }
        }
        if (sabre && object->character_id != g_unk0090889c) {
            return;
        }
    }
}

struct Unk434040Obj {
    u8 gap0[0x9c3 - 0x0];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 id;
};

extern "C" NUCAMERA CameraMtx;
extern "C" i32 VehicleArea;
extern f32 DrawGameObjectsVehicleFarClip;
extern f32 DrawGameObjectsFarClip;

extern "C" void DrawGameObjectsDraw(i32 a);

struct Unk42a990Obj {
    u8 gap0[0x50 - 0x0];
    char *f50;
    u8 gap54[0x14ac - 0x54];
    f32 f1548;
    u8 pad14b0[0x151f - 0x14b0];
    u8 f15c3;
    u8 f1520;
    u8 pad1521[0x1524 - 0x1521];
};

struct Unk42a990CharSys {
    char pad0[0x18];
    char *f18;
    u16 *f1c;
};

struct CharSysView2 {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

struct CharSysModelData {
    char pad0[4];
    u32 model_flags;
    char pad8[0x24 - 8];
    char *game; // 0x24
    char pad28[0x48 - 0x28];
};

struct CharSysSpawnView {
    char pad0[0x1c];
    i16 *char_map;
    CharSysModelData *char_data;
};

i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *out);

struct Unk42a990WorldPlayer {
    char padd[0xd0];
    f32 fd0;
};

struct Unk42a990World {
    char pad0[0x12c];
    Unk42a990WorldPlayer *f12c;
};

extern WORLDINFO_s *WORLD;
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix, numtx_s *secondary, numtx_s *reflection, numtx_s *auxiliary,
                           char *object, u32 flags, void *character_data);

// from lb1 legogame/unk_0041d1c0.cpp
static void FUN_00426ae0(i32 locator, numtx_s *override_matrix, Unk42a990Obj *obj, i32 ci, numtx_s *joints, i32 a4, i32 a6, i32 a7) {
    i16 model_index;
    char *model;
    numtx_s matrix;
    numtx_s reflected;
    numtx_s *reflection;
    if (override_matrix == 0 && (locator == -1 || *(i32 *)(obj->f50 + locator * 4 + 0x14) == 0)) {
        return;
    }
    model_index = ((Unk42a990CharSys *)apicharsys)->f1c[ci];
    if (model_index == -1) {
        return;
    }
    model = ((Unk42a990CharSys *)apicharsys)->f18 + model_index * 0x6c;
    if (override_matrix != 0) {
        matrix = *override_matrix;
    } else {
        matrix = joints[locator];
    }
    if (obj->f1520 != 0 && obj->f1548 != 2000000.0 &&
        MatrixReflection(&matrix, obj->f15c3, obj->f1548, ((Unk42a990World *)WORLD)->f12c->fd0, &reflected) != 0) {
        reflection = &reflected;
    } else {
        reflection = 0;
    }
    GameDrawCharacterModel((char *)model, (void *)a6, (numtx_s *)&matrix, 0, (numtx_s *)reflection, (numtx_s *)a4, 0, a7, 0);
}

void Unk_InlineUser_00426ae0(i32 locator, numtx_s *override_matrix, Unk42a990Obj *obj, i32 ci, numtx_s *joints, i32 a4, i32 a6, i32 a7) {
    FUN_00426ae0(locator, override_matrix, obj, ci, joints, a4, a6, a7);
}

typedef void (*PostAnimateFn)(char *);
i32 SetUnk00581890(i32 value);

struct Unk42cbd0Locators {
    u32 unknown_0 : 4;
    u32 locators_updated : 1;
};

extern i32 drawcharactermodel_locatorsupdated;
static void FUN_004273c0(void *object);
void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha, void *object);
extern f32 ForceGlowTime;
void FUN_00619160(struct SnakeObject_s *object);

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_00426c30(Unk42a990Obj *obj, i32 ci, i32 locator, numtx_s *joints, i32 a4, numtx_s *override_matrix, i32 a6) {
    FUN_00426ae0(locator, override_matrix, obj, ci, joints, a4, a6, -1);
}

struct AnimPacket_00426c60 { // size 0x48
    ANIMPACKET packet;       // 0x00
    u32 unknown_44;          // 0x44
};

struct Config_00426c60 { // size 0x1cc
    u8 pad0[0xf8 - 0x0];
    u32 flagsf8; // 0xf8
    u8 padfc[0x108 - 0xfc];
    i32 layer_mask; // 0x108
    u8 pad10c[0x190 - 0x10c];
    i8 b190; // 0x190
    u8 pad191[0x19c - 0x191];
    i8 b19c; // 0x19c
    u8 pad19d[0x1a7 - 0x19d];
    i8 b1a7; // 0x1a7
    u8 pad1a8[0x1cc - 0x1a8];
};

struct Character_00426c60 { // size 0x48
    u8 pad0[0x24 - 0x0];
    Config_00426c60 *config; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct AnimConfig_00426c60 {
    i32 i00;
    u32 flags; // 0x04
};

struct Model_00426c60 {
    u8 pad0[0x8 - 0x0];
    AnimConfig_00426c60 **animation_configs; // 0x08
};

struct Suit_00426c60 {
    u8 pad0[0xc - 0x0];
    u8 flags; // 0x0c
};

struct Object_00426c60 {
    u8 pad0[0x8 - 0x0];
    AnimPacket_00426c60 anim_packet; // 0x08
    Model_00426c60 *model;           // 0x50
    Character_00426c60 *character;   // 0x54
    u8 pad58[0xb8 - 0x58];
    numtx_s matrix; // 0xb8
    u8 padf8[0x9e0 - 0xf8];
    MINIANIMPACKET mini_anim_packet; // 0x9e0
    u8 pada04[0x112c - 0xa04];
    Suit_00426c60 *suit; // 0x112c
    u8 pad1130[0x137c - 0x1130];
    u32 flags137c; // 0x137c
    u8 pad1380[0x150c - 0x1380];
    i16 character_id; // 0x150c
};

struct World_00426c60 {
    u8 pad0[0x521c - 0x0];
    struct List004bb050 *rails; // 0x521c
};

struct Item_00426c60 {
    u8 pad0[0xf4 - 0x0];
    nuhspecial_s special; // 0xf4
};

struct Unk591340Info;
struct RAILSYS_s;
struct MINIANIMPACKET_s;
struct ANIMPACKET_s;
extern i16 id_GLIDE_PACK;
extern i16 g_unk0090872c;
extern i16 g_unk00908730;
extern i16 g_unk009089d8;
extern "C" {
    extern i16 id_PENGUIN;
    extern i16 id_UMBRELLA;
}
i32 Unk591340(Unk591340Info *info, i32 a, i32 b);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini, ANIMPACKET_s *packet);
void DrawObjectOnCharacter(WORLDINFO_s *world, GameObject_s *object, i32 locator, nuhspecial_s *special, i32 a, i32 b, numtx_s *matrix,
                           i32 c, u32 layers, numtx_s *rotation, nuvec_s *offset, f32 scale, f32 scale2, i32 d, numtx_s *e);
i32 Rail_GetRailId(RAILSYS_s *rails, GameObject_s *object);
i32 Rail_GetObjectId(List004bb050 *rails, i32 rail, i32 a);
char *Rail_GetMiniAnim(List004bb050 *rails, i32 rail, i32 a);
char *Rail_GetPoiMtx(List004bb050 *rails, i32 rail, i32 a);
i16 PlayerItemType_FindIXFromName(char *name);

void FUN_00426c60(GameObject_s *obj, numtx_s *joints) {
    Object_00426c60 *object = (Object_00426c60 *)obj;
    AnimPacket_00426c60 packet;
    numtx_s rotation;
    ANIMPACKET *anim_packet = NULL;
    numtx_s *override_matrix = NULL;
    i32 a4 = 0;
    i32 id = -1;
    i32 locator = object->character->config->b1a7;
    i32 rail;
    i32 item_locator;
    i32 draw_spade;
    World_00426c60 *world = (World_00426c60 *)WorldInfo_CurrentlyActive();
    if (object->suit != NULL && (object->suit->flags & 2) != 0) {
        if (object->character_id == g_unk00908708) {
            id = id_GLIDE_PACK;
            AnimPacket_MiniToFull((MINIANIMPACKET_s *)&object->mini_anim_packet, (ANIMPACKET_s *)&packet.packet);
            anim_packet = &packet.packet;
        }
    } else if (object->character_id == g_unk0090872c &&
               (AnimPlaying(&object->anim_packet.packet, 0x51, 1, 1) || AnimPlaying(&object->anim_packet.packet, 0x55, 1, 1) ||
                AnimPlaying(&object->anim_packet.packet, 0x56, 1, 1) || AnimPlaying(&object->anim_packet.packet, 0x122, 1, 1) ||
                AnimPlaying(&object->anim_packet.packet, 0x123, 1, 1) || AnimPlaying(&object->anim_packet.packet, 0x124, 1, 1) ||
                AnimPlaying(&object->anim_packet.packet, 0x94, 1, 1))) {
        id = g_unk00908730;
        packet = object->anim_packet;
        if (packet.packet.blending != 0 && (g_unk00917eb8[packet.packet.blend_target_animation].flags & 0xc0) == 0 &&
            packet.packet.blend_target_animation != 0x94) {
            id = -1;
        } else {
            anim_packet = &packet.packet;
        }
    } else if (object->character_id == id_PENGUIN) {
        id = id_UMBRELLA;
        AnimPacket_MiniToFull((MINIANIMPACKET_s *)&object->mini_anim_packet, (ANIMPACKET_s *)&packet.packet);
        anim_packet = &packet.packet;
    } else if (object->character_id == g_unk009089d8 ||
               ((object->character->config->flagsf8 & 0x80000000) != 0 && (object->flags137c & 0x100000) == 0)) {
        if (Unk591340((Unk591340Info *)&object->anim_packet, object->character_id, g_unk00908730)) {
            id = g_unk00908730;
            packet = object->anim_packet;
            anim_packet = &packet.packet;
            override_matrix = &object->matrix;
        }
    } else if (object->character_id == g_unk00908a44) {
        rail = Rail_GetRailId((RAILSYS_s *)world->rails, obj);
        draw_spade = 1;
        if (rail != -1) {
            MINIANIMPACKET *mini;
            id = Rail_GetObjectId(world->rails, rail, 1);
            mini = (MINIANIMPACKET *)Rail_GetMiniAnim(world->rails, rail, 1);
            if (mini != NULL && id != -1 && apicharsys->playermodelids[id] != -1) {
                AnimPacket_MiniToFull((MINIANIMPACKET_s *)mini, (ANIMPACKET_s *)&packet.packet);
                anim_packet = &packet.packet;
                if (object->character->config->b19c != -1) {
                    locator = object->character->config->b1a7;
                    CurrentAnim(anim_packet);
                    a4 = (i32)Rail_GetPoiMtx(world->rails, rail, 1);
                    FUN_00426ae0(locator, NULL, (Unk42a990Obj *)obj, id, joints, a4, (i32)&packet,
                                 ((Config_00426c60 *)GCDataList)[id].layer_mask);
                    item_locator = ((Character_00426c60 *)CDataList)[id].config->b190;
                    if (item_locator != -1) {
                        NuMtxSetRotationX((NUMTX *)&rotation, 0x8000);
                        Item_00426c60 *item = (Item_00426c60 *)PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName("spade"));
                        dco_id = id;
                        dco_gcdata = (PLAYERCHARACTERCONFIG *)((Character_00426c60 *)CDataList)[id].config;
                        dco_cmodel = &apicharsys->models[apicharsys->playermodelids[id]];
                        DrawObjectOnCharacter((WORLDINFO_s *)world, NULL, -1, &item->special, item_locator, -1, (NUMTX *)a4, 0, 0,
                                              (NUMTX *)&rotation, NULL, 1.0f, 1.0f, 1, NULL);
                        draw_spade = 0;
                    }
                }
            }
            id = Rail_GetObjectId(world->rails, rail, 0);
            mini = (MINIANIMPACKET *)Rail_GetMiniAnim(world->rails, rail, 0);
            if (mini != NULL && id != -1 && apicharsys->playermodelids[id] != -1) {
                AnimPacket_MiniToFull((MINIANIMPACKET_s *)mini, (ANIMPACKET_s *)&packet.packet);
                anim_packet = &packet.packet;
                if (object->character->config->b19c != -1) {
                    AnimPacket_MiniToFull((MINIANIMPACKET_s *)mini, (ANIMPACKET_s *)anim_packet);
                    locator = object->character->config->b19c;
                    CurrentAnim(&packet.packet);
                    a4 = (i32)Rail_GetPoiMtx(world->rails, rail, 0);
                    FUN_00426ae0(locator, NULL, (Unk42a990Obj *)obj, id, joints, a4, (i32)&packet,
                                 ((Config_00426c60 *)GCDataList)[id].layer_mask);
                    item_locator = ((Character_00426c60 *)CDataList)[id].config->b190;
                    if (draw_spade != 0 && item_locator != -1) {
                        NuMtxSetRotationX((NUMTX *)&rotation, 0x8000);
                        Item_00426c60 *item = (Item_00426c60 *)PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName("spade"));
                        dco_id = id;
                        dco_gcdata = (PLAYERCHARACTERCONFIG *)((Character_00426c60 *)CDataList)[id].config;
                        dco_cmodel = &apicharsys->models[apicharsys->playermodelids[id]];
                        DrawObjectOnCharacter((WORLDINFO_s *)world, NULL, -1, &item->special, item_locator, -1, (NUMTX *)a4, 0, 0,
                                              (NUMTX *)&rotation, NULL, 1.0f, 1.0f, 1, NULL);
                    }
                    return;
                }
            }
        }
    }
    if (id != -1) {
        i32 animation = CurrentAnim(&object->anim_packet.packet);
        if (animation != -1 && (object->model->animation_configs[animation] == NULL ||
                                (object->model->animation_configs[animation]->flags & 0x2000000) == 0)) {
            FUN_00426c30((Unk42a990Obj *)obj, id, locator, joints, a4, override_matrix, (i32)anim_packet);
        }
    }
}

struct Config_004273c0 {
    u8 pad0[0x14 - 0x0];
    nuhspecial_s icon_special; // 0x14
    u8 pad20[0xf0 - 0x20];
    u32 flags13c; // 0xf0
    u8 padf4[0xf8 - 0xf4];
    u32 flags144; // 0xf8

    union {
        u32 flags148;

        struct {
            u32 : 15;
            u32 transformatron_type : 2;
        };
    }; // 0xfc

    u8 pad100[0x10c - 0x100];
    u32 layer_mask_medium; // 0x10c
    u8 pad110[0x128 - 0x110];
    u32 thrust_locators; // 0x128
    u8 pad12c[0x180 - 0x12c];
    i8 weapon_locator[4];       // 0x180
    i8 weapon_shoot_locator[4]; // 0x184
    u8 pad188[0x190 - 0x188];
    i8 hand_locators[2]; // 0x190
    u8 pad192[0x196 - 0x192];
    i8 head_locator; // 0x196
    u8 pad197[0x198 - 0x197];
    i8 thingy_locator; // 0x198
    i8 helmet_locator; // 0x199
    i8 hat_locator;    // 0x19a
    i8 saddle_locator; // 0x19b
    i8 ride_locator;   // 0x19c
    u8 pad19d[0x1a0 - 0x19d];
    u8 hover_fall_mode; // 0x1a0
    u8 pad1a1[0x1a5 - 0x1a1];
    i8 place_locator; // 0x1a5
    u8 pad1a6[0x1ca - 0x1a6];
    i8 detonator_type; // 0x1ca
};

struct Character_004273c0 {
    u8 pad0[0x24 - 0x0];
    Config_004273c0 *config; // 0x24
};

struct Model_004273c0 {
    u8 pad0[0xc - 0x0];
    void **animations; // 0xc
    u8 pad10[0x14 - 0x10];
    void *points_of_interest[1]; // 0x14
};

struct Pad_004273c0 {
    u8 pad0[0x4 - 0x0];
    u32 buttons_held; // 0x4
};

struct Torpedo_004273c0 {
    u8 count;
};

struct Grapple_004273c0 {
    u8 pad0[0x1e - 0x0];
    u8 flags; // 0x1e
};

struct Target_004273c0 {
    u8 pad0[0x28 - 0x0];
    nuvec_s position; // 0x28
    u8 pad34[0x40 - 0x34];
    nuvec_s initial_position; // 0x40
};

struct Object_004273c0 {
    u8 pad0[0x8 - 0x0];
    ANIMPACKET anim_packet; // 0x8
    u8 pad4c[0x50 - 0x4c];
    Model_004273c0 *model;         // 0x50
    Character_004273c0 *character; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0xa8 - 0x8c];
    f32 scale; // 0xa8
    u8 padac[0xb8 - 0xac];
    numtx_s world; // 0xb8
    u8 padf8[0x138 - 0xf8];
    numtx_s reflected_matrix; // 0x138
    nuvec_s collision_min;    // 0x178
    nuvec_s collision_max;    // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[0x246 - 0x1e4];
    u16 movement_angle; // 0x246
    u8 pad248[0x254 - 0x248];
    u8 drawn; // 0x254
    u8 pad255[0x97c - 0x255];
    f32 context_time;  // 0x97c
    f32 context_timer; // 0x980
    u8 pad984[0x994 - 0x984];
    Object_004273c0 *force_target; // 0x994
    u8 pad998[0x9a8 - 0x998];
    void *context_object; // 0x9a8
    u8 pad9ac[0x9ba - 0x9ac];
    i16 context_animation; // 0x9ba
    u8 pad9bc[0x9c2 - 0x9bc];
    u8 b9c2;          // 0x9c2
    u8 context_phase; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    char character_context; // 0x9c5
    u8 pad9c6[0x9cc - 0x9c6];
    u8 flags9cc; // 0x9cc
    u8 pad9cd[0xb40 - 0x9cd];
    nuvec_s glow_position; // 0xb40
    u8 padb4c[0xb54 - 0xb4c];
    f32 glow_alpha; // 0xb54
    u8 padb58[0xb60 - 0xb58];
    f32 glow_radius; // 0xb60
    u8 padb64[0xb68 - 0xb64];
    i16 glow_model; // 0xb68
    u8 padb6a[0xb80 - 0xb6a];
    numtx_s locator_matrices[20]; // 0xb80
    u8 pad1080[0x1114 - 0x1080];
    Pad_004273c0 *pad; // 0x1114
    u8 pad1118[0x1134 - 0x1118];
    Torpedo_004273c0 *torpedo; // 0x1134
    u8 pad1138[0x1140 - 0x1138];
    Object_004273c0 *carried; // 0x1140
    u8 pad1144[0x1198 - 0x1144];
    f32 f1198;             // 0x1198
    f32 f119c;             // 0x119c
    f32 communicate_blend; // 0x11a0
    f32 weapon_scale;      // 0x11a4
    u8 pad11a8[0x11bc - 0x11a8];
    f32 hit_cooldown; // 0x11bc
    u8 pad11c0[0x121c - 0x11c0];
    f32 thrust_effect_scale; // 0x121c
    u8 pad1220[0x1288 - 0x1220];

    union {
        u32 flags1288;

        struct {
            u32 : 24;
            u32 b1288_24 : 1;
        };
    }; // 0x1288

    u8 flags128c; // 0x128c
    u8 pad128d[0x12a4 - 0x128d];
    i8 b12a4; // 0x12a4
    u8 pad12a5[0x137c - 0x12a5];
    u32 flags137c; // 0x137c
    u8 pad1380[0x1488 - 0x1380];
    f32 bottom; // 0x1488
    f32 top;    // 0x148c
    u8 pad1490[0x14ac - 0x1490];
    f32 reflection_y; // 0x14ac
    u8 pad14b0[0x14b4 - 0x14b0];
    f32 camera_distance; // 0x14b4
    u8 pad14b8[0x14d8 - 0x14b8];
    Character_004273c0 *hat; // 0x14d8
    u8 pad14dc[0x14e8 - 0x14dc];
    u32 layers; // 0x14e8
    u8 pad14ec[0x150c - 0x14ec];
    i16 character_id; // 0x150c
    u8 pad150e[0x151f - 0x150e];
    u8 reflection_enabled; // 0x151f
    u8 reflection_active;  // 0x1520
    u8 pad1521[0x1598 - 0x1521];
    i16 idle_animation; // 0x1598
};

struct Level_004273c0 {
    u8 pad0[0xd0 - 0x0];
    f32 reflect_y; // 0xd0
    u8 padd4[0xdd - 0xd4];
    u8 reflect_range; // 0xdd
};

struct Area_004273c0 {
    u8 pad0[0x7c - 0x0];
    u8 flags; // 0x7c
};

struct World_004273c0 {
    u8 pad0[0x12c - 0x0];
    Level_004273c0 *current_level; // 0x12c
    Area_004273c0 *area;           // 0x130
    u8 pad134[0x2ad0 - 0x134];
    LEVEL_OBJECT_RUNTIME_s *level_objects; // 0x2ad0
};

struct gameobject_s;
struct Object_0042c450;
extern "C" {
    extern i32 BonusArea;
    extern u16 dco_prerotatez;
    extern i16 id_CATAPULT;
    void CharScene_Draw(WORLDINFO_s *world, i32 id, numtx_s *matrix, numtx_s *reflected);
    struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, f32 scale, nuvec_s *target_position, f32 target_scale, u8 red,
                                         u8 green, u8 blue, u32 flags, f32 delay);
}
extern i32 dco_locatorposonly;
extern u32 PickupFlickerFrame;
extern u32 g_unk00933130;
extern i16 g_unk00908818;
extern i16 g_unk0090881c;
void FUN_006697e0(numtx_s *matrix, i32 *angles);
void CharMiniKit_Draw(i32 id, numtx_s *matrix, i32 reflect, f32 reflection_y, f32 override_y);
i16 Detonators_GetBombLight(i16 type);
void GizDrawBuildItPiece(GameObject_s *object, i32 reflect);
i32 FUN_0040e870(i32 id);
void FUN_0059ca00(GameObject_s *object, GameObject_s *other);
void FUN_005e6910(GameObject_s *object);
void FUN_0061c8f0(GameObject_s *object);
void Torpedo_DrawPickups(gameobject_s *object);
void FUN_005f3f00(GameObject_s *object, numtx_s *joints);
void Transform_DrawTarget(i32 type, i32 mode, nuvec_s *position, f32 radius, f32 alpha);
void Transform_DrawBeam(gameobject_s *object, nuvec_s *target);
void DrawHose(GameObject_s *object);
void FUN_0042c450(Object_0042c450 *object);

// from lb1 batman/unk_0041d1c0.cpp
static void FUN_004273c0(void *object_) {
    Object_004273c0 *object = (Object_004273c0 *)object_;
    GameObject_s *obj = (GameObject_s *)object_;
    Object_004273c0 *carried;
    Object_004273c0 *rider;
    nuvec_s carried_pos;
    nuvec_s scale;
    nuvec_s pos;
    numtx_s matrix;
    numtx_s matrix2;
    numtx_s reflected;
    numtx_s *reflection;
    i32 locator;
    u32 layers;
    f32 fraction;
    f32 alpha;
    if (g_unk009092e4 == 0) {
        return;
    }
    carried = object->carried;
    if (carried != NULL && object->character_context != 0x3b && (object->flags137c & 0x200) == 0 && object->character_context != 0x6a &&
        (object->character->config->flags148 & 0x200) == 0) {
        carried->reflection_active = object->reflection_active;
        carried->reflection_enabled = object->reflection_enabled;
        carried->reflection_y = object->reflection_y;
        locator = object->character->config->ride_locator;
        if (locator != -1 && object->model->points_of_interest[locator] != NULL) {
            matrix = object->locator_matrices[locator];
        } else {
            carried_pos.y = object->height;
            carried_pos.x = 0.0f;
            NuVecMtxRotate(&carried_pos, &carried_pos, &object->world);
            NuVecAdd(&carried_pos, &carried_pos, &object->collision_position);
            matrix = object->world;
            *(nuvec_s *)&matrix.m30 = carried_pos;
        }
        if (carried->reflection_enabled != 0 && carried->reflection_y != 2000000.0 &&
            object->camera_distance < (f32)((World_004273c0 *)WORLD)->current_level->reflect_range &&
            MatrixReflection(&matrix, carried->reflection_enabled, carried->reflection_y,
                             ((World_004273c0 *)WORLD)->current_level->reflect_y, &reflected) != 0) {
            reflection = &reflected;
        } else {
            reflection = NULL;
        }
        layers = carried->character->config->layer_mask_medium;
        layers = FUN_004227a0(layers, (GameObject_s *)carried);
        if (GameDrawCharacterModel((char *)carried->model, &carried->anim_packet, &matrix, NULL, reflection, &carried->locator_matrices[0],
                                   (char *)carried, layers, NULL) != 0) {
            if (carried->hat != NULL) {
                locator = carried->character->config->hat_locator;
                if (locator == -1) {
                    locator = carried->character->config->helmet_locator;
                }
                DrawObjectOnCharacter(WORLD, (GameObject_s *)carried, -1, &carried->hat->config->icon_special, locator, -1,
                                      &carried->locator_matrices[0], carried->reflection_active, carried->layers, NULL, NULL, 1.0f, 1.0f, 0,
                                      NULL);
            }
            if (Cheat_IsOn(&g_unk009099e8[CHEAT_DISGUISES])) {
                if ((g_unk00908818 >= 0 && carried->character_id == g_unk00908818) ||
                    (g_unk0090881c >= 0 && carried->character_id == g_unk0090881c)) {
                    locator = 2;
                } else {
                    locator = carried->character->config->head_locator;
                }
                DrawObjectOnCharacter(WORLD, (GameObject_s *)carried, 0x11b, NULL, locator, -1, &carried->locator_matrices[0],
                                      carried->reflection_active, layers, NULL, NULL, 1.0f, 1.0f, 0, NULL);
            }
            FUN_00426c60((GameObject_s *)carried, &carried->locator_matrices[0]);
            if (carried->character_id == g_unk00908818 || carried->character_id == g_unk0090881c) {
                FUN_005f3f00((GameObject_s *)carried, &carried->locator_matrices[0]);
            }
            FUN_00420c00((GameObject_s *)carried);
        }
    } else if ((object->flags128c & 2) != 0) {
        rider = object->force_target;
        if (rider != NULL) {
            locator = object->character->config->weapon_locator[0];
            if (locator != -1 && object->model->points_of_interest[locator] != NULL) {
                matrix = object->locator_matrices[locator];
            } else {
                i32 angles[3];
                angles[0] = -0x4000;
                angles[1] = object->movement_angle;
                FUN_006697e0(&matrix, angles);
                matrix.m30 = NuSinApprox(object->movement_angle) * object->radius * 1.75f + object->position.x;
                matrix.m31 = (object->collision_max.y - object->collision_min.y) * 0.6f + object->collision_min.y;
                matrix.m32 = NuCosApprox(object->movement_angle) * object->radius * 1.75f + object->position.z;
            }
            GameDrawCharacterModel((char *)rider->model, &rider->anim_packet, &matrix, NULL, NULL, NULL, NULL,
                                   rider->character->config->layer_mask_medium, NULL);
        }
    }
    if ((object->character->config->flags144 & 2) != 0) {
        if (BonusArea != 0 && VehicleArea != 0) {
            CharMiniKit_Draw(object->character_id, &object->world, object->reflection_enabled, object->reflection_y,
                             ((World_004273c0 *)WORLD)->current_level->reflect_y);
        }
    } else if ((object->character->config->flags144 & 1) != 0) {
        locator = object->character->config->thingy_locator;
        matrix = (locator != -1 && object->model->points_of_interest[locator] != NULL) && object->drawn != 0
                     ? object->locator_matrices[locator]
                     : object->world;
        reflected = object->reflected_matrix;
        CharScene_Draw(WORLD, object->character_id, &matrix, object->reflection_active != 0 ? &reflected : NULL);
    } else if (object->character_id == id_CATAPULT) {
        if (object->character_context != 0xa || (object->flags9cc & 0x40) == 0 || object->b12a4 != -1 ||
            (object->context_timer < 0.5f && PickupFlickerFrame % 6 < 3)) {
            dco_prerotatez = 0xc000;
            DrawObjectOnCharacter(WORLD, obj, 0x124, NULL, object->character->config->weapon_shoot_locator[0], -1,
                                  &object->locator_matrices[0], 0, object->layers, NULL, NULL, 1.0f, 1.0f, 0, NULL);
        }
    }
    if (object->weapon_scale > 0.0f) {
        DrawWeapons(obj, object->reflection_active, object->weapon_scale);
        if (g_unk00935184 == 0 && object->hit_cooldown > 0.0f) {
            dco_locatorposonly = 1;
            DrawObjectOnCharacter(WORLD, obj, 0x38, NULL, object->character->config->weapon_shoot_locator[0], -1,
                                  &object->locator_matrices[0], object->reflection_active, object->layers, NULL, NULL, 1.0f, 1.0f, 0, NULL);
        }
    } else {
        DrawWeapons(obj, object->reflection_active, FUN_00420f00(obj));
    }
    if ((object->flags1288 & 0x20000) != 0) {
        i16 light = Detonators_GetBombLight(object->character->config->detonator_type);
        if (light != -1) {
            nuhspecial_s *special = &((World_004273c0 *)WORLD)->level_objects[light].special;
            if (((World_004273c0 *)WORLD)->level_objects[light].active != 0 && special != NULL && NuSpecialExistsFn(special) != 0) {
                NuMtxSetRotationZ((NUMTX *)&matrix, -0x4000);
                DrawObjectOnCharacter(WORLD, obj, -1, special, 10, -1, &object->locator_matrices[0], object->reflection_active,
                                      object->layers, &matrix, NULL, 1.0f, 1.0f, 0, NULL);
                NuMtxSetRotationX((NUMTX *)&matrix, 0x4000);
                DrawObjectOnCharacter(WORLD, obj, -1, special, 11, -1, &object->locator_matrices[0], object->reflection_active,
                                      object->layers, &matrix, NULL, 1.0f, 1.0f, 0, NULL);
            }
        }
        object->flags1288 &= ~0x20000;
    }
    FUN_00420c00(obj);
    if (object->f1198 > 0.0f || object->f119c > 0.0f) {
        ResetShadowMapRendering();
        FUN_00420fd0(obj, object->reflection_active);
        EnableShadowMapRendering(0);
    }
    if (object->communicate_blend > 0.0f) {
        FUN_00421440(obj, object->reflection_active);
    }
    if (object->character_context == 0x22) {
        if (((World_004273c0 *)WORLD)->area != NULL && (((World_004273c0 *)WORLD)->area->flags & 0x40) != 0) {
            pos.x = object->collision_position.x;
            pos.y = object->scale * object->bottom + object->position.y + (object->top - object->bottom) * 0.5f * object->scale;
            pos.z = object->collision_position.z;
            fraction = object->radius > object->height ? object->radius : object->height;
            fraction *= 1.75f;
            if (object->context_time < 0.2f) {
                alpha = object->context_time / 0.2f;
            } else if (object->context_timer < 0.2f) {
                alpha = object->context_timer / 0.2f;
            } else {
                alpha = 1.0f;
            }
            DrawForceGlowSprite(&pos, fraction, 0x10c, alpha, obj);
        }
    } else if (object->glow_alpha > 0.0f && object->glow_radius > 0.0f &&
               ((World_004273c0 *)WORLD)->level_objects[object->glow_model].active != 0 &&
               (object->character->config->flags13c & 0x400) == 0) {
        DrawForceGlowSprite(&object->glow_position, object->glow_radius, object->glow_model, object->glow_alpha / ForceGlowTime, obj);
    }
    if (Cheat_IsOn(&g_unk009099e8[CHEAT_DISGUISES])) {
        if ((g_unk00908818 >= 0 && object->character_id == g_unk00908818) ||
            (g_unk0090881c >= 0 && object->character_id == g_unk0090881c)) {
            locator = 2;
        } else {
            locator = object->character->config->head_locator;
        }
        DrawObjectOnCharacter(WORLD, obj, 0x11b, NULL, locator, -1, &object->locator_matrices[0], object->reflection_active, object->layers,
                              NULL, NULL, 1.0f, 1.0f, 0, NULL);
    }
    if (object->hat != NULL) {
        if (object->character_context == 0x61 && object->b9c2 == 0) {
            NuMtxSetRotateXYZVU0((NUMTX *)&matrix2, (NUANGVEC *)g_unk009092e8);
            DrawObjectOnCharacter(WORLD, obj, -1, &object->hat->config->icon_special, object->character->config->hand_locators[0], -1,
                                  &object->locator_matrices[0], object->reflection_active, object->layers, &matrix2, &g_unk009092f4, 1.0f,
                                  1.0f, 0, NULL);
        } else {
            locator = object->character->config->hat_locator;
            if (locator == -1) {
                locator = object->character->config->helmet_locator;
            }
            DrawObjectOnCharacter(WORLD, obj, -1, &object->hat->config->icon_special, locator, -1, &object->locator_matrices[0],
                                  object->reflection_active, object->layers, NULL, NULL, 1.0f, 1.0f, 0, NULL);
        }
    }
    if (object->drawn != 0 && object->character->config->thrust_locators != 0 && object->thrust_effect_scale > 0.0f) {
        FUN_004211a0(obj, object->reflection_active);
    }
    if (object->character_context == 0x2d) {
        GizDrawBuildItPiece(obj, object->reflection_active);
    }
    if (object->character_context == 0x48 && object->model->animations[object->context_animation] != NULL && object->context_phase == 0) {
        FUN_004216d0(object->character->config->place_locator, obj, 0x120, object->reflection_active);
    } else if (object->character_context == 0x49 && object->model->animations[object->context_animation] != NULL &&
               object->context_phase != 0) {
        FUN_00421a20(object->character->config->place_locator, obj, 0x120, object->reflection_active);
    }
    if ((object->flags1288 & 0x800000) != 0) {
        dco_prerotatez = 0x4000;
        DrawObjectOnCharacter(WORLD, obj, FUN_0040e870(object->character_id), NULL, object->character->config->saddle_locator, -1,
                              &object->locator_matrices[0], object->reflection_active, object->layers, NULL, NULL, 1.0f, 1.0f, 0, NULL);
    }
    if ((object->character_context == 0x46 || object->character_context == 0x6b || object->character_context == 0x6c) &&
        (((Grapple_004273c0 *)object->context_object)->flags & 4) == 0) {
        FUN_0059ca00(obj, NULL);
    }
    if (object->b1288_24 || object->character_context == 0x58) {
        FUN_0061c8f0(obj);
    } else if (object->character_context == 0x62) {
        FUN_005e6910(obj);
    }
    FUN_00426c60(obj, &object->locator_matrices[0]);
    if (object->character_context == 0x5d) {
        FUN_00421df0(obj, object->reflection_active);
    }
    if (object->torpedo != NULL && object->torpedo->count > 0) {
        Torpedo_DrawPickups((gameobject_s *)obj);
    }
    if (object->character->config->hover_fall_mode == 0) {
        FUN_005f3f00(obj, NULL);
    }
    if ((object->character->config->flags13c & 0x1000000) != 0 && object->glow_alpha > 0.0f && object->glow_radius > 0.0f) {
        Transform_DrawTarget(object->character->config->transformatron_type, 1, &object->glow_position,
                             (object->glow_alpha * 0.20000005f + 1.4f) * object->glow_radius, object->glow_alpha * 0.6f + 0.4f);
        if (object->character_context == 0x56 && (object->pad->buttons_held & g_unk00933130) != 0) {
            if (object->context_phase == 4) {
                Transform_DrawBeam((gameobject_s *)obj, &((Target_004273c0 *)object->context_object)->initial_position);
            } else if (object->context_phase == 5) {
                Transform_DrawBeam((gameobject_s *)obj, &((Target_004273c0 *)object->context_object)->position);
            }
        }
    }
    if (object->character_id == id_twoface) {
        i32 animation = object->idle_animation;
        f32 *frame = AnimPlaying((struct animpacket_s *)&object->anim_packet, animation, 0, 0);
        if (frame != NULL) {
            f32 start = AnimListFrame((CHARACTERMODEL_s *)object->model, animation, 0);
            if (start >= 1.0f) {
                f32 end = AnimListFrame((CHARACTERMODEL_s *)object->model, animation, 1);
                if (end >= start && *frame > start && *frame < end) {
                    f32 t = (*frame - start) / (end - start);
                    if (t < 0.1f) {
                        scale.x = t / 0.1f;
                    } else if (t < 0.9f) {
                        scale.x = 1.0f;
                    } else {
                        scale.x = 1.0f - (t - 0.9f) / 0.1f;
                    }
                    scale.y = scale.z = scale.x;
                    NuMtxSetScale(&matrix, &scale);
                    NuMtxRotateX((NUMTX *)&matrix, (u16)(t * -65536.0f));
                    NuMtxRotateY((NUMTX *)&matrix, object->movement_angle);
                    NuMtxTranslate(&matrix, (nuvec_s *)&object->locator_matrices[0].m30);
                    matrix.m31 += NuSinApprox((i32)(t * 32768.0f)) * 0.2f;
                    DrawObjectOnCharacter(WORLD, obj, 0x12e, NULL, 0, -1, &matrix, object->reflection_active, object->layers, NULL, NULL,
                                          1.0f, 1.0f, 0, NULL);
                }
            }
        }
    }
    DrawHose(obj);
    if ((object->flags137c & 0x1000) != 0 || (g_unk00933cf0 != -1 && object->character_context == g_unk00933cf0)) {
        if (((World_004273c0 *)WORLD)->level_objects[106].active != 0) {
            matrix2 = object->world;
            if (object->context_time > 9.25f) {
                nuvec_s offset;
                offset.x = offset.y = offset.z = (g_unk0081f830 - object->context_time) / g_unk0081f834;
                NuMtxPreScale(&matrix2, &offset);
            }
            NuSpecialDrawAt(&((World_004273c0 *)WORLD)->level_objects[106].special, &matrix2);
        } else {
            AddGameMessage("!!!FROZEN!!!", &object->collision_position, 1.0f, NULL, 0.0f, 0xff, 0xff, 0xff, 0x87, 0.0f);
        }
    }
    if (object->character_context == 0x16) {
        FUN_0042c450((Object_0042c450 *)obj);
    }
}

void Unk_InlineUser_00426c30(Unk42a990Obj *obj, i32 ci, i32 locator, numtx_s *joints, i32 a4, numtx_s *override_matrix, i32 a6) {
    FUN_00426c30(obj, ci, locator, joints, a4, override_matrix, a6);
}

// from lb1 legogame/unk_0041d1c0.cpp
extern "C" void DrawGameObjectsDraw(i32 pass) {
    char *object;
    i32 index;
    u8 drawn;
    void *model;
    PostAnimateFn post_animate;
    EnableShadowMapRendering(0);
    SetUnk00581890(0);
    object = (char *)Obj;
    for (index = 0; index < HIGHGAMEOBJECT; index++, object += 0x15b0) {
        if ((OF(u32, object, 0x1f8) & 0x800) != 0) {
            if (OF(char *, object, 0x1140) != 0 && OF(u8, object, 0x9c5) == 0x3b) {
                OF(u8, object, 0x254) = OF(u8, OF(char *, object, 0x1140), 0x254);
            }
            continue;
        }
        model = OF(void *, object, 0x50);
        drawn = GameDrawCharacterModel((char *)model, object + 8, (numtx_s *)(object + 0xb8),
                                       (numtx_s *)((OF(u32, object, 0x1374) & 0x80000) != 0 ? object + 0xf8 : 0),
                                       (numtx_s *)(OF(u8, object, 0x1520) != 0 ? object + 0x138 : 0), (numtx_s *)(object + 0xb80), object,
                                       OF(u32, object, 0x14e8), 0);
        OF(u8, object, 0x254) = drawn;
        ((Unk42cbd0Locators *)(object + 0x128c))->locators_updated = drawcharactermodel_locatorsupdated;
        if (drawn != 0) {
            FUN_004273c0(object);
        } else if (((OF(u32, object, 0x1288) & 0x400) != 0 || OF(u8, object, 0x9c5) == 8) && OF(f32, object, 0xb54) > 0.0f &&
                   OF(f32, object, 0xb60) > 0.0f && ((ModelWorld_00424ce0 *)WORLD)->level_objects[OF(i16, object, 0xb68)].active != 0 &&
                   (OF(u32, OF(char *, OF(char *, object, 0x54), 0x24), 0xf0) & 0x400) == 0) {
            DrawForceGlowSprite((nuvec_s *)(object + 0xb40), OF(f32, object, 0xb60), OF(i16, object, 0xb68),
                                OF(f32, object, 0xb54) / ForceGlowTime, object);
        }
        if (OF(u32, object, 0x1550) != 0) {
            FUN_00619160((struct SnakeObject_s *)object);
        }
        OF(u8, object, 0x258) = 1;
        if (OF(u8, object, 0x254) != 0) {
            OF(u32, object, 0x1374) |= 0x100000;
        }
        if (Paused == 0 && (post_animate = OF(PostAnimateFn, OF(char *, object, 0x54), 0x20)) != 0) {
            post_animate(object);
        }
    }
    ResetShadowMapRendering();
    SetUnk00581890(1);
}

struct Camera_00428b70 {
    u8 pad0[0x58 - 0x0];
    f32 far_clip_override; // 0x58
};

void DrawGameObjects(void) {
    const f32 saved_far_clip = ((Camera_00428b70 *)&CameraMtx)->far_clip_override;
    ((Camera_00428b70 *)&CameraMtx)->far_clip_override = VehicleArea != 0 ? DrawGameObjectsVehicleFarClip : DrawGameObjectsFarClip;
    if (((Camera_00428b70 *)&CameraMtx)->far_clip_override > saved_far_clip) {
        ((Camera_00428b70 *)&CameraMtx)->far_clip_override = saved_far_clip;
    }
    NuCameraSet(&CameraMtx);
    DrawGameObjectsDraw(0);
    ((Camera_00428b70 *)&CameraMtx)->far_clip_override = saved_far_clip;
    NuCameraSet(&CameraMtx);
}

struct Character_00428c00 {
    u8 pad0[0x58];
    u16 facing_angle;          // 0x58
    u16 movement_facing_angle; // 0x5a
    nuvec_s position;          // 0x5c
    nuvec_s velocity;          // 0x68
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;          // 0x80
    nuvec_s previous_collision_position; // 0x8c
    nuvec_s previous_position;           // 0x98
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s respawn_position; // 0x1b4
    u8 pad1c0[0x1cc - 0x1c0];
    nuvec_s last_safe_position; // 0x1cc
    u8 pad1d8[0x1f8 - 0x1d8];
    u32 flags1f8;
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 movement_angle; // 0x246
    u8 pad248[0x290 - 0x248];
    i32 ai_packet; // 0x290
    u8 pad294[0x3c8 - 0x294];
    u8 creature_index; // 0x3c8
    u8 pad3c9[0x1258 - 0x3c9];
    nuvec_s reset_velocity; // 0x1258
    u8 pad1264[0x1560 - 0x1264];
    nuvec_s saved_position; // 0x1560
};

struct World_00428c00 {
    u8 pad0[0x2ac4];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x2bc4 - 0x2ac8];
    AISYS *ai_sys; // 0x2bc4
};
struct LgoObj;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
struct AIPACKET_s;
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
void LightGameObject(LgoObj *object, void *rtl_set);
extern "C" i32 FreePlay;
extern "C" nuvec_s plr_lastpos;

// from lb1 batman/unk_0041d1c0.cpp
GAMEOBJECT *ActivateCharacter(char *name, nuvec_s *position, i32 angle) {
    Character_00428c00 *object;
    if (Mission_Active(NULL) != NULL) {
        return NULL;
    }
    if (name != NULL && (object = (Character_00428c00 *)GetNamedGameObject(((World_00428c00 *)WORLD)->ai_sys, name)) != NULL &&
        (object->flags1fc & 0x1000) == 0 && (FreePlay == 0 || (object->flags1f8 & 0x400) != 0)) {
        if (object->creature_index == 0xff) {
            object->flags1fc |= 0x1000;
            AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS *)&object->ai_packet, "Base");
        } else {
            ResetAICreature((GAMEOBJECT *)object, ((World_00428c00 *)WORLD)->ai_sys);
        }
        if (position != NULL) {
            object->position = *position;
            object->movement_facing_angle = object->facing_angle = object->movement_angle = angle;
            AISysGetCharacterPathPos(((World_00428c00 *)WORLD)->ai_sys, (struct APIOBJECT *)object, (AIPACKET *)&object->ai_packet, 0xff,
                                     1);
            object->collision_position = object->position;
            object->previous_position = object->position;
            plr_lastpos = object->collision_position;
            object->previous_collision_position = object->collision_position;
            object->last_safe_position = object->position;
            object->respawn_position = object->position;
            object->saved_position = object->position;
            object->reset_velocity = v000;
            object->velocity = object->reset_velocity;
            InitSurfaceInfo((GameObject_s *)object);
            SetObjOnSurface((GameObject_s *)object, 0);
        }
        LightGameObject((LgoObj *)object, ((World_00428c00 *)WORLD)->rtl_set);
        return (GAMEOBJECT *)object;
    }
    return NULL;
}
struct AISYS_s;

struct Unk0042Area {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct Unk0042World {
    u8 pad0[0x12c - 0x0];
    void *level;       // 0x12c
    Unk0042Area *area; // 0x130
    u8 pad134[0x138 - 0x134];
    void *debris; // 0x138
    u8 pad13c[0x2ac4 - 0x13c];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x2bc4 - 0x2ac8];
    AISYS_s *ai_sys; // 0x2bc4
};
struct WORLDINFO_s;
#define WORLD ((Unk0042World *)WORLD)

void InitCreature(GameObject_s *obj, u32 idx, void *arg);

struct CharSys_428e90 {
    u8 pad00[0x1c];
    i16 *model_ids; // 0x1c
};

// from saga-pc legogame/creature.cpp
GameObject_s *AddCreature(i32 id, void *parameter) {
    GameObject_s *object;
    if ((u32)id > 0x153 || ((CharSys_428e90 *)apicharsys)->model_ids[id] == -1) {
        return 0;
    }
    object = (GameObject_s *)AddGameObject();
    if (object == 0) {
        return 0;
    }
    InitCreature(object, id, parameter);
    return object;
}

struct InitPlayersLevel_00428ef0 {
    u8 pad0[0x64 - 0x0];
    u8 flags; // 0x64
};

struct InitPlayersArea_00428ef0 {
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
};

struct InitPlayersWorld_00428ef0 {
    u8 pad0[0x12c - 0x0];
    InitPlayersLevel_00428ef0 *current_level; // 0x12c
    InitPlayersArea_00428ef0 *area;           // 0x130
};

struct InitPlayersConfig_00428ef0 {
    u8 pad0[0xa0 - 0x0];
    f32 view_range;      // 0xa0
    f32 hear_distance;   // 0xa4
    f32 max_view_height; // 0xa8
    f32 min_view_height; // 0xac
};

struct InitPlayersCharacter_00428ef0 {
    u8 pad0[0x24 - 0x0];
    InitPlayersConfig_00428ef0 *game_character; // 0x24
    u8 pad28[0x48 - 0x28];
};

struct InitPlayersCharSys_00428ef0 {
    u8 pad0[0x1c - 0x0];
    i16 *playermodelids;                      // 0x1c
    InitPlayersCharacter_00428ef0 *char_data; // 0x20
};

struct InitPlayersCoins_00428ef0 { // size 0x10
    i32 coins;                     // 0x0
    i32 pad4;
    i16 last_coin; // 0x8
    u8 pada[0x10 - 0xa];
};

struct InitPlayersSock_00428ef0 {
    u8 pad0[0x38];
};

struct InitPlayersBatarang_00428ef0 {
    u8 pad0[0x11c];
};

struct InitPlayersLos_00428ef0 {
    u8 pad0[0x630];
};

struct InitPlayersTrail_00428ef0 {
    u8 pad0[0x840];
};

struct InitPlayersProgress_00428ef0 { // size 0x14
    i32 coins;                        // 0x0
    u16 helmet;                       // 0x4
    u8 active;                        // 0x6
    u8 weapon_out;                    // 0x7
    i8 hitpoints;                     // 0x8
    u8 pad9[0xc - 0x9];
    f32 powerup_time; // 0xc
    void *hat;        // 0x10
};

struct InitPlayersObject_00428ef0 {
    u8 pad0[0x230 - 0x0];
    f32 view_distance;   // 0x230
    f32 hear_distance;   // 0x234
    f32 max_view_height; // 0x238
    f32 min_view_height; // 0x23c
    u8 pad240[0x24c - 0x240];
    i8 player_index; // 0x24c
    u8 pad24d[0x259 - 0x24d];
    u8 index; // 0x259
    u8 pad25a[0x270 - 0x25a];
    u64 mask270; // 0x270
    u8 pad278[0x364 - 0x278];
    u32 alert_target; // 0x364
    u8 pad368[0x36c - 0x368];
    u32 nearest_opponent; // 0x36c
    f32 nearest_metric;   // 0x370
    u32 pending_opponent; // 0x374
    u8 pad378[0x37c - 0x378];
    u32 opponent;        // 0x37c
    f32 opponent_metric; // 0x380
    u8 pad384[0x420 - 0x384];
    f32 alert_target_timer; // 0x420
    u8 pad424[0x480 - 0x424];
    u32 flags480; // 0x480
    u8 pad484[0xb70 - 0x484];
    InitPlayersCoins_00428ef0 *coins;  // 0xb70
    InitPlayersLos_00428ef0 *los_info; // 0xb74
    u8 padb78[0xb7c - 0xb78];
    InitPlayersTrail_00428ef0 *trail; // 0xb7c
    u8 padb80[0x1118 - 0xb80];
    InitPlayersSock_00428ef0 *previous_sock; // 0x1118
    u8 pad111c[0x112c - 0x111c];
    u32 suit;                               // 0x112c
    InitPlayersBatarang_00428ef0 *batarang; // 0x1130
    TORPEDOPACKET *torpedo;                 // 0x1134
    u8 pad1138[0x123c - 0x1138];
    f32 powerup_time; // 0x123c
    u8 pad1240[0x1288 - 0x1240];

    union {
        u32 flags1288;

        struct {
            u32 : 18;
            u32 weapon_out : 1;
        };
    }; // 0x1288

    u8 pad128c[0x1330 - 0x128c];
    u64 mask1330; // 0x1330
    u64 mask1338; // 0x1338
    u32 u1340;    // 0x1340
    f32 f1344;    // 0x1344
    u8 pad1348[0x134c - 0x1348];
    f32 f134c; // 0x134c
    u8 pad1350[0x1370 - 0x1350];
    u32 flags1370; // 0x1370
    u8 pad1374[0x1378 - 0x1374];
    u32 flags1378; // 0x1378
    u8 pad137c[0x14d8 - 0x137c];
    void *hat; // 0x14d8
    u8 pad14dc[0x14e4 - 0x14dc];
    u32 flags14e4; // 0x14e4
    u8 pad14e8[0x1508 - 0x14e8];
    u16 helmet; // 0x1508
    u8 pad150a[0x150c - 0x150a];
    i16 character_id; // 0x150c
    u8 pad150e[0x1522 - 0x150e];
    u8 hitpoints;  // 0x1522
    i8 current_hp; // 0x1523
    u8 pad1524[0x1548 - 0x1524];
    u32 last_attacker; // 0x1548
    u32 u154c;         // 0x154c
};

#define INIT_PLAYER(i) (((InitPlayersObject_00428ef0 **)Player)[i])
#define INIT_PROGRESS(i) (((InitPlayersProgress_00428ef0 *)PlayerProgress)[i])

extern "C" i32 netclient;
extern i32 g_unk00aae218;
extern "C" i32 UsePlayerList;
extern i16 PlayerList[8];
extern i32 g_unk009c3d18;
extern i32 g_unk00935f14;
extern i32 g_unk00acc650;
extern i32 g_unk00936214;
extern InitPlayersSock_00428ef0 g_unk00aae030[8];
extern InitPlayersBatarang_00428ef0 DAT_0098e930[8];
extern InitPlayersCoins_00428ef0 g_unk009956dc[2];
extern InitPlayersLos_00428ef0 g_unk009bf2e8[2];
extern InitPlayersTrail_00428ef0 g_unk0098f210[2];
void SetPlayerControl(GameObject_s *object, i32 on);
void RememberPlayerIDs(i32 a, i32 b, i32 c);

// from lb1 batman/unk_0041d1c0.cpp
void Players_Init(void) {
    i16 *list;
    i32 index;
    memset(Player, 0, sizeof(Player));
    if (netclient != 0) {
        return;
    }
    g_unk00aae218 = 0;
    if ((((InitPlayersWorld_00428ef0 *)WORLD)->current_level->flags & 2) != 0) {
        if (FreePlay == 0 &&
            (((InitPlayersWorld_00428ef0 *)WORLD)->area == 0 || (((InitPlayersWorld_00428ef0 *)WORLD)->area->flags & 0x40) == 0)) {
            if (UsePlayerList == 1) {
                list = PlayerList;
                if (PlayerList[0] != -1) {
                    if (((InitPlayersCharSys_00428ef0 *)apicharsys)->playermodelids[PlayerList[0]] == -1) {
                        list = Area_PlayerIDList;
                    } else if (PlayerList[1] != -1 && ((InitPlayersCharSys_00428ef0 *)apicharsys)->playermodelids[PlayerList[1]] == -1) {
                        list = Area_PlayerIDList;
                    }
                }
            } else {
                list = Area_PlayerIDList;
            }
        } else {
            list = PlayerList;
        }
        if (g_unk009c3d18 == 0 && UsePlayerList != 0 && INIT_PROGRESS(0).active == 0 && INIT_PROGRESS(1).active != 0 && FreePlay == 0 &&
            (((InitPlayersWorld_00428ef0 *)WORLD)->area->flags & 5) == 1 && list[0] != -1 &&
            (u16)list[0] == (u16)Area_StoryModelList[0].model_id && list[1] != -1 && (u16)list[1] == (u16)Area_StoryModelList[1].model_id &&
            list[0] != list[1]) {
            i16 first = list[0];
            list[0] = list[1];
            list[1] = first;
        }
        for (index = 0; list[index] != -1 && index < 8; ++index) {
            i32 id = list[index];
            if ((u32)id > 0x153 || ((InitPlayersCharSys_00428ef0 *)apicharsys)->playermodelids[id] == -1) {
                continue;
            }
            InitPlayersObject_00428ef0 *object = (InitPlayersObject_00428ef0 *)AddGameObject();
            if (object == 0) {
                continue;
            }
            InitCreature((GameObject_s *)object, id, (void *)1);
            FUN_004b8c70((GameObject_s *)object);
            FUN_004dc920((GameObject_s *)object);
            INIT_PLAYER(g_unk00aae218) = object;
            object->previous_sock = &g_unk00aae030[g_unk00aae218];
            INIT_PLAYER(g_unk00aae218)->player_index = (i8)g_unk00aae218;
            INIT_PLAYER(g_unk00aae218)->batarang = &DAT_0098e930[g_unk00aae218];
            INIT_PLAYER(g_unk00aae218)->torpedo = GetTorpedoPacket();
            ++g_unk00aae218;
            object->flags14e4 |= 1;
            object->hitpoints = g_unk00933dc4;
            object->hat = 0;
            if (UsePlayerList != 0) {
                SetPlayerControl((GameObject_s *)object, INIT_PROGRESS(object->player_index).active);
                if (g_unk00935f14 != g_unk00acc650) {
                    object->weapon_out = 0;
                    object->helmet = 0;
                } else if (UsePlayerList == 1) {
                    i32 slot = object->player_index;
                    object->weapon_out = INIT_PROGRESS(slot).weapon_out;
                    object->current_hp = INIT_PROGRESS(slot).hitpoints;
                    if (object->current_hp > object->hitpoints) {
                        object->current_hp = object->hitpoints;
                    }
                    object->hat = INIT_PROGRESS(slot).hat;
                    object->helmet = INIT_PROGRESS(slot).helmet;
                    object->powerup_time = INIT_PROGRESS(slot).powerup_time;
                    object->suit = g_unk00995628[slot];
                    if (object->torpedo != 0) {
                        object->torpedo->count = g_unk009c5e68[slot];
                    }
                }
            } else {
                if (object->index == 0) {
                    SetPlayerControl((GameObject_s *)object, 1);
                } else {
                    SetPlayerControl((GameObject_s *)object, 0);
                }
                INIT_PROGRESS(object->index).hitpoints = object->current_hp;
                object->helmet = 0;
            }
            object->view_distance = ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->view_range;
            object->hear_distance =
                ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->hear_distance;
            object->max_view_height =
                ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->max_view_height;
            object->min_view_height =
                ((InitPlayersCharSys_00428ef0 *)apicharsys)->char_data[object->character_id].game_character->min_view_height;
            object->flags480 &= ~0x5000;
            object->flags1370 &= 0xffffdff8;
            object->flags1378 |= 0x80;
            object->nearest_metric = 1.0e9f;
            object->opponent_metric = 1.0e9f;
            object->alert_target = 0;
            object->nearest_opponent = 0;
            object->pending_opponent = 0;
            object->opponent = 0;
            object->f1344 = 0.0f;
            object->alert_target_timer = 0.0f;
            object->mask270 = 0;
            object->mask1330 = 0;
            object->last_attacker = 0;
            object->u154c = 0;
            object->u1340 = 0;
            object->mask1338 = 0;
            object->f134c = 0.0f;
        }
    }
    UsePlayerList = 0;
    for (index = 0; index < 2; ++index) {
        if (INIT_PLAYER(index) != 0) {
            INIT_PLAYER(index)->coins = &g_unk009956dc[index];
            INIT_PLAYER(index)->coins->last_coin = g_unk00936214;
            if (g_unk00935f14 == g_unk00acc650) {
                INIT_PLAYER(index)->coins->coins = INIT_PROGRESS(index).coins;
            } else {
                INIT_PLAYER(index)->coins->coins = 0;
            }
            INIT_PLAYER(index)->los_info = &g_unk009bf2e8[index];
            INIT_PLAYER(index)->trail = &g_unk0098f210[index];
        }
    }
    RememberPlayerIDs(0, INIT_PLAYER(0) != 0 ? INIT_PLAYER(0)->character_id : -1, INIT_PLAYER(1) != 0 ? INIT_PLAYER(1)->character_id : -1);
}

struct Unk0042AiSys {
    char pad0[0x220];
    i32 creature_count;                // 0x220
    ResetCreature_00424010 *creatures; // 0x224
    char pad228[0x1692 - 0x228];
    i16 reset_flags; // 0x1692
};

extern i32 g_unk009c4198;
struct Slot006a7200;

struct Unk0042Char24 {
    u8 gap0[0x58 - 0x0];
    f32 run_speed;
};

struct Unk0042Char {
    char pad0[0x24];
    Unk0042Char24 *game; // 0x24
};

struct Unk0042Obj {
    u8 pad0[0x54 - 0x0];
    Unk0042Char *character;
    u16 f58;
    u16 f5a;
    nuvec_s position;
    nuvec_s velocity;
    u8 pad74[0x80 - 0x74];
    nuvec_s collision_position;
    nuvec_s start_position;
    nuvec_s initial_position;
    u8 pada4[0x1b4 - 0xa4];
    nuvec_s last_safe_position;
    u8 pad1c0[0x1cc - 0x1c0];
    nuvec_s respawn_position;
    f32 respawn_timer;
    u8 pad1dc[0x1e0 - 0x1dc];
    f32 radius;
    u8 pad1e4[0x1f8 - 0x1e4];
    u32 flags1f8;
    u32 flags1fc;
    u8 pad200[0x246 - 0x200];
    u16 angle;
    u8 pad248[0x254 - 0x248];
    u8 draw_result;
    u8 pad255[0x334 - 0x255];
    i32 area334;
    i32 locator338;
    u8 pad33c[0x344 - 0x33c];
    u8 area;
    u8 pad345[0x3c8 - 0x345];
    u8 creature_index;
    u8 pad3c9[0x444 - 0x3c9];
    i32 creature_set;
    u8 pad448[0x9db - 0x448];
    i8 context;
    u8 pad9dc[0x9ed - 0x9dc];
    u8 tag_flags;
    u8 pad9ee[0x1158 - 0x9ee];
    void *takeover;
    u8 pad115c[0x128c - 0x115c];
    nuvec_s reset_velocity;
    u8 pad1298[0x14e4 - 0x1298];
    u32 flags1580;
    u8 pad14e8[0x1514 - 0x14e8];
    u16 f1514;
    u8 pad1516[0x156c - 0x1516];
    nuvec_s ai_update_position;
};

Slot006a7200 *FUN_0067e640(char *obj, i32 type, f32 a, f32 b, f32 c);

void AddToAIGroup(AIGROUP_s *group, APIOBJECT_s *object);

// from lb1 legogame/unk_0041d1c0.cpp
void InitAICreatures(AISYS_s *system_) {
    Unk0042AiSys *system = (Unk0042AiSys *)system_;
    if (g_unk009c4198 != 0 || Mission_Active(NULL) != 0 || netclient != 0 || system == 0) {
        return;
    }
    for (i32 i = 0; i < system->creature_count; ++i) {
        ResetCreature_00424010 *creature = &system->creatures[i];
        Slot006a7200 *group = 0;
        for (i32 member = 0; member < creature->count; ++member) {
            if (((u64)(u32)creature->active_mask & ((u64)1 << member)) == 0) {
                continue;
            }
            i32 type = creature->type;
            if ((u32)type > 0x153 || ((CharSysSpawnView *)apicharsys)->char_map[type] == -1) {
                continue;
            }
            Unk0042Obj *object = (Unk0042Obj *)AddGameObject();
            if (object == 0) {
                continue;
            }
            InitCreature((GameObject_s *)object, type, (void *)1);
            object->flags1f8 |= 0x400;
            object->flags1fc &= ~0x1000;
            if (WORLD->area != 0 && (WORLD->area->flags & 0x8000) != 0) {
                u32 model_flags = ((CharSysSpawnView *)apicharsys)->char_data[creature->type].model_flags;
                if ((model_flags & 0x200) != 0) {
                    object->flags1f8 |= 4;
                } else if ((model_flags & 4) == 0) {
                    object->flags1f8 |= 1;
                }
            } else {
                u32 model_flags = ((CharSysSpawnView *)apicharsys)->char_data[creature->type].model_flags;
                if ((model_flags & 0x200) != 0) {
                    object->flags1f8 |= 4;
                } else if ((model_flags & 4) != 0) {
                    object->flags1f8 |= 1;
                }
            }
            object->flags1580 |= 1;
            if ((((CharSysSpawnView *)apicharsys)->char_data[creature->type].model_flags & 0x1000) != 0) {
                object->flags1580 |= 4;
            }
            object->creature_index = (u8)i;
            if (member == 0 && creature->count > 1 && creature->start_stagger == 0.0f) {
                group = FUN_0067e640((char *)system, creature->count_across, creature->x_spacing, creature->z_spacing,
                                     object->character->game->run_speed);
            }
            if (group != 0) {
                AddToAIGroup((AIGROUP_s *)group, (APIOBJECT_s *)object);
            }
            object->area334 = creature->area;
            object->locator338 = creature->locator;
            object->creature_set = creature->respawn_locator;
            object->area = creature->set;
        }
    }
    system->reset_flags &= ~1;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
