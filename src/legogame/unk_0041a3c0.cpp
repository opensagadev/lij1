// legogame/unk_0041a3c0.cpp: ported from lb1.

#include "lb1/nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct nuvec_s;

#define U418_RAW(T, p, off) (*(T *)((u8 *)(p) + (off)))

#include <stdlib.h>
#include "lb1/gameapi/gameapi_types.h"

struct EXTRAMODEL_s {
    i16 *required; // 0x00
    i32 type;      // 0x04
    i16 *list;     // 0x08
};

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

struct CHARFIXUP {
    char *name;
    i16 *id;
};

extern i16 ID_DEFAULTCHARACTER_B;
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

struct Unk4166b0Player {
    char pad0[0x1fc];
    u8 f1fc;
};
struct nuvec_s;

#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nuvec.h"

struct Unklb1x_41a_080Spline {
    u8 pad0[8];
    NUVEC *pts; // 0x08
};

struct Unklb1x_41a_080Socket { // size 0x184
    u8 pad0[0x14];
    struct nugspline_s *spline; // 0x14
    u8 pad18[0x68 - 0x18];
    u16 flags; // 0x68
    u8 pad6a[0x184 - 0x6a];
};

struct Unklb1x_41a_080SockSys {
    Unklb1x_41a_080Socket *sockets; // 0x00
};

struct Unklb1x_41a_080Splines {
    u8 pad0[8];
    Unklb1x_41a_080Spline *spline8; // 0x08
    u8 padc[0x3c - 0xc];
    Unklb1x_41a_080Spline *spline3c; // 0x3c
    u8 pad40[0x60 - 0x40];
    Unklb1x_41a_080Spline *spline60; // 0x60
};

struct Unklb1x_41a_080Level {
    u8 pad0[0x90];
    f32 f90; // 0x90
    u8 pad94[0xac - 0x94];
    f32 roll_scale; // 0xac
    u8 padb0[0xc0 - 0xb0];
    f32 pullback_scale; // 0xc0
    f32 lateral_scale;  // 0xc4
    u8 padc8[0xdb - 0xc8];
    u8 position_seek; // 0xdb
    u8 angle_seek;    // 0xdc
};

struct Unklb1x_41a_080World {
    u8 pad0[0x12c];
    Unklb1x_41a_080Level *level; // 0x12c
    u8 pad130[0x29cc - 0x130];
    Unklb1x_41a_080SockSys *sock_sys; // 0x29cc
    u8 pad29d0[0x2b08 - 0x29d0];
    Unklb1x_41a_080Splines *splines; // 0x2b08
};

#include "lb1/gameapi/gamepads_unk.h"

struct Unk41a080Def {
    u8 pad0[4];
    u32 flags4; // 0x04
};

struct Unklb1x_41a_080Techno {
    u8 pad0[0x6c];
    f32 f6c; // 0x6c
};

struct Unklb1x_41a_080Obj {
    u8 pad0[0x54];
    Unk41a080Def *def; // 0x54
    u8 pad58[4];
    NUVEC position; // 0x5c
    u8 pad68[0x80 - 0x68];
    NUVEC collision_position; // 0x80
    u8 pad8c[0x1c0 - 0x8c];
    NUVEC previous_position; // 0x1c0
    u8 pad1cc[0x1f8 - 0x1cc];
    u32 f1f8; // 0x1f8
    u32 f1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 f246; // 0x246
    u8 pad248[0x254 - 0x248];
    u8 b254; // 0x254
    u8 pad255[2];
    u8 b257; // 0x257
    u8 pad258[0x9bc - 0x258];
    Unklb1x_41a_080Techno *p9bc; // 0x9bc
    u8 pad9c0[0x9d9 - 0x9c0];
    u8 b9d9; // 0x9d9
    u8 pad9da;
    u8 b9db; // 0x9db
    u8 pad9dc[0x9ef - 0x9dc];
    i8 b9ef; // 0x9ef
    u8 pad9f0[0x1098 - 0x9f0];
    f32 f1098[3][4]; // 0x1098, camera axes
    u8 pad1ca8[0x112c - 0x10c8];
    GAMEPAD_s *pad; // 0x112c
    u8 pad1130[0x1304 - 0x1130];
    u16 f1304; // 0x1304
    u8 pad1306[2];
    u16 f1308; // 0x1308
    u8 pad130a[0x132e - 0x130a];
    u16 f132e; // 0x132e
    u8 pad1330[0x1464 - 0x1330];
    NUVEC f1464; // 0x1464
    u8 pad1470[0x15c2 - 0x1470];
    u8 b15c2; // 0x15c2
};

#define WORLD41A080 ((Unklb1x_41a_080World *)WORLD)
#define PLAYER41A080(i) ((Unklb1x_41a_080Obj *)Player[i])

#include <string.h>

#include "lb1/nu2api/numath/nuinline_unk.h"

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

extern Unk4166b0Player *Player[2];

f32 Unk_InlineUser_0041a240(f32 f) {
    return NuFabs(f);
}

static f32 NuSinApprox(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_0041a260(i32 angle) {
    return NuSinApprox(angle);
}

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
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

// from lb1 legogame/unk_00421f90.cpp
static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

extern struct numtx_s vumtx_identity;

// from lb1 batman/hub_unk.cpp
static void NuMtxSetRotationYInline(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox(a);
    f32 s = NuSinApprox(a);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    m[4] = id[4];
    m[5] = id[5];
    m[6] = id[6];
    m[7] = id[7];
    m[8] = s;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[10] = c;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

void Unk_InlineUser_0041a440(f32 *m, i32 a) {
    NuMtxSetRotationYInline(m, a);
}

void Unk_InlineUser_0041a3c0(f32 *dst, f32 *src) {
    NuMtxCopyInline(dst, src);
}
