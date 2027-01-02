// legogame/unk_004ff200.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/game_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct TEXTENTRY {
    i16 *text_id;
    i16 value;
    i16 pad;
};

extern i16 g_unk009c58b8;
extern i16 g_unk009c58d4;
extern i16 g_unk009c58ec;
extern i16 g_unk009c58a0;
extern i16 g_unk009c5934;
extern i16 g_unk009c5904;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009c5090;
extern i16 g_unk009c5094;
extern i16 g_unk009c5098;
extern i16 g_unk009c509c;
extern i16 g_unk009c50a0;
extern i16 g_unk009c50a4;
extern i16 g_unk009c50a8;
extern i16 g_unk009c50ac;
extern i16 g_unk009c50bc;
extern "C" i16 dat_008806e8;
extern i16 g_unk009c5930;
extern "C" i16 g_unk009c593c;
extern i16 g_unk009c50cc;
extern i16 g_unk009c50d0;
extern i16 g_unk009c50d4;
extern i16 g_unk009c50dc;
extern i16 g_unk009c50e0;
extern i16 g_unk009c50e4;
extern i16 g_unk009c50e8;
extern i16 g_unk009c50ec;
extern i16 g_unk009c50f0;
extern i16 g_unk009cd734;
extern i16 g_unk009c50f8;
extern i16 g_unk009c50fc;
extern i16 g_unk009c5100;
extern i16 g_unk009c5104;
extern i16 g_unk009c5108;
extern "C" i16 dat_00880728;
extern i16 g_unk009c5110;
extern i16 g_unk009c5114;
extern i16 g_unk009c5118;
extern i16 g_unk009c511c;
extern i16 g_unk009c5120;
extern i16 g_unk009c5124;
extern i16 g_unk009c5940;
extern i16 g_unk009c5944;
extern i16 g_unk009c5128;
extern i16 g_unk009c512c;
extern i16 g_unk009c5130;
extern i16 g_unk009c5134;
extern i16 g_unk009c5138;
extern i16 g_unk009c513c;
extern "C" i16 g_unk009c5140;
extern i16 g_unk009c5948;
extern i16 g_unk009c5144;
extern i16 g_unk009c537c;
extern i16 g_unk009c5148;
extern i16 g_unk009c594c;
extern i16 g_unk009c514c;
extern i16 g_unk009c5950;
extern i16 g_unk009c5954;
extern i16 g_unk009c5958;
extern i16 g_unk009c595c;
extern i16 g_unk009c5960;
extern i16 g_unk009c5964;
extern i16 g_unk009c5968;
extern i16 g_unk009c596c;
extern i16 g_unk009c5150;
extern i16 g_unk009c50b0;
extern i16 g_unk009c52c0;
extern i16 g_unk009c5154;
extern i16 g_unk009c5a74;
extern i16 g_unk009c50d8;
extern i16 g_unk009c599c;
extern i16 g_unk009c5998;
extern i16 g_unk009c59a0;
extern i16 g_unk009c59a4;
extern i16 g_unk009c59a8;
extern i16 g_unk009c59ac;
extern i16 g_unk009c5170;
extern i16 g_unk009c59b4;
extern i16 g_unk009c5174;
extern i16 g_unk009c5178;
extern i16 g_unk009c51e4;
extern i16 g_unk009c51e8;
extern i16 g_unk009c51ec;
extern i16 g_unk009c51f0;
extern i16 g_unk009c51f4;
extern i16 g_unk009c51f8;
extern i16 g_unk009c51fc;
extern i16 g_unk009c5420;
extern "C" i16 g_unk009c520c;
extern i16 g_unk009c51c8;
extern i16 g_unk009c51cc;
extern i16 g_unk009c51d0;
extern i16 g_unk009c51d8;
extern i16 g_unk009c52e8;
extern i16 g_unk009c52ec;
extern i16 g_unk009c52f0;
extern i16 g_unk009c53d4;
extern i16 g_unk009c53bc;
extern i16 g_unk009c5380;
extern i16 g_unk009c59f4;
extern i16 g_unk009c5384;
extern i16 g_unk009c53c0;
extern i16 g_unk009c5a1c;
extern i16 g_unk009c5a24;
extern i16 g_unk009c5a28;
extern i16 g_unk009c5a2c;
extern i16 g_unk009c5a20;
extern i16 g_unk009c5a3c;
extern i16 g_unk009c5a60;
extern i16 g_unk009c5390;
extern i16 g_unk009c5394;
extern i16 g_unk009c5398;
extern i16 g_unk009c539c;
extern i16 g_unk009c53a0;
extern i16 g_unk009c53a4;
extern i16 g_unk009c53a8;
extern i16 g_unk009c53b4;
extern i16 g_unk009c53b8;
extern i16 g_unk009c5a64;
extern i16 g_unk009c5a68;
extern i16 g_unk009c5a6c;
extern i16 g_unk009c5a70;
extern i16 g_unk009c5204;
extern "C" i16 g_unk009c5208;
extern "C" i16 g_unk009c52e0;
extern i16 g_unk009c5210;
extern i16 g_unk009c5214;
extern i16 g_unk009c5218;
extern i16 g_unk009c521c;
extern i16 g_unk009c5220;
extern i16 g_unk009c5224;
extern "C" i16 g_unk009c5228;
extern i16 g_unk009c522c;
extern i16 g_unk009c5230;
extern "C" i16 g_unk009c5234;
extern i16 g_unk009c5238;
extern i16 g_unk009c523c;
extern i16 g_unk009c5240;
extern i16 g_unk009c5244;
extern "C" i16 g_unk009c5248;
extern i16 g_unk009c524c;
extern i16 g_unk009c5250;
extern i16 g_unk009c5254;
extern "C" i16 g_unk009c5258;
extern "C" i16 tON;
extern "C" i16 tOFF;
extern i16 g_unk009c5264;
extern "C" i16 tACCEPT;
extern i16 g_unk009c526c;
extern i16 tBACK;
extern i16 g_unk009c5274;
extern i16 g_unk009c5310;
extern i16 g_unk009c5314;
extern i16 g_unk009c5318;
extern i16 g_unk009c531c;
extern i16 g_unk009c5320;
extern "C" i16 tMUSIC;
extern i16 g_unk009c5348;
extern i16 g_unk009c5340;
extern i16 g_unk009c5344;
extern i16 g_unk009c53d8;
extern i16 g_unk009c5328;
extern i16 g_unk009c532c;
extern i16 g_unk009c53dc;
extern i16 g_unk009c52c4;
extern i16 g_unk009c52c8;
extern i16 g_unk009c5200;
extern i16 g_unk009c52cc;
extern i16 g_unk009c5a7c;
extern i16 g_unk009c5a80;
extern i16 g_unk009c5330;
extern i16 g_unk009c5334;
extern i16 g_unk009c5338;
extern "C" i16 g_unk009c534c;
extern "C" i16 g_unk009c5350;
extern i16 g_unk009c52f8;
extern i16 g_unk009c5278;
extern i16 g_unk009c527c;
extern i16 g_unk009c5280;
extern i16 g_unk009c5284;
extern i16 g_unk009c5290;
extern i16 g_unk009c5294;
extern i16 g_unk009c5288;
extern i16 g_unk009c528c;
extern i16 g_unk009c5298;
extern i16 g_unk009c54d8;
extern i16 g_unk009c54dc;
extern i16 g_unk009c5a84;
extern i16 g_unk009c5a88;
extern i16 g_unk009c533c;
extern i16 g_unk009c529c;
extern i16 g_unk009c52a0;
extern i16 g_unk009c52a4;
extern i16 g_unk009c52a8;
extern i16 g_unk009c52fc;
extern "C" i16 tAUDIOVOLUME;
extern i16 g_unk009c5304;
extern i16 g_unk009c52b0;
extern i16 g_unk009c52b4;
extern i16 g_unk009c52b8;
extern i16 g_unk009c52bc;
extern i16 g_unk009c5308;
extern i16 g_unk009c52d0;
extern i16 g_unk009c52d4;
extern "C" i16 tOPT_EXTRA;
extern i16 g_unk009c5bb4;
extern i16 g_unk009c5bb8;
extern i16 g_unk009c5bbc;
extern i16 g_unk009c5bc0;
extern i16 g_unk009c5bc4;
extern i16 g_unk009c5bc8;
extern i16 g_unk009c5bcc;
extern i16 g_unk009c5bd0;
extern i16 g_unk009c5bd4;
extern i16 g_unk009c5bf8;
extern i16 g_unk009c5bd8;
extern i16 g_unk009c5bdc;
extern i16 g_unk009c5be0;
extern i16 g_unk009c5be4;
extern i16 g_unk009c5be8;
extern i16 g_unk009c5bec;
extern i16 g_unk009c5bf0;
extern i16 g_unk009c5bf4;
extern i16 g_unk009c5bfc;
extern i16 g_unk009c5c00;
extern i16 g_unk009c5c04;
extern i16 g_unk009c5634;
extern i16 g_unk009c5638;
extern i16 g_unk009c563c;
extern i16 g_unk009c5640;
extern i16 g_unk009c5644;
extern i16 g_unk009c5648;
extern i16 g_unk009c564c;
extern i16 g_unk009c5650;
extern i16 g_unk009c5654;
extern i16 g_unk009c5658;
extern i16 g_unk009c565c;
extern i16 g_unk009c5670;
extern i16 g_unk009c5674;
extern i16 g_unk009c5678;
extern i16 g_unk009c567c;
extern i16 g_unk009c5680;
extern i16 g_unk009c5684;
extern i16 g_unk009c5688;
extern i16 g_unk009c568c;
extern i16 g_unk009c5690;
extern i16 g_unk009c5694;
extern i16 g_unk009c5698;
extern i16 g_unk009c569c;
extern i16 g_unk009c56a0;
extern i16 g_unk009c56ac;
extern i16 g_unk009c56b0;
extern i16 g_unk009c56b4;
extern i16 g_unk009c56b8;
extern i16 g_unk009c56bc;
extern i16 g_unk009c56c0;
extern i16 g_unk009c56c4;
extern i16 g_unk009c56c8;
extern i16 g_unk009c56cc;
extern i16 g_unk009c56d0;
extern i16 g_unk009c56d4;
extern i16 g_unk009c56d8;
extern i16 g_unk009c56dc;
extern i16 g_unk009c56fc;
extern i16 g_unk009c5700;
extern i16 g_unk009c5704;
extern i16 g_unk009c5708;
extern i16 g_unk009c570c;
extern i16 g_unk009c5710;
extern i16 g_unk009c5714;
extern i16 g_unk009c5718;
extern i16 g_unk009c571c;
extern i16 g_unk009c5720;
extern i16 g_unk009c5724;
extern i16 g_unk009c5728;
extern i16 g_unk009c572c;
extern i16 g_unk009c5730;
extern i16 g_unk009c5734;
extern i16 g_unk009c5738;
extern i16 g_unk009c573c;
extern i16 g_unk009c5740;
extern i16 g_unk009c5744;
extern i16 g_unk009c5748;
extern i16 g_unk009c574c;
extern i16 g_unk009c5750;
extern i16 g_unk009c5754;
extern i16 g_unk009c5758;
extern i16 g_unk009c575c;
extern i16 g_unk009c5760;
extern i16 g_unk009c5764;
extern i16 g_unk009c5768;
extern i16 g_unk009c576c;
extern i16 g_unk009c5770;
extern i16 g_unk009c5774;
extern i16 g_unk009c5778;
extern i16 g_unk009c577c;
extern i16 g_unk009c5780;
extern i16 g_unk009c5784;
extern i16 g_unk009c5788;
extern i16 g_unk009c578c;
extern i16 g_unk009c5790;
extern i16 g_unk009c5794;
extern i16 g_unk009c5b68;
extern i16 g_unk009c5b6c;
extern i16 g_unk009c5b70;
extern i16 g_unk009c5b74;
extern i16 g_unk009c5b78;
extern i16 g_unk009c5b7c;
extern i16 g_unk009c5b80;
extern i16 g_unk009c5b84;
extern i16 g_unk009c5b88;
extern i16 g_unk009c5b8c;
extern i16 g_unk009c5b90;
extern i16 g_unk009c5b94;
extern i16 g_unk009c5b98;
extern i16 g_unk009c5b9c;
extern i16 g_unk009c5ba0;
extern i16 g_unk009c5ba4;
extern i16 g_unk009c5ba8;
extern i16 g_unk009c5bac;
extern i16 g_unk009c5bb0;
extern i16 g_unk009c5808;
extern i16 g_unk009c580c;
extern i16 g_unk009c5810;
extern i16 g_unk009c5814;
extern i16 g_unk009c5818;
extern i16 g_unk009c581c;
extern i16 g_unk009c5820;
extern i16 g_unk009c5824;
extern i16 g_unk009c5828;
extern i16 g_unk009c582c;
extern i16 g_unk009c5830;
extern i16 g_unk009c5834;
extern i16 g_unk009c5838;
extern i16 g_unk009c583c;
extern i16 g_unk009c5840;
extern i16 g_unk009c5844;
extern i16 g_unk009c5848;
extern i16 g_unk009c584c;
extern i16 g_unk009c5850;
extern i16 g_unk009c5854;
extern i16 g_unk009c5858;
extern i16 g_unk009c585c;
extern i16 g_unk009c5860;
extern i16 g_unk009c5864;
extern i16 g_unk009c5868;
extern i16 g_unk009c586c;
extern i16 g_unk009c5870;
extern i16 g_unk009c5874;
extern i16 g_unk009c5878;
extern i16 g_unk009c587c;
extern i16 g_unk009c5880;
extern i16 g_unk009c5884;
extern i16 g_unk009c5888;
extern i16 g_unk009c588c;
extern i16 g_unk009c5890;
extern i16 g_unk009c5894;
extern i16 g_unk009c5898;
extern i16 g_unk009c589c;
extern i16 g_unk009c58a4;
extern i16 g_unk009c58a8;
extern i16 g_unk009c58ac;
extern i16 g_unk009c58b0;
extern i16 g_unk009c58b4;
extern i16 g_unk009c58bc;
extern i16 g_unk009c58c0;
extern i16 g_unk009c58c4;
extern i16 g_unk009c58cc;
extern i16 g_unk009c58c8;
extern i16 g_unk009c58d0;
extern i16 g_unk009c58d8;
extern i16 g_unk009c58dc;
extern i16 g_unk009c58e0;
extern i16 g_unk009c58e4;
extern i16 g_unk009c58f0;
extern i16 g_unk009c58f4;
extern i16 g_unk009c58f8;
extern i16 g_unk009c58e8;
extern i16 g_unk009c58fc;
extern i16 g_unk009c5900;
extern i16 g_unk009c530c;
extern i16 g_unk009c50b8;
extern i16 g_unk009c50c4;
extern i16 g_unk009c5158;
extern i16 g_unk009c515c;
extern i16 g_unk009c5160;
extern i16 g_unk009c5164;
extern i16 g_unk009c5168;
extern i16 g_unk009c516c;
extern i16 g_unk009c52ac;
extern i16 g_unk009c52d8;
extern i16 g_unk009c52dc;
extern i16 g_unk009c52e4;
extern i16 g_unk009c5354;
extern i16 g_unk009c5358;
extern i16 g_unk009c535c;
extern i16 g_unk009c5360;
extern i16 g_unk009c5364;
extern i16 g_unk009c5368;
extern i16 g_unk009c536c;
extern i16 g_unk009c5370;
extern i16 g_unk009c5374;
extern i16 g_unk009c5378;
extern i16 g_unk009c50b4;
extern i16 g_unk009c52f4;
extern i16 g_unk009c5388;
extern i16 g_unk009c538c;
extern i16 g_unk009c53ac;
extern i16 g_unk009c53b0;
extern i16 g_unk009c53c4;
extern i16 g_unk009c53c8;
extern i16 g_unk009c53cc;
extern i16 g_unk009c53d0;

TEXTENTRY g_unk0091abe8[384] = {{&tNULL, -1},
                                {&tUNKNOWN, -1},
                                {&g_unk009c5090, -1},
                                {&g_unk009c5094, -1},
                                {&g_unk009c5098, -1},
                                {&g_unk009c509c, -1},
                                {&g_unk009c50a0, -1},
                                {&g_unk009c50a4, -1},
                                {&g_unk009c50a8, -1},
                                {&g_unk009c50ac, 20},
                                {&g_unk009c50bc, 49},
                                {&dat_008806e8, 50},
                                {&g_unk009c5930, -1},
                                {&g_unk009c5934, -1},
                                {&g_unk009c593c, -1},
                                {&g_unk009c50cc, -1},
                                {&g_unk009c50d0, -1},
                                {&g_unk009c50d4, -1},
                                {&g_unk009c50dc, -1},
                                {&g_unk009c50e0, -1},
                                {&g_unk009c50e4, -1},
                                {&g_unk009c50e8, -1},
                                {&g_unk009c50ec, -1},
                                {&g_unk009c50f0, -1},
                                {&g_unk009cd734, -1},
                                {&g_unk009c50f8, -1},
                                {&g_unk009c50fc, -1},
                                {&g_unk009c5100, -1},
                                {&g_unk009c5104, -1},
                                {&g_unk009c5108, -1},
                                {&dat_00880728, -1},
                                {&g_unk009c5110, -1},
                                {&g_unk009c5114, -1},
                                {&g_unk009c5118, -1},
                                {&g_unk009c511c, -1},
                                {&g_unk009c5120, -1},
                                {&g_unk009c5124, -1},
                                {&g_unk009c5940, -1},
                                {&g_unk009c5944, -1},
                                {&g_unk009c5128, -1},
                                {&g_unk009c512c, -1},
                                {&g_unk009c5130, -1},
                                {&g_unk009c5134, -1},
                                {&g_unk009c5138, -1},
                                {&g_unk009c513c, -1},
                                {&g_unk009c5140, -1},
                                {&g_unk009c5948, -1},
                                {&g_unk009c5144, -1},
                                {&g_unk009c537c, -1},
                                {&g_unk009c5148, -1},
                                {&g_unk009c594c, -1},
                                {&g_unk009c514c, -1},
                                {&g_unk009c5950, -1},
                                {&g_unk009c5954, -1},
                                {&g_unk009c5958, -1},
                                {&g_unk009c595c, -1},
                                {&g_unk009c5960, -1},
                                {&g_unk009c5964, -1},
                                {&g_unk009c5968, -1},
                                {&g_unk009c596c, -1},
                                {&g_unk009c5150, -1},
                                {&g_unk009c50b0, 77},
                                {&g_unk009c52c0, 740},
                                {&g_unk009c5154, 1656},
                                {&g_unk009c5a74, 295},
                                {&g_unk009c50d8, 296},
                                {&g_unk009c599c, 1673},
                                {&g_unk009c5998, 1674},
                                {&g_unk009c59a0, 336},
                                {&g_unk009c59a4, -1},
                                {&g_unk009c59a8, -1},
                                {&g_unk009c59ac, -1},
                                {&g_unk009c5170, -1},
                                {&g_unk009c59b4, 342},
                                {&g_unk009c5174, -1},
                                {&g_unk009c5178, -1},
                                {&g_unk009c51e4, 345},
                                {&g_unk009c51e8, 346},
                                {&g_unk009c51ec, -1},
                                {&g_unk009c51f0, -1},
                                {&g_unk009c51f4, -1},
                                {&g_unk009c51f8, -1},
                                {&g_unk009c51fc, -1},
                                {&g_unk009c5420, -1},
                                {&g_unk009c520c, -1},
                                {&g_unk009c51c8, 1433},
                                {&g_unk009c51cc, -1},
                                {&g_unk009c51d0, -1},
                                {&g_unk009c51d8, 1441},
                                {&g_unk009c52e8, 660},
                                {&g_unk009c52ec, -1},
                                {&g_unk009c52f0, -1},
                                {&g_unk009c53d4, -1},
                                {&g_unk009c53bc, -1},
                                {&g_unk009c5380, -1},
                                {&g_unk009c59f4, -1},
                                {&g_unk009c5384, -1},
                                {&g_unk009c53c0, -1},
                                {&g_unk009c5a1c, -1},
                                {&g_unk009c5a24, -1},
                                {&g_unk009c5a28, -1},
                                {&g_unk009c5a2c, -1},
                                {&g_unk009c5a20, -1},
                                {&g_unk009c5a3c, -1},
                                {&g_unk009c5a60, -1},
                                {&g_unk009c5390, -1},
                                {&g_unk009c5394, -1},
                                {&g_unk009c5398, -1},
                                {&g_unk009c539c, -1},
                                {&g_unk009c53a0, -1},
                                {&g_unk009c53a4, -1},
                                {&g_unk009c53a8, -1},
                                {&g_unk009c53b4, -1},
                                {&g_unk009c53b8, -1},
                                {&g_unk009c5a64, -1},
                                {&g_unk009c5a68, -1},
                                {&g_unk009c5a6c, -1},
                                {&g_unk009c5a70, -1},
                                {&g_unk009c5204, 700},
                                {&g_unk009c5208, -1},
                                {&g_unk009c52e0, -1},
                                {&g_unk009c5210, -1},
                                {&g_unk009c5214, -1},
                                {&g_unk009c5218, -1},
                                {&g_unk009c521c, -1},
                                {&g_unk009c5220, -1},
                                {&g_unk009c5224, -1},
                                {&g_unk009c5228, -1},
                                {&g_unk009c522c, -1},
                                {&g_unk009c5230, -1},
                                {&g_unk009c5234, -1},
                                {&g_unk009c5238, -1},
                                {&g_unk009c523c, -1},
                                {&g_unk009c5240, -1},
                                {&g_unk009c5244, -1},
                                {&g_unk009c5248, -1},
                                {&g_unk009c524c, -1},
                                {&g_unk009c5250, -1},
                                {&g_unk009c5254, -1},
                                {&g_unk009c5258, -1},
                                {&tON, -1},
                                {&tOFF, -1},
                                {&g_unk009c5264, -1},
                                {&tACCEPT, -1},
                                {&g_unk009c526c, -1},
                                {&tBACK, -1},
                                {&g_unk009c5274, -1},
                                {&g_unk009c5310, -1},
                                {&g_unk009c5314, -1},
                                {&g_unk009c5318, -1},
                                {&g_unk009c531c, -1},
                                {&g_unk009c5320, -1},
                                {&tMUSIC, -1},
                                {&g_unk009c5348, -1},
                                {&g_unk009c5340, 1267},
                                {&g_unk009c5344, 735},
                                {&g_unk009c53d8, -1},
                                {&g_unk009c5328, -1},
                                {&g_unk009c532c, -1},
                                {&g_unk009c53dc, -1},
                                {&g_unk009c52c0, -1},
                                {&g_unk009c52c4, -1},
                                {&g_unk009c52c8, -1},
                                {&g_unk009c5200, -1},
                                {&g_unk009c52cc, -1},
                                {&g_unk009c5a7c, -1},
                                {&g_unk009c5a80, -1},
                                {&g_unk009c5330, -1},
                                {&g_unk009c5334, -1},
                                {&g_unk009c5338, -1},
                                {&g_unk009c534c, -1},
                                {&g_unk009c5350, -1},
                                {&g_unk009c52f8, 790},
                                {&g_unk009c5278, 816},
                                {&g_unk009c527c, -1},
                                {&g_unk009c5280, 819},
                                {&g_unk009c5284, -1},
                                {&g_unk009c5290, -1},
                                {&g_unk009c5294, -1},
                                {&g_unk009c5288, -1},
                                {&g_unk009c528c, -1},
                                {&g_unk009c5298, -1},
                                {&g_unk009c54d8, -1},
                                {&g_unk009c54dc, -1},
                                {&g_unk009c5a84, -1},
                                {&g_unk009c5a88, -1},
                                {&g_unk009c533c, -1},
                                {&g_unk009c529c, -1},
                                {&g_unk009c52a0, -1},
                                {&g_unk009c52a4, -1},
                                {&g_unk009c52a8, -1},
                                {&g_unk009c52fc, 846},
                                {&tAUDIOVOLUME, 848},
                                {&g_unk009c5304, -1},
                                {&g_unk009c52b0, -1},
                                {&g_unk009c52b4, -1},
                                {&g_unk009c52b8, -1},
                                {&g_unk009c52bc, -1},
                                {&g_unk009c5308, 856},
                                {&g_unk009c52d0, -1},
                                {&g_unk009c52d4, -1},
                                {&tOPT_EXTRA, 1270},
                                {&g_unk009c5bb4, -1},
                                {&g_unk009c5bb8, -1},
                                {&g_unk009c5bbc, -1},
                                {&g_unk009c5bc0, -1},
                                {&g_unk009c5bc4, -1},
                                {&g_unk009c5bc8, -1},
                                {&g_unk009c5bcc, -1},
                                {&g_unk009c5bd0, -1},
                                {&g_unk009c5bd4, -1},
                                {&g_unk009c5bf8, -1},
                                {&g_unk009c5bd8, -1},
                                {&g_unk009c5bdc, -1},
                                {&g_unk009c5be0, -1},
                                {&g_unk009c5be4, -1},
                                {&g_unk009c5be8, -1},
                                {&g_unk009c5bec, -1},
                                {&g_unk009c5bf0, -1},
                                {&g_unk009c5bf4, -1},
                                {&g_unk009c5bfc, -1},
                                {&g_unk009c5c00, -1},
                                {&g_unk009c5c04, -1},
                                {&g_unk009c5634, 1187},
                                {&g_unk009c5638, -1},
                                {&g_unk009c563c, -1},
                                {&g_unk009c5640, -1},
                                {&g_unk009c5644, -1},
                                {&g_unk009c5648, -1},
                                {&g_unk009c564c, -1},
                                {&g_unk009c5650, -1},
                                {&g_unk009c5654, -1},
                                {&g_unk009c5658, -1},
                                {&g_unk009c565c, -1},
                                {&g_unk009c5670, 1203},
                                {&g_unk009c5674, -1},
                                {&g_unk009c5678, -1},
                                {&g_unk009c567c, -1},
                                {&g_unk009c5680, -1},
                                {&g_unk009c5684, -1},
                                {&g_unk009c5688, -1},
                                {&g_unk009c568c, 1211},
                                {&g_unk009c5690, -1},
                                {&g_unk009c5694, -1},
                                {&g_unk009c5698, -1},
                                {&g_unk009c569c, 1216},
                                {&g_unk009c56a0, -1},
                                {&g_unk009c56ac, 1227},
                                {&g_unk009c56b0, -1},
                                {&g_unk009c56b4, -1},
                                {&g_unk009c56b8, -1},
                                {&g_unk009c56bc, -1},
                                {&g_unk009c56c0, -1},
                                {&g_unk009c56c4, -1},
                                {&g_unk009c56c8, -1},
                                {&g_unk009c56cc, -1},
                                {&g_unk009c56d0, -1},
                                {&g_unk009c56d4, -1},
                                {&g_unk009c56d8, -1},
                                {&g_unk009c56dc, -1},
                                {&g_unk009c56fc, 1248},
                                {&g_unk009c5700, -1},
                                {&g_unk009c5704, -1},
                                {&g_unk009c5708, -1},
                                {&g_unk009c570c, -1},
                                {&g_unk009c5710, -1},
                                {&g_unk009c5714, -1},
                                {&g_unk009c5718, -1},
                                {&g_unk009c571c, -1},
                                {&g_unk009c5720, -1},
                                {&g_unk009c5724, -1},
                                {&g_unk009c5728, -1},
                                {&g_unk009c572c, -1},
                                {&g_unk009c5730, -1},
                                {&g_unk009c5734, -1},
                                {&g_unk009c5738, -1},
                                {&g_unk009c573c, -1},
                                {&g_unk009c5740, -1},
                                {&g_unk009c5744, -1},
                                {&g_unk009c5748, 1450},
                                {&g_unk009c574c, -1},
                                {&g_unk009c5750, -1},
                                {&g_unk009c5754, -1},
                                {&g_unk009c5758, -1},
                                {&g_unk009c575c, -1},
                                {&g_unk009c5760, -1},
                                {&g_unk009c5764, -1},
                                {&g_unk009c5768, -1},
                                {&g_unk009c576c, -1},
                                {&g_unk009c5770, -1},
                                {&g_unk009c5774, -1},
                                {&g_unk009c5778, -1},
                                {&g_unk009c577c, -1},
                                {&g_unk009c5780, -1},
                                {&g_unk009c5784, -1},
                                {&g_unk009c5788, -1},
                                {&g_unk009c578c, -1},
                                {&g_unk009c5790, -1},
                                {&g_unk009c5794, -1},
                                {&g_unk009c5b68, -1},
                                {&g_unk009c5b6c, -1},
                                {&g_unk009c5b70, -1},
                                {&g_unk009c5b74, -1},
                                {&g_unk009c5b78, -1},
                                {&g_unk009c5b7c, -1},
                                {&g_unk009c5b80, -1},
                                {&g_unk009c5b84, -1},
                                {&g_unk009c5b88, -1},
                                {&g_unk009c5b8c, -1},
                                {&g_unk009c5b90, -1},
                                {&g_unk009c5b94, -1},
                                {&g_unk009c5b98, -1},
                                {&g_unk009c5b9c, -1},
                                {&g_unk009c5ba0, -1},
                                {&g_unk009c5ba4, -1},
                                {&g_unk009c5ba8, -1},
                                {&g_unk009c5bac, -1},
                                {&g_unk009c5bb0, -1},
                                {&g_unk009c5808, 1700},
                                {&g_unk009c580c, 1701},
                                {&g_unk009c5810, -1},
                                {&g_unk009c5814, -1},
                                {&g_unk009c5818, -1},
                                {&g_unk009c581c, -1},
                                {&g_unk009c5820, -1},
                                {&g_unk009c5824, -1},
                                {&g_unk009c5828, -1},
                                {&g_unk009c582c, -1},
                                {&g_unk009c5830, 1764},
                                {&g_unk009c5834, 1711},
                                {&g_unk009c5838, -1},
                                {&g_unk009c583c, -1},
                                {&g_unk009c5840, -1},
                                {&g_unk009c5844, -1},
                                {&g_unk009c5848, -1},
                                {&g_unk009c584c, -1},
                                {&g_unk009c5850, -1},
                                {&g_unk009c5854, -1},
                                {&g_unk009c5858, -1},
                                {&g_unk009c585c, -1},
                                {&g_unk009c5860, -1},
                                {&g_unk009c5864, -1},
                                {&g_unk009c5868, -1},
                                {&g_unk009c586c, -1},
                                {&g_unk009c5870, -1},
                                {&g_unk009c5874, -1},
                                {&g_unk009c5878, -1},
                                {&g_unk009c587c, -1},
                                {&g_unk009c5880, -1},
                                {&g_unk009c5884, -1},
                                {&g_unk009c5888, -1},
                                {&g_unk009c588c, 1734},
                                {&g_unk009c5890, -1},
                                {&g_unk009c5894, -1},
                                {&g_unk009c5898, -1},
                                {&g_unk009c589c, -1},
                                {&g_unk009c58a0, -1},
                                {&g_unk009c58a4, -1},
                                {&g_unk009c58a8, 1742},
                                {&g_unk009c58ac, -1},
                                {&g_unk009c58b0, -1},
                                {&g_unk009c58b4, -1},
                                {&g_unk009c58b8, -1},
                                {&g_unk009c58bc, -1},
                                {&g_unk009c58c0, -1},
                                {&g_unk009c58c4, -1},
                                {&g_unk009c58cc, -1},
                                {&g_unk009c58c8, 1751},
                                {&g_unk009c58d0, -1},
                                {&g_unk009c58d4, -1},
                                {&g_unk009c58d8, -1},
                                {&g_unk009c58dc, -1},
                                {&g_unk009c58e0, -1},
                                {&g_unk009c58e4, -1},
                                {&g_unk009c58f0, -1},
                                {&g_unk009c58f4, -1},
                                {&g_unk009c58f8, -1},
                                {&g_unk009c58e8, -1},
                                {&g_unk009c58ec, -1},
                                {&g_unk009c58fc, -1},
                                {&g_unk009c5900, -1},
                                {&g_unk009c5904, -1},
                                {&g_unk009c530c, 1343},
                                {NULL, -1}};

TEXTENTRY g_unk0091b7e8[238] = {{&tNULL},
                                {&tUNKNOWN, 1},
                                {&g_unk009c5090, 2},
                                {&g_unk009c5094, 3},
                                {&g_unk009c5098, 4},
                                {&g_unk009c509c, 5},
                                {&g_unk009c50a0, 6},
                                {&g_unk009c50a4, 7},
                                {&g_unk009c50a8, 8},
                                {&g_unk009c50ac, 200},
                                {&g_unk009c50b8, -1},
                                {&dat_008806e8, -1},
                                {&g_unk009c50c4, -1},
                                {&g_unk009c50d8, -1},
                                {&g_unk009c50cc, -1},
                                {&g_unk009c50d0, -1},
                                {&g_unk009c50d4, -1},
                                {&g_unk009c50dc, -1},
                                {&g_unk009c50e0, -1},
                                {&g_unk009c50e4, -1},
                                {&g_unk009c50e8, -1},
                                {&g_unk009c50ec, -1},
                                {&g_unk009c50f0, -1},
                                {&g_unk009cd734, -1},
                                {&g_unk009c50f8, -1},
                                {&g_unk009c50fc, -1},
                                {&g_unk009c5100, -1},
                                {&g_unk009c5104, -1},
                                {&g_unk009c5108, -1},
                                {&dat_00880728, -1},
                                {&g_unk009c5110, -1},
                                {&g_unk009c5114, -1},
                                {&g_unk009c5118, -1},
                                {&g_unk009c511c, -1},
                                {&g_unk009c5120, -1},
                                {&g_unk009c5124, -1},
                                {&g_unk009c5128, -1},
                                {&g_unk009c512c, -1},
                                {&g_unk009c5130, -1},
                                {&g_unk009c5134, -1},
                                {&g_unk009c5138, -1},
                                {&g_unk009c513c, -1},
                                {&g_unk009c5140, -1},
                                {&g_unk009c5144, -1},
                                {&g_unk009c5148, -1},
                                {&g_unk009c514c, -1},
                                {&g_unk009c5150, -1},
                                {&g_unk009c5158, -1},
                                {&g_unk009c515c, -1},
                                {&g_unk009c5160, -1},
                                {&g_unk009c5164, 241},
                                {&g_unk009c5168, -1},
                                {&g_unk009c516c, -1},
                                {&g_unk009c5170, -1},
                                {&g_unk009c5174, -1},
                                {&g_unk009c5178, -1},
                                {&g_unk009c51e8, -1},
                                {&g_unk009c51ec, -1},
                                {&g_unk009c50b0, -1},
                                {&g_unk009c5200, -1},
                                {&g_unk009c5204, -1},
                                {&g_unk009c5208, -1},
                                {&g_unk009c520c, -1},
                                {&g_unk009c5210, -1},
                                {&g_unk009c5214, -1},
                                {&g_unk009c5218, -1},
                                {&g_unk009c521c, -1},
                                {&g_unk009c5220, -1},
                                {&g_unk009c5224, -1},
                                {&g_unk009c5228, -1},
                                {&g_unk009c522c, -1},
                                {&g_unk009c5230, -1},
                                {&g_unk009c5234, -1},
                                {&g_unk009c5238, -1},
                                {&g_unk009c523c, -1},
                                {&g_unk009c5240, -1},
                                {&g_unk009c5244, -1},
                                {&g_unk009c5248, -1},
                                {&g_unk009c524c, -1},
                                {&g_unk009c5250, -1},
                                {&g_unk009c5254, -1},
                                {&g_unk009c5258, -1},
                                {&tON, -1},
                                {&tOFF, -1},
                                {&g_unk009c5264, -1},
                                {&tACCEPT, -1},
                                {&g_unk009c526c, -1},
                                {&tBACK, -1},
                                {&g_unk009c5274, -1},
                                {&g_unk009c5278, -1},
                                {&g_unk009c527c, -1},
                                {&g_unk009c5280, -1},
                                {&g_unk009c5284, -1},
                                {&g_unk009c5288, -1},
                                {&g_unk009c528c, -1},
                                {&g_unk009c5290, -1},
                                {&g_unk009c5294, -1},
                                {&g_unk009c5298, -1},
                                {&g_unk009c529c, -1},
                                {&g_unk009c52a0, -1},
                                {&g_unk009c52a4, -1},
                                {&g_unk009c52a8, -1},
                                {&g_unk009c52ac, -1},
                                {&g_unk009c52b0, -1},
                                {&g_unk009c52b4, -1},
                                {&g_unk009c52b8, -1},
                                {&g_unk009c52bc, -1},
                                {&g_unk009c52c0, -1},
                                {&g_unk009c52c4, -1},
                                {&g_unk009c52c8, -1},
                                {&g_unk009c52cc, -1},
                                {&g_unk009c52d0, -1},
                                {&g_unk009c52d4, -1},
                                {&g_unk009c52d8, -1},
                                {&g_unk009c52dc, -1},
                                {&g_unk009c52e0, -1},
                                {&g_unk009c52e4, -1},
                                {&g_unk009c52e8, -1},
                                {&g_unk009c52ec, -1},
                                {&g_unk009c52f0, -1},
                                {&g_unk009c52f8, -1},
                                {&g_unk009c52fc, -1},
                                {&tAUDIOVOLUME, -1},
                                {&g_unk009c5304, -1},
                                {&g_unk009c5308, -1},
                                {&g_unk009c5310, -1},
                                {&g_unk009c5314, -1},
                                {&g_unk009c5318, -1},
                                {&g_unk009c531c, -1},
                                {&g_unk009c5320, -1},
                                {&tMUSIC, -1},
                                {&g_unk009c5328, -1},
                                {&g_unk009c532c, -1},
                                {&g_unk009c5330, -1},
                                {&g_unk009c5334, -1},
                                {&g_unk009c5338, -1},
                                {&g_unk009c533c, -1},
                                {&g_unk009c5344, -1},
                                {&g_unk009c5348, -1},
                                {&g_unk009c5354, 330},
                                {&g_unk009c5358, -1},
                                {&g_unk009c535c, -1},
                                {&g_unk009c5360, -1},
                                {&g_unk009c5364, -1},
                                {&g_unk009c5368, -1},
                                {&g_unk009c536c, -1},
                                {&g_unk009c5370, -1},
                                {&g_unk009c5374, -1},
                                {&g_unk009c5378, -1},
                                {&g_unk009c537c, -1},
                                {&g_unk009c50b4, -1},
                                {&g_unk009c52f4, -1},
                                {&g_unk009c5380, 600},
                                {&g_unk009c5384, -1},
                                {&g_unk009c5388, -1},
                                {&g_unk009c538c, -1},
                                {&g_unk009c5390, -1},
                                {&g_unk009c5394, -1},
                                {&g_unk009c5398, -1},
                                {&g_unk009c539c, -1},
                                {&g_unk009c53a0, -1},
                                {&g_unk009c53a4, -1},
                                {&g_unk009c53a8, -1},
                                {&g_unk009c53ac, -1},
                                {&g_unk009c53b0, -1},
                                {&g_unk009c53b4, -1},
                                {&g_unk009c53b8, -1},
                                {&g_unk009c53bc, -1},
                                {&g_unk009c53c4, -1},
                                {&g_unk009c53c8, -1},
                                {&g_unk009c53cc, -1},
                                {&g_unk009c53d0, -1},
                                {&g_unk009c530c, 1343},
                                {&g_unk009c5808, 1701},
                                {&g_unk009c580c, 1701},
                                {&g_unk009c5810, -1},
                                {&g_unk009c5814, -1},
                                {&g_unk009c5818, -1},
                                {&g_unk009c581c, -1},
                                {&g_unk009c5820, -1},
                                {&g_unk009c5824, -1},
                                {&g_unk009c5828, -1},
                                {&g_unk009c582c, -1},
                                {&g_unk009c5830, 1712},
                                {&g_unk009c5834, 1713},
                                {&g_unk009c5838, -1},
                                {&g_unk009c583c, -1},
                                {&g_unk009c5840, -1},
                                {&g_unk009c5844, -1},
                                {&g_unk009c5848, -1},
                                {&g_unk009c584c, -1},
                                {&g_unk009c5850, -1},
                                {&g_unk009c5854, -1},
                                {&g_unk009c5858, -1},
                                {&g_unk009c585c, -1},
                                {&g_unk009c5860, -1},
                                {&g_unk009c5864, -1},
                                {&g_unk009c5868, -1},
                                {&g_unk009c586c, -1},
                                {&g_unk009c5870, -1},
                                {&g_unk009c5874, -1},
                                {&g_unk009c5878, -1},
                                {&g_unk009c587c, -1},
                                {&g_unk009c5880, -1},
                                {&g_unk009c5884, -1},
                                {&g_unk009c5888, -1},
                                {&g_unk009c588c, -1},
                                {&g_unk009c5890, -1},
                                {&g_unk009c5894, -1},
                                {&g_unk009c5898, -1},
                                {&g_unk009c589c, -1},
                                {&g_unk009c58b8, -1},
                                {&g_unk009c58bc, -1},
                                {&g_unk009c58c0, -1},
                                {&g_unk009c58a0, -1},
                                {&g_unk009c58a4, -1},
                                {&g_unk009c58a8, -1},
                                {&g_unk009c58ac, -1},
                                {&g_unk009c58b0, -1},
                                {&g_unk009c58b4, -1},
                                {&g_unk009c58c4, -1},
                                {&g_unk009c58cc, -1},
                                {&g_unk009c58c8, -1},
                                {&g_unk009c58d0, -1},
                                {&g_unk009c58d4, -1},
                                {&g_unk009c58d8, -1},
                                {&g_unk009c58dc, -1},
                                {&g_unk009c58e0, -1},
                                {&g_unk009c58e4, -1},
                                {&g_unk009c58f0, -1},
                                {&g_unk009c58f4, -1},
                                {&g_unk009c58f8, -1},
                                {&g_unk009c58e8, -1},
                                {&g_unk009c58ec, -1},
                                {&g_unk009c58fc, -1},
                                {&g_unk009c5900, -1},
                                {&g_unk009c5904, -1},
                                {NULL, -1}};

extern "C" f32 INTROTEXT_Y;
extern "C" f32 INTROTEXT_SCALE;

void Text_SetLanguage_Game(i32 language) {
    switch (language) {
        case 4:
            INTROTEXT_Y = 0.13f;
            INTROTEXT_SCALE = 0.575f;
            break;
        case 5:
            INTROTEXT_Y = 0.115f;
            INTROTEXT_SCALE = 0.5f;
            break;
        case 6:
            INTROTEXT_Y = 0.14f;
            INTROTEXT_SCALE = 0.61f;
            break;
        case 10:
            INTROTEXT_Y = 0.15f;
            INTROTEXT_SCALE = 0.67f;
            break;
        case 7:
            INTROTEXT_Y = 0.17f;
            INTROTEXT_SCALE = 0.76f;
            break;
        default:
            INTROTEXT_Y = 0.175f;
            INTROTEXT_SCALE = 0.79f;
            break;
    }
}

extern "C" char **TTab;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009c5090;
extern i16 g_unk009c5094;
extern i16 g_unk009c5098;
extern i16 g_unk009c509c;
extern i16 g_unk009c50a0;
extern i16 g_unk009c50a4;
extern char *txt_NULL;
extern char *txt_UNKNOWN;
extern char *g_unk0096f8c8;
extern char *g_unk0096f8cc;
extern char *g_unk0096f8d0;
extern char *g_unk0096f8d4;
extern char *g_unk0096f8d8;
extern char *g_unk0096f8dc;

struct LANGUAGEDATA_s {
    i32 language;
    char *localized_name;
};

LANGUAGEDATA_s g_unk0091c000[7] = {{2, g_unk0096f8c8}, {5, g_unk0096f8cc},  {4, g_unk0096f8d0}, {7, g_unk0096f8d4},
                                   {6, g_unk0096f8d8}, {10, g_unk0096f8dc}, {-1, NULL}};

// from saga legoapi/menus/core/text.cpp (the language names are the six
// after tUNKNOWN)
void Text_InitDefaultStrings(void) {
    TTab[tNULL] = txt_NULL;
    TTab[tUNKNOWN] = txt_UNKNOWN;
    TTab[g_unk009c5090] = g_unk0096f8c8;
    TTab[g_unk009c5094] = g_unk0096f8cc;
    TTab[g_unk009c5098] = g_unk0096f8d0;
    TTab[g_unk009c509c] = g_unk0096f8d4;
    TTab[g_unk009c50a0] = g_unk0096f8d8;
    TTab[g_unk009c50a4] = g_unk0096f8dc;
}

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" i32 NuStrICmp(const char *a, const char *b);

void Text_DecodeButtons(char *in, char *out) {
    if (!NuStrICmp(in, "wibble")) {
        NuStrCpy(out, "cross");
    }
}

void Text_FillInExtendedSaveInfo(void) {
}

void TextRegisterButtonMapFn(i32 v);
char *Text_GetLanguagePath(i32 language);
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer, char **table, i32 count);
int NuRegionGet(void);
void MenuLoadTechnicalStrings(char *filepath, char *language, variptr_u *buf, variptr_u buf_end);

extern "C" i32 StartupGameFlag1;

extern "C" void IntroText_SetTextID(i32 id);

// from lb1 legogame/unk_004f9850.cpp
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end) {
    unsigned char *string_buffer;
    char language[32];
    char path[256];

    ((void (*)(void (*)(char *, char *)))TextRegisterButtonMapFn)(Text_DecodeButtons);
    NuStrCpy(language, Text_GetLanguagePath(Text_Language));
    NuStrCpy(path, "stuff\\text\\");
    NuStrCat(path, language);
    NuStrCat(path, ".txt");
    string_buffer = buf->u8_ptr;
    Text_LoadAndFixUpStrings((unsigned char *)path, &string_buffer, TTab, 1805);
    buf->u8_ptr = string_buffer;
    if (Text_Language == 3 && NuRegionGet() == 2) {
        string_buffer = buf->u8_ptr;
        Text_LoadAndFixUpStrings((unsigned char *)"stuff\\text\\american.txt", &string_buffer, TTab, 1805);
        buf->u8_ptr = string_buffer;
        NuStrCpy(language, "american");
    }
    buf->addr = ((u32)string_buffer + 3) & ~3;
    if (StartupGameFlag1 != 0) {
        IntroText_SetTextID(g_unk009c5934);
    }
    MenuLoadTechnicalStrings("stuff\\text\\trc.csv", language, buf, *buf_end);
}

// from lb1 legogame/thermaldetonators_unk.cpp
// Throws a thermal detonator from the object's locator: aimed at a target
// (+0x9a8 / +0x9ac) with a launch velocity when it has one.
