// nu2api/PCInput.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#define _WIN32_WINNT 0x0501 // SDK-required Windows XP API selector.
#include <WbemIdl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/platform_files.h"
#include "pc_fmv_native.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/gizmo_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameobject_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
TEXT_INPUT_LABELS TextInputLabelsEnglish = {
    {{"Hat Up",
      "Hat Right",
      "Hat Down",
      "Hat Left",
      "Button",
      "Low",
      "High",
      "Analogue %d %s",
      "X Axis",
      "Y Axis",
      "Z Axis",
      "X Rotation",
      "Y Rotation",
      "Z Rotation",
      "Left Stick Left",
      "Left Stick Right",
      "Left Stick Up",
      "Left Stick Down",
      "Right Stick Left",
      "Right Stick Right",
      "Right Stick Up",
      "Right Stick Down",
      "Button Y",
      "Button B",
      "Button A",
      "Button X",
      "Left Shoulder",
      "Right Shoulder",
      "Left Trigger",
      "Right Trigger",
      "Left Thumb Stick",
      "Right Thumb Stick",
      "Start",
      "Back",
      "Mouse X",
      "Mouse Y",
      "Mouse Z"}},
    {"Mouse Left", "Mouse Up", "Mouse Wheel Down"},
    {"Mouse Right", "Mouse Down", "Mouse Wheel Up"},
    {"Mouse Left Button", "Mouse Right Button", "Mouse Middle Button"},
    "Mouse Button %d",
    "No Input",
    {"Controller Not Supported", "Not Enough Buttons", "You must configure these items", "You must configure all items"},
    {"POV Up", "POV Right", "POV Down", "POV Left"}};
TEXT_INPUT_LABELS TextInputLabelsShort = {
    {{"Hat Up",
      "Hat Right",
      "Hat Down",
      "Hat Left",
      "B",
      "Low",
      "High",
      "Analogue %d %s",
      "X Axis",
      "Y Axis",
      "Z Axis",
      "X Rotation",
      "Y Rotation",
      "Z Rotation",
      "Left Stick Left",
      "Left Stick Right",
      "Left Stick Up",
      "Left Stick Down",
      "Right Stick Left",
      "Right Stick Right",
      "Right Stick Up",
      "Right Stick Down",
      "BY",
      "BB",
      "BA",
      "BX",
      "Left Shoulder",
      "Right Shoulder",
      "Left Trigger",
      "Right Trigger",
      "Left Thumb Stick",
      "Right Thumb Stick",
      "Start",
      "Back",
      "MX",
      "MY",
      "MZ"}},
    {"Mouse Left", "Mouse Up", "MW-D"},
    {"Mouse Right", "Mouse Down", "MWU"},
    {"LMB", "RMB", "MMB"},
    "MB%d",
    "?",
    {"Controller Not Supported", "Not Enough Buttons", "You must configure these items", "You must configure all items"},
    {"POVU", "POVR", "POVD", "POVL"}};
TEXT_INPUT_LABELS TextInputLabelsFrench = {
    {{"Bouton Hat haut",
      "Bouton Hat droite",
      "Bouton Hat bas",
      "Bouton Hat gauche",
      "Touche",
      "Faible",
      "Eleve(e)",
      "Analogue %d %s",
      "Axe X",
      "Axe Y",
      "Axe Z",
      "Rotation X",
      "Rotation Y",
      "Rotation Z",
      "Stick gauche \xc3\xa0 gauche",
      "Stick gauche \xc3\xa0 droite",
      "Stick gauche en haut",
      "Stick gauche en bas",
      "Stick droit \xc3\xa0 gauche",
      "Stick droit \xc3\xa0 droite",
      "Stick droit en haut",
      "Stick droit en bas",
      "Touche Y",
      "Touche B",
      "Touche A",
      "Touche X",
      "Gachette gauche",
      "Gachette droite",
      "Gachette gauche",
      "Gachette droite",
      "Stick gauche",
      "Stick droit",
      "Start",
      "Retour",
      "Souris X",
      "Souris Y",
      "Souris Z"}},
    {"Souris gauche", "Souris haut", "Souris molette bas"},
    {"Souris droite", "Souris bas", "Souris molette haut"},
    {"Souris bouton gauche", "Souris bouton droit", "Souris bouton milieu"},
    "Souris bouton %d",
    "Vide",
    {"Manette non supportee", "Pas assez de touches", "Tu dois configurer ces actions", "Tu dois configurer toutes les actions"},
    {"Bouton POV haut", "Bouton POV droite", "Bouton POV bas", "Bouton POV gauche"}};
TEXT_INPUT_LABELS TextInputLabelsItalian = {{{"Hat su",
                                              "Hat destra",
                                              "Hat gi\xc3\xb9",
                                              "Hat sinistra",
                                              "Pulsante",
                                              "Basso",
                                              "Alto",
                                              "Analogico %d %s",
                                              "Asse X",
                                              "Asse Y",
                                              "Asse Z",
                                              "Rotazione X",
                                              "Rotazione Y",
                                              "Rotazione Z",
                                              "Levetta sinistra a sinistra",
                                              "Levetta sinistra a destra",
                                              "Levetta sinistra su",
                                              "Levetta sinistra gi\xc3\xb9",
                                              "Levetta destra a sinistra",
                                              "Levetta destra a destra",
                                              "Levetta destra su",
                                              "Levetta destra gi\xc3\xb9",
                                              "Pulsante Y",
                                              "Pulsante B",
                                              "Pulsante A",
                                              "Pulsante X",
                                              "Pulsante posteriore sinistro",
                                              "Pulsante posteriore destro",
                                              "Grilletto sinistro",
                                              "Grilletto destro",
                                              "Levetta sinistra",
                                              "Levetta destra",
                                              "Start",
                                              "Back",
                                              "Mouse X",
                                              "Mouse Y",
                                              "Mouse Z"}},
                                            {"Mouse a sinistra", "Mouse su", "Rotellina del mouse gi\xc3\xb9"},
                                            {"Mouse a destra", "Mouse gi\xc3\xb9", "Rotellina del mouse su"},
                                            {"Pulsante sinistro del mouse", "Pulsante destro del mouse", "Pulsante centrale del mouse"},
                                            "Pulsante %d del mouse",
                                            "Nessuno",
                                            {"Controller non supportato", "Non ci sono abbastanza pulsanti",
                                             "Devi configurare questi elementi", "Devi configurare tutti gli elementi"},
                                            {"POV su", "POV destra", "POV gi\xc3\xb9", "POV sinistra"}};
TEXT_INPUT_LABELS TextInputLabelsGerman = {{{"Hat hoch",
                                             "Hat rechts",
                                             "Hat runter",
                                             "Hat links",
                                             "Taste",
                                             "Niedrig",
                                             "Hoch",
                                             "Analog %d $s",
                                             "X-Achse",
                                             "Y-Achse",
                                             "Z-Achse",
                                             "X-Drehung",
                                             "Y-Drehung",
                                             "Z-Drehung",
                                             "Linker Stick links",
                                             "Linker Stick rechts",
                                             "Linker Stick hoch",
                                             "Linker Stick runter",
                                             "Rechter Stick links",
                                             "Rechter Stick rechts",
                                             "Rechter Stick hoch",
                                             "Rechter Stick runter",
                                             "Y-Taste",
                                             "B-Taste",
                                             "A-Taste",
                                             "X-Taste",
                                             "Linker Bumper",
                                             "Rechter Bumper",
                                             "Linker Schalter",
                                             "Rechter Schalter",
                                             "Linker Stick",
                                             "Rechter Stick",
                                             "Start",
                                             "Zuruck",
                                             "Maustaste X",
                                             "Maustaste Y",
                                             "Maustaste Z"}},
                                           {"Maus links", "Maus hoch", "Mausrad"},
                                           {"Maus rechts", "Maus runter", "Mausrad"},
                                           {"L. Maustaste", "R. Maustaste", "M. Maustaste"},
                                           "Maustaste %d",
                                           "Keine Eingabe",
                                           {"Controller wird nicht unterstutzt", "Nicht genugend Tasten",
                                            "Du musst diese Aktionen konfigurieren", "Du musst alle Aktionen konfigurieren"},
                                           {"POV hoch", "POV rechts", "POV runter", "POV links"}};
TEXT_INPUT_LABELS TextInputLabelsSpanish = {
    {{"Hat arriba",
      "Hat derecha",
      "Hat abajo",
      "Hat izquierda",
      "Bot\xc3\xb3n",
      "Bajo",
      "Alto",
      "Analogico %d %s",
      "Eje X",
      "Eje Y",
      "Eje Z",
      "Rotacion X",
      "Rotacion Y",
      "Rotacion Z",
      "Stick izquierdo izquierda",
      "Stick izquierdo derecha",
      "Stick izquierdo arriba",
      "Stick izquierdo abajo",
      "Stick derecho izquierda",
      "Stick derecho derecha",
      "Stick derecho arriba",
      "Stick derecho abajo",
      "Bot\xc3\xb3n Y",
      "Bot\xc3\xb3n B",
      "Bot\xc3\xb3n A",
      "Bot\xc3\xb3n X",
      "Bot\xc3\xb3n superior frontal izq.",
      "Bot\xc3\xb3n superior frontal der.",
      "Gatillo izquierdo",
      "Gatillo derecho",
      "Stick izquierdo",
      "Stick derecho",
      "Start",
      "Atras",
      "Rat\xc3\xb3n X",
      "Rat\xc3\xb3n Y",
      "Rat\xc3\xb3n Z"}},
    {"Rat\xc3\xb3n izquierda", "Rat\xc3\xb3n arriba", "Rueda rat\xc3\xb3n abajo"},
    {"Rat\xc3\xb3n derecha", "Rat\xc3\xb3n abajo", "Rueda rat\xc3\xb3n arriba"},
    {"Bot\xc3\xb3n izquierdo rat\xc3\xb3n", "Bot\xc3\xb3n derecho rat\xc3\xb3n", "Bot\xc3\xb3n medio rat\xc3\xb3n"},
    "Bot\xc3\xb3n %d rat\xc3\xb3n",
    "Ningun dispositivo",
    {"Mando incompatible", "No hay suficientes bot\xc3\xb3nes", "Configura estos elementos", "Configura todas los elementos"},
    {"POV arriba", "POV derecha", "POV abajo", "POV izquierda"}};
TEXT_INPUT_LABELS TextInputLabelsDanish = {{{"Hat-switch Op",
                                             "Hat-switch Hojre",
                                             "Hat-switch Ned",
                                             "Hat-switch Venstre",
                                             "Knap",
                                             "Lav",
                                             "Hoj",
                                             "Analog %d %s",
                                             "X Akse",
                                             "Y Akse",
                                             "Z Akse",
                                             "X Rotation",
                                             "Y Rotation",
                                             "Z Rotation",
                                             "Venstre Styrepind Venstre",
                                             "Venstre Styrepind Hojre",
                                             "Venstre Styrepind Op",
                                             "Venstre Styrepind Ned",
                                             "Hojre Styrepind Venstre",
                                             "Hojre Styrepind Hojre",
                                             "Hojre Styrepind Op",
                                             "Hojre Styrepind Ned",
                                             "Y",
                                             "B",
                                             "A",
                                             "X",
                                             "Venstre Kantknap",
                                             "Hojre Kantknap",
                                             "Venstre udloser",
                                             "Hojre udloser",
                                             "Venstre styrepind",
                                             "Hojre styrepind",
                                             "Start",
                                             "Tilbage",
                                             "Mus X",
                                             "Mus Y",
                                             "Mus Z"}},
                                           {"Mus Venstre", "Mus Op", "Musehjul Ned"},
                                           {"Mus Hojre", "Mus Ned", "Musehjul Op"},
                                           {"Venstre Museknap", "Hojre Museknap", "Mellem Museknap"},
                                           "Museknap %d",
                                           "Ingen Input",
                                           {"Kontrolleren er ikke understottet", "Ikke nok knapper pa kontrolleren",
                                            "Disse egenskaber skal konfigureres", "Alle egenskaber skal konfigureres"},
                                           {"POV-switch Op", "POV-switch Hojre", "POV-switch Ned", "POV-switch Venstre"}};
TEXT_INPUT_LABELS TextInputLabelsPolish = {
    {{"Hat gora",
      "Hat prawo",
      "Hat dol",
      "Hat lewo",
      "Przycisk",
      "Nisko",
      "Wysoko",
      "Analogowy %s %d",
      "Os X",
      "Os Y",
      "Os Z",
      "Obrot X",
      "Obrot Y",
      "Obrot Z",
      "Lewy drazek w lewo",
      "Lewy drazek w prawo",
      "Lewy drazek do gory",
      "Lewy drazek do dolu",
      "Prawy drazek w lewo",
      "Prawy drazek w prawo",
      "Prawy drazek do gory",
      "Prawy drazek do dolu",
      "Przycisk Y",
      "Przycisk B",
      "Przycisk A",
      "Przycisk X",
      "Lewy przycisk shoulder",
      "Prawy przycisk shoulder",
      "Lewy spust",
      "Prawy spust",
      "Lewy drazek",
      "Prawy drazek",
      "Start",
      "Wstecz",
      "Mysz X",
      "Mysz Y",
      "Mysz Z"}},
    {"Mysz w lewo", "Mysz do gory", "Kolko myszy do dolu"},
    {"Mysz w prawo", "Mysz do dolu", "Kolko myszy do gory"},
    {"Lewy przycisk myszy", "Prawy przycisk myszy", "Srodkowy przycisk myszy"},
    "Przycisk myszy %d",
    "Brak danych",
    {"Kontroler nie obslugiwany", "Za malo przyciskow", "Musisz skonfigurowac te elementy", "Musisz skonfigurowac wszystkie elementy"},
    {"POV gora", "POV prawo", "POV dol", "POV lewo"}};

TEXT_INPUT_LABELS TextInputLabelsRussian = {
    {{"Hat Up",
      "Hat Right",
      "Hat Down",
      "Hat Left",
      "Button",
      "Low",
      "High",
      "Analogue %d %s",
      "X Axis",
      "Y Axis",
      "Z Axis",
      "X Rotation",
      "Y Rotation",
      "Z Rotation",
      "Left Stick Left",
      "Left Stick Right",
      "Left Stick Up",
      "Left Stick Down",
      "Right Stick Left",
      "Right Stick Right",
      "Right Stick Up",
      "Right Stick Down",
      "Button Y",
      "Button B",
      "Button A",
      "Button X",
      "Left Shoulder",
      "Right Shoulder",
      "Left Trigger",
      "\xd0\x9f\xd1\x80\xd0\xb0\xd0\xb2\xd1\x8b\xd0\xb9 \xd0\xba\xd1\x83\xd1\x80\xd0\xbe\xd0\xba",
      "\xd0\x9b\xd0\xb5\xd0\xb2\xd1\x8b\xd0\xb9 \xd0\xb4\xd0\xb6\xd0\xbe\xd0\xb9\xd1\x81\xd1\x82\xd0\xb8\xd0\xba",
      "\xd0\x9f\xd1\x80\xd0\xb0\xd0\xb2\xd1\x8b\xd0\xb9 \xd0\xb4\xd0\xb6\xd0\xbe\xd0\xb9\xd1\x81\xd1\x82\xd0\xb8\xd0\xba",
      "\xd0\xa1\xd1\x82\xd0\xb0\xd1\x80\xd1\x82",
      "\xd0\x9d\xd0\xb0\xd0\xb7\xd0\xb0\xd0\xb4",
      "Mouse X",
      "Mouse Y",
      "Mouse Z"}},
    {"Mouse Left", "Mouse Up", "Mouse Wheel Down"},
    {"Mouse Right", "Mouse Down", "Mouse Wheel Up"},
    {"Mouse Left Button", "Mouse Right Button", "Mouse Middle Button"},
    "Mouse Button %d",
    "No Input",
    {"Controller Not Supported", "Not Enough Buttons", "You must configure these items", "You must configure all items"},
    {"POV Up", "POV Right", "POV Down", "POV Left"}};

TEXT_INPUT_LABELS TextInputLabelsCzech = {
    {{"Hat Up",
      "Hat Right",
      "Hat Down",
      "Hat Left",
      "Button",
      "Low",
      "High",
      "Analogue %d %s",
      "X Axis",
      "Y Axis",
      "Z Axis",
      "X Rotation",
      "Y Rotation",
      "Z Rotation",
      "Left Stick Left",
      "Left Stick Right",
      "Left Stick Up",
      "Left Stick Down",
      "Right Stick Left",
      "Right Stick Right",
      "Right Stick Up",
      "Right Stick Down",
      "Button Y",
      "Button B",
      "Button A",
      "Button X",
      "Left Shoulder",
      "Right Shoulder",
      "Left Trigger",
      "Right Trigger",
      "Left Thumb Stick",
      "Right Thumb Stick",
      "Start",
      "Back",
      "Mouse X",
      "Mouse Y",
      "Mouse Z"}},
    {"Mouse Left", "Mouse Up", "KOLE\xc4\x8cKO MY\xc5\xa0I DOL\xc5\xae"},
    {"Mouse Right", "Mouse Down", "KOLE\xc4\x8cKO MY\xc5\xa0I NAHORU"},
    {"LEV\xc3\x89 TLA\xc4\x8c\xc3\x8dTKO MY\xc5\xa0I", "PRAV\xc3\x89 TLA\xc4\x8c\xc3\x8dTKO MY\xc5\xa0I",
     "PROST\305\230EDN\303\215 TLA\304\214\303\215TKO MY\305\240I"},
    "TLA\xc4\x8c\xc3\x8dTKO %d",
    "No Input",
    {"Controller Not Supported", "Not Enough Buttons", "You must configure these items", "You must configure all items"},
    {"POV Up", "POV Right", "POV Down", "POV Left"}};
char *TextInputKeyNamesDefault[238] = {"(empty)",
                                       "ESC",
                                       "1",
                                       "2",
                                       "3",
                                       "4",
                                       "5",
                                       "6",
                                       "7",
                                       "8",
                                       "9",
                                       "0",
                                       "MINUS",
                                       "EQUALS",
                                       "BACKSPACE",
                                       "TAB",
                                       "Q",
                                       "W",
                                       "E",
                                       "R",
                                       "T",
                                       "Y",
                                       "U",
                                       "I",
                                       "O",
                                       "P",
                                       "LBRACKET",
                                       "RBRACKET",
                                       "ENTER",
                                       "L CTRL",
                                       "A",
                                       "S",
                                       "D",
                                       "F",
                                       "G",
                                       "H",
                                       "J",
                                       "K",
                                       "L",
                                       "SEMICOLON",
                                       "APOSTROPHE",
                                       "GRAVE",
                                       "L SHIFT",
                                       "#",
                                       "Z",
                                       "X",
                                       "C",
                                       "V",
                                       "B",
                                       "N",
                                       "M",
                                       "COMMA",
                                       "STOP",
                                       "FORE SLASH",
                                       "R SHIFT",
                                       "MULT",
                                       "L ALT",
                                       "SPACE",
                                       "CAPSLOCK",
                                       "F1",
                                       "F2",
                                       "F3",
                                       "F4",
                                       "F5",
                                       "F6",
                                       "F7",
                                       "F8",
                                       "F9",
                                       "F10",
                                       "NUMLOCK",
                                       "SCROLL LOCK",
                                       "NUM 7",
                                       "NUM 8",
                                       "NUM 9",
                                       "NUM MINUS",
                                       "NUM 4",
                                       "NUM 5",
                                       "NUM 6",
                                       "NUM ADD",
                                       "NUM 1",
                                       "NUM 2",
                                       "NUM 3",
                                       "NUM 0",
                                       "NUM POINT",
                                       "",
                                       "",
                                       "OEM_102",
                                       "F11",
                                       "F12",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "F13",
                                       "F14",
                                       "F15",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "KANA",
                                       "",
                                       "",
                                       "ABNT_C1",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "CONVERT",
                                       "",
                                       "NOCONVERT",
                                       "",
                                       "YEN",
                                       "ABNT_C2",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "NUM EQUAL",
                                       "",
                                       "",
                                       "PREVTRACK",
                                       "AT",
                                       "COLON",
                                       "UNDERLINE",
                                       "KANJI",
                                       "STOP",
                                       "AX",
                                       "UNLABELED",
                                       "",
                                       "NEXTTRACK",
                                       "",
                                       "",
                                       "NUM ENT",
                                       "RGT CTRL",
                                       "",
                                       "",
                                       "MUTE",
                                       "CALC",
                                       "PLAY",
                                       "",
                                       "MEDIASTOP",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "VOLDOWN",
                                       "",
                                       "VOLUP",
                                       "",
                                       "WEBHOME",
                                       "NUM COMMA",
                                       "",
                                       "NUM DIV",
                                       "",
                                       "SYSRQ",
                                       "RGT ALT",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "PAUSE",
                                       "",
                                       "HOME",
                                       "UP",
                                       "PG UP",
                                       "",
                                       "LEFT",
                                       "",
                                       "RIGHT",
                                       "",
                                       "END",
                                       "DOWN",
                                       "PG DOWN",
                                       "INSERT",
                                       "DELETE",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "LT WIN",
                                       "RT WIN",
                                       "APPS",
                                       "POWER",
                                       "SLEEP",
                                       "",
                                       "",
                                       "",
                                       "WAKE",
                                       "",
                                       "WEBSEARCH",
                                       "WEBFAVORITES",
                                       "WEBREFRESH",
                                       "WEBSTOP",
                                       "WEBFORWARD",
                                       "WEBBACK",
                                       "MYCOMPUTER",
                                       "MAIL",
                                       "MEDIASELECT"};
char *TextInputKeyNamesEnglish[238] = {"(empty)",
                                       "ESC",
                                       "1",
                                       "2",
                                       "3",
                                       "4",
                                       "5",
                                       "6",
                                       "7",
                                       "8",
                                       "9",
                                       "0",
                                       "MINUS",
                                       "EQUALS",
                                       "BACKSPACE",
                                       "TAB",
                                       "Q",
                                       "W",
                                       "E",
                                       "R",
                                       "T",
                                       "Y",
                                       "U",
                                       "I",
                                       "O",
                                       "P",
                                       "LBRACKET",
                                       "RBRACKET",
                                       "ENTER",
                                       "L CTRL",
                                       "A",
                                       "S",
                                       "D",
                                       "F",
                                       "G",
                                       "H",
                                       "J",
                                       "K",
                                       "L",
                                       "SEMICOLON",
                                       "APOSTROPHE",
                                       "GRAVE",
                                       "L SHIFT",
                                       "\\",
                                       "Z",
                                       "X",
                                       "C",
                                       "V",
                                       "B",
                                       "N",
                                       "M",
                                       "COMMA",
                                       "STOP",
                                       "FORE SLASH",
                                       "R SHIFT",
                                       "MULT",
                                       "L ALT",
                                       "SPACE",
                                       "CAPSLOCK",
                                       "F1",
                                       "F2",
                                       "F3",
                                       "F4",
                                       "F5",
                                       "F6",
                                       "F7",
                                       "F8",
                                       "F9",
                                       "F10",
                                       "NUMLOCK",
                                       "SCROLL LOCK",
                                       "NUM 7",
                                       "NUM 8",
                                       "NUM 9",
                                       "NUM MINUS",
                                       "NUM 4",
                                       "NUM 5",
                                       "NUM 6",
                                       "NUM ADD",
                                       "NUM 1",
                                       "NUM 2",
                                       "NUM 3",
                                       "NUM 0",
                                       "NUM POINT",
                                       "",
                                       "",
                                       "OEM_102",
                                       "F11",
                                       "F12",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "F13",
                                       "F14",
                                       "F15",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "KANA",
                                       "",
                                       "",
                                       "ABNT_C1",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "CONVERT",
                                       "",
                                       "NOCONVERT",
                                       "",
                                       "YEN",
                                       "ABNT_C2",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "NUM EQUAL",
                                       "",
                                       "",
                                       "PREVTRACK",
                                       "AT",
                                       "COLON",
                                       "UNDERLINE",
                                       "KANJI",
                                       "STOP",
                                       "AX",
                                       "UNLABELED",
                                       "",
                                       "NEXTTRACK",
                                       "",
                                       "",
                                       "NUM ENT",
                                       "RGT CTRL",
                                       "",
                                       "",
                                       "MUTE",
                                       "CALC",
                                       "PLAY",
                                       "",
                                       "MEDIASTOP",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "VOLDOWN",
                                       "",
                                       "VOLUP",
                                       "",
                                       "WEBHOME",
                                       "NUM COMMA",
                                       "",
                                       "NUM DIV",
                                       "",
                                       "SYSRQ",
                                       "RGT ALT",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "PAUSE",
                                       "",
                                       "HOME",
                                       "UP",
                                       "PG UP",
                                       "",
                                       "LEFT",
                                       "",
                                       "RIGHT",
                                       "",
                                       "END",
                                       "DOWN",
                                       "PG DOWN",
                                       "INSERT",
                                       "DELETE",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "LT WIN",
                                       "RT WIN",
                                       "APPS",
                                       "POWER",
                                       "SLEEP",
                                       "",
                                       "",
                                       "",
                                       "WAKE",
                                       "",
                                       "WEBSEARCH",
                                       "WEBFAVORITES",
                                       "WEBREFRESH",
                                       "WEBSTOP",
                                       "WEBFORWARD",
                                       "WEBBACK",
                                       "MYCOMPUTER",
                                       "MAIL",
                                       "MEDIASELECT"};

char *TextInputKeyNamesCzech[238] = {"(EMPTY)",
                                     "ESC",
                                     "1",
                                     "2",
                                     "3",
                                     "4",
                                     "5",
                                     "6",
                                     "7",
                                     "8",
                                     "9",
                                     "0",
                                     "Rovn\xc3\xadtko",
                                     "H\303\241\304\215ek",
                                     "BACKSPACE",
                                     "Tabul\xc3\xa1tor",
                                     "Q",
                                     "W",
                                     "E",
                                     "R",
                                     "T",
                                     "Z",
                                     "U",
                                     "I",
                                     "O",
                                     "P",
                                     "\xc3\x9a",
                                     "Z\xc3\xa1vorka",
                                     "ENTER",
                                     "Lev\xc3\xbd CTRL",
                                     "A",
                                     "S",
                                     "D",
                                     "F",
                                     "G",
                                     "H",
                                     "J",
                                     "K",
                                     "L",
                                     "\xc5\xae",
                                     "PARAGRAF",
                                     "St\305\231edn\303\255k",
                                     "Lev\xc3\xbd SHIFT",
                                     "UVOZOVKY",
                                     "Y",
                                     "X",
                                     "C",
                                     "V",
                                     "B",
                                     "N",
                                     "M",
                                     "\xc4\x8c\xc3\xa1rka",
                                     "Te\xc4\x8dka",
                                     "Poml\xc4\x8dka",
                                     "Prav\xc3\xbd SHIFT",
                                     "MULT",
                                     "Lev\xc3\xbd ALT",
                                     "Mezern\xc3\xadk",
                                     "CAPSLOCK",
                                     "F1",
                                     "F2",
                                     "F3",
                                     "F4",
                                     "F5",
                                     "F6",
                                     "F7",
                                     "F8",
                                     "F9",
                                     "F10",
                                     "NUMLOCK",
                                     "SCROLL LOCK",
                                     "NUM 7",
                                     "NUM 8",
                                     "NUM 9",
                                     "NUM MINUS",
                                     "NUM 4",
                                     "NUM 5",
                                     "NUM 6",
                                     "NUM ADD",
                                     "NUM 1",
                                     "NUM 2",
                                     "NUM 3",
                                     "NUM 0",
                                     "NUM POINT",
                                     "",
                                     "",
                                     "OEM_102",
                                     "F11",
                                     "F12",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "F13",
                                     "F14",
                                     "F15",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "KANA",
                                     "",
                                     "",
                                     "ABNT_C1",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "CONVERT",
                                     "",
                                     "NOCONVERT",
                                     "",
                                     "YEN",
                                     "ABNT_C2",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "NUM EQUAL",
                                     "",
                                     "",
                                     "PREVTRACK",
                                     "AT",
                                     "COLON",
                                     "UNDERLINE",
                                     "KANJI",
                                     "STOP",
                                     "AX",
                                     "UNLABELED",
                                     "",
                                     "NEXTTRACK",
                                     "",
                                     "",
                                     "NUM ENT",
                                     "Prav\xc3\xbd CTRL",
                                     "",
                                     "",
                                     "MUTE",
                                     "CALC",
                                     "PLAY",
                                     "",
                                     "MEDIASTOP",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "VOLDOWN",
                                     "",
                                     "VOLUP",
                                     "",
                                     "WEBHOME",
                                     "NUM COMMA",
                                     "",
                                     "NUM DIV",
                                     "",
                                     "SYSRQ",
                                     "Prav\xc3\xbd ALT",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "PAUSE",
                                     "",
                                     "HOME",
                                     "UP",
                                     "PG UP",
                                     "",
                                     "LEFT",
                                     "",
                                     "RIGHT",
                                     "",
                                     "END",
                                     "DOWN",
                                     "PG DOWN",
                                     "INSERT",
                                     "DELETE",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "",
                                     "Lev\xc3\xbd WIN",
                                     "Prav\xc3\xbd WIN",
                                     "APPS",
                                     "POWER",
                                     "SLEEP",
                                     "",
                                     "",
                                     "",
                                     "WAKE",
                                     "",
                                     "WEBSEARCH",
                                     "WEBFAVORITES",
                                     "WEBREFRESH",
                                     "WEBSTOP",
                                     "WEBFORWARD",
                                     "WEBBACK",
                                     "MYCOMPUTER",
                                     "MAIL",
                                     "MEDIASELECT"};

char *TextInputKeyNamesFrench[222] = {"(empty)",
                                      "ECHAP",
                                      "1",
                                      "2",
                                      "3",
                                      "4",
                                      "5",
                                      "6",
                                      "7",
                                      "8",
                                      "9",
                                      "0",
                                      ")",
                                      "EGAL",
                                      "RET.ARR",
                                      "TAB",
                                      "A",
                                      "Z",
                                      "E",
                                      "R",
                                      "T",
                                      "Y",
                                      "U",
                                      "I",
                                      "O",
                                      "P",
                                      "^",
                                      "|",
                                      "ENTREE",
                                      "CTRL G",
                                      "Q",
                                      "S",
                                      "D",
                                      "F",
                                      "G",
                                      "H",
                                      "J",
                                      "K",
                                      "L",
                                      "M",
                                      "\xc3\x99",
                                      "\xb2",
                                      "MAJ GAUCHE",
                                      "*",
                                      "W",
                                      "X",
                                      "C",
                                      "V",
                                      "B",
                                      "N",
                                      "VIRGULE",
                                      "POINT VIRGULE",
                                      "DEUX POINTS",
                                      "POINT D'EXCLAMATION",
                                      "MAJ D",
                                      "FOIS",
                                      "ALT G",
                                      "ESPACE",
                                      "VERR MAJ",
                                      "F1",
                                      "F2",
                                      "F3",
                                      "F4",
                                      "F5",
                                      "F6",
                                      "F7",
                                      "F8",
                                      "F9",
                                      "F10",
                                      "VERR NUM",
                                      "ARRET DEFIL",
                                      "7 NUM",
                                      "8 NUM",
                                      "9 NUM",
                                      "MOINS NUM",
                                      "4 NUM",
                                      "5 NUM",
                                      "6 NUM",
                                      "PLUS NUM",
                                      "1 NUM",
                                      "2 NUM",
                                      "3 NUM",
                                      "0 NUM",
                                      "POINT NUM",
                                      "",
                                      "",
                                      "{",
                                      "F11",
                                      "F12",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "F13",
                                      "F14",
                                      "F15",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "KANA",
                                      "",
                                      "",
                                      "ABNT_C1",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "CONVERT",
                                      "",
                                      "NOCONVERT",
                                      "",
                                      "YEN",
                                      "ABNT_C2",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "EGAL NUM",
                                      "",
                                      "",
                                      "PREVTRACK",
                                      "%",
                                      "M",
                                      "\xb0",
                                      "KANJI",
                                      "STOP",
                                      "AX",
                                      "UNLABELED",
                                      "",
                                      "NEXTTRACK",
                                      "",
                                      "",
                                      "ENTR NUM",
                                      "CTRL D",
                                      "",
                                      "",
                                      "MUTE",
                                      "CALC",
                                      "PLAY",
                                      "",
                                      "MEDIASTOP",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "VOLDOWN",
                                      "",
                                      "VOLUP",
                                      "",
                                      "www",
                                      "POINT NUM",
                                      "",
                                      "DIV NUM",
                                      "",
                                      "IMPR SYST",
                                      "ALTGR",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "PAUSE ATTN",
                                      "",
                                      "ORIG",
                                      "HAUT",
                                      "PG HT",
                                      "",
                                      "GAUCHE",
                                      "",
                                      "DROITE",
                                      "",
                                      "FIN",
                                      "BAS",
                                      "PG BAS",
                                      "INSER",
                                      "SUPPR",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "WINDOWS G",
                                      "WINDOWS D",
                                      "APPS"};

char *TextInputKeyNamesItalian[222] = {"(EMPTY)",
                                       "ESC",
                                       "1",
                                       "2",
                                       "3",
                                       "4",
                                       "5",
                                       "6",
                                       "7",
                                       "8",
                                       "9",
                                       "0",
                                       "APOSTROFO",
                                       "\xc3\xac",
                                       "INDIETRO",
                                       "TAB",
                                       "Q",
                                       "W",
                                       "E",
                                       "R",
                                       "T",
                                       "Y",
                                       "U",
                                       "I",
                                       "O",
                                       "P",
                                       "\xc3\xa8",
                                       "+",
                                       "INVIO",
                                       "CTRL SX",
                                       "A",
                                       "S",
                                       "D",
                                       "F",
                                       "G",
                                       "H",
                                       "J",
                                       "K",
                                       "L",
                                       "\xc3\xb2",
                                       "\xc3\xa0",
                                       "\\",
                                       "MAIUSC SX",
                                       "\xc3\xb9",
                                       "Z",
                                       "X",
                                       "C",
                                       "V",
                                       "B",
                                       "N",
                                       "M",
                                       "VIRGOLA",
                                       ".",
                                       "-",
                                       "MAIUSC DX",
                                       "ASTER.",
                                       "ALT SX",
                                       "SPAZIO",
                                       "BLOC MAIUSC",
                                       "F1",
                                       "F2",
                                       "F3",
                                       "F4",
                                       "F5",
                                       "F6",
                                       "F7",
                                       "F8",
                                       "F9",
                                       "F10",
                                       "BLOC NUM",
                                       "BLOC SCORR",
                                       "TASTNUM 7",
                                       "TASTNUM 8",
                                       "TASTNUM 9",
                                       "TASTNUM -",
                                       "TASTNUM 4",
                                       "TASTNUM 5",
                                       "TASTNUM 6",
                                       "TASTNUM +",
                                       "TASTNUM 1",
                                       "TASTNUM 2",
                                       "TASTNUM 3",
                                       "TASTNUM 0",
                                       "TASTNUM .",
                                       "",
                                       "",
                                       "{",
                                       "F11",
                                       "F12",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "F13",
                                       "F14",
                                       "F15",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "KANA",
                                       "",
                                       "",
                                       "ABNT_C1",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "CONVERT",
                                       "",
                                       "NOCONVERT",
                                       "",
                                       "YEN",
                                       "ABNT_C2",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "TASTNUM =",
                                       "",
                                       "",
                                       "PREVTRACK",
                                       "AT",
                                       ":",
                                       "_",
                                       "KANJI",
                                       "STOP",
                                       "AX",
                                       "UNLABELED",
                                       "",
                                       "NEXTTRACK",
                                       "",
                                       "",
                                       "TASTNUM INVIO",
                                       "CTRL DX",
                                       "",
                                       "",
                                       "MUTE",
                                       "CALC",
                                       "PLAY",
                                       "",
                                       "MEDIASTOP",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "VOL GI\xc3\x99",
                                       "",
                                       "VOL SU",
                                       "",
                                       "WEBHOME",
                                       "TASTNUM ,",
                                       "",
                                       "TASTNUM /",
                                       "",
                                       "RSIST",
                                       "ALT DX",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "PAUSA",
                                       "",
                                       "HOME",
                                       "FRECCIA SU",
                                       "PAGSU",
                                       "",
                                       "FRECCIA SX",
                                       "",
                                       "FRECCIA DX",
                                       "",
                                       "FINE",
                                       "FRECCIA GI\xc3\x99",
                                       "PAGGI\xc3\x99",
                                       "INS",
                                       "CANC",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "TASTO WIN SX",
                                       "TASTO WIN DX",
                                       "APPS"};

char *TextInputKeyNamesGerman[222] = {"(LEER)",
                                      "ESC",
                                      "1",
                                      "2",
                                      "3",
                                      "4",
                                      "5",
                                      "6",
                                      "7",
                                      "8",
                                      "9",
                                      "0",
                                      "\xc3\x9f",
                                      "\xc2\xb4",
                                      "R\303\234CKTASTE",
                                      "TAB",
                                      "Q",
                                      "W",
                                      "E",
                                      "R",
                                      "T",
                                      "Z",
                                      "U",
                                      "I",
                                      "O",
                                      "P",
                                      "\xc3\x9c",
                                      "+",
                                      "EINGABE",
                                      "STRG LINKS",
                                      "A",
                                      "S",
                                      "D",
                                      "F",
                                      "G",
                                      "H",
                                      "J",
                                      "K",
                                      "L",
                                      "\xc3\x96",
                                      "\xc3\x84",
                                      "^",
                                      "UMSCH LINKS",
                                      "#",
                                      "Y",
                                      "X",
                                      "C",
                                      "V",
                                      "B",
                                      "N",
                                      "M",
                                      ",",
                                      ".",
                                      "-",
                                      "UMSCH RECHTS",
                                      "NUM *",
                                      "ALT LINKS",
                                      "LEERTASTE",
                                      "FESTSTELLTASTE",
                                      "F1",
                                      "F2",
                                      "F3",
                                      "F4",
                                      "F5",
                                      "F6",
                                      "F7",
                                      "F8",
                                      "F9",
                                      "F10",
                                      "NUM",
                                      "ROLLEN",
                                      "NUM 7",
                                      "NUM 8",
                                      "NUM 9",
                                      "NUM -",
                                      "NUM 4",
                                      "NUM 5",
                                      "NUM 6",
                                      "NUM +",
                                      "NUM 1",
                                      "NUM 2",
                                      "NUM 3",
                                      "NUM 0",
                                      "NUM ,",
                                      "",
                                      "",
                                      "{",
                                      "F11",
                                      "F12",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "F13",
                                      "F14",
                                      "F15",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "KANA",
                                      "",
                                      "",
                                      "ABNT_C1",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "CONVERT",
                                      "",
                                      "NOCONVERT",
                                      "",
                                      "YEN",
                                      "ABNT_C2",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "NUM EQUAL",
                                      "",
                                      "",
                                      "PREVTRACK",
                                      "\xe4",
                                      "\xf6",
                                      "?",
                                      "KANJI",
                                      "STOP",
                                      "AX",
                                      "UNBENANNT",
                                      "",
                                      "NEXTTRACK",
                                      "",
                                      "",
                                      "NUM EINGABE",
                                      "STRG RECHTS",
                                      "",
                                      "",
                                      "MUTE",
                                      "CALC",
                                      "PLAY",
                                      "",
                                      "MEDIASTOP",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "VOLDOWN",
                                      "",
                                      "VOLUP",
                                      "",
                                      "WEBHOME",
                                      "NUM ,",
                                      "",
                                      "NUM /",
                                      "",
                                      "SYSRQ",
                                      "ALT RECHTS",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "PAUSE",
                                      "",
                                      "Pos1",
                                      "PFEIL OBEN",
                                      "BILD AUF",
                                      "",
                                      "PFEIL LINKS",
                                      "",
                                      "PFEIL RECHTS",
                                      "",
                                      "ENDE",
                                      "PFEIL UNTEN",
                                      "BILD AB",
                                      "EINFG",
                                      "ENTF",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "WIN-TASTE LINKS",
                                      "WIN-TASTE RECHTS",
                                      "APPS"};

char *TextInputKeyNamesSpanish[222] = {"(VAC\xc3\x8dO)",
                                       "ESC",
                                       "1",
                                       "2",
                                       "3",
                                       "4",
                                       "5",
                                       "6",
                                       "7",
                                       "8",
                                       "9",
                                       "0",
                                       "'",
                                       "\xc2\xa1",
                                       "RETRO.",
                                       "TAB",
                                       "Q",
                                       "W",
                                       "E",
                                       "R",
                                       "T",
                                       "Y",
                                       "U",
                                       "I",
                                       "O",
                                       "P",
                                       "`",
                                       "+",
                                       "INTRO",
                                       "CTRL IZDA",
                                       "A",
                                       "S",
                                       "D",
                                       "F",
                                       "G",
                                       "H",
                                       "J",
                                       "K",
                                       "L",
                                       "\xc3\x91",
                                       "\xc2\xb4",
                                       "\xc2\xba",
                                       "MAY\xc3\x9aS IZDA",
                                       "\xc3\x87",
                                       "Z",
                                       "X",
                                       "C",
                                       "V",
                                       "B",
                                       "N",
                                       "M",
                                       "COMA",
                                       "PUNTO",
                                       "BARRA",
                                       "MAY\xc3\x9aS DCHA",
                                       "MULT",
                                       "ALT IZDA",
                                       "ESPACIO",
                                       "BLOQ MAY\xc3\x9aS",
                                       "F1",
                                       "F2",
                                       "F3",
                                       "F4",
                                       "F5",
                                       "F6",
                                       "F7",
                                       "F8",
                                       "F9",
                                       "F10",
                                       "BLOQ N\xc3\x9aM",
                                       "BLOQ DESPL",
                                       "N\xc3\x9aM 7",
                                       "N\xc3\x9aM 8",
                                       "N\xc3\x9aM 9",
                                       "N\xc3\x9aM MENOS",
                                       "N\xc3\x9aM 4",
                                       "N\xc3\x9aM 5",
                                       "N\xc3\x9aM 6",
                                       "N\xc3\x9aM M\xc3\x81S",
                                       "N\xc3\x9aM 1",
                                       "N\xc3\x9aM 2",
                                       "N\xc3\x9aM 3",
                                       "N\xc3\x9aM 0",
                                       "N\xc3\x9aM PUNTO",
                                       "",
                                       "",
                                       "{",
                                       "F11",
                                       "F12",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "F13",
                                       "F14",
                                       "F15",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "KANA",
                                       "",
                                       "",
                                       "ABNT_C1",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "CONVERT",
                                       "",
                                       "NOCONVERT",
                                       "",
                                       "YEN",
                                       "ABNT_C2",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "N\xc3\x9aM IGUAL",
                                       "",
                                       "",
                                       "PISTA ANT",
                                       "ARROBA",
                                       "DOS PUNTOS",
                                       "SUBRAYAR",
                                       "KANJI",
                                       "DETENER",
                                       "AX",
                                       "UNLABELED",
                                       "",
                                       "PISTA SIG",
                                       "",
                                       "",
                                       "N\xc3\x9aM INT",
                                       "CTRL DCHA",
                                       "",
                                       "",
                                       "SILENCIO",
                                       "CALC",
                                       "REPROD",
                                       "",
                                       "DETENER",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "VOL ABAJ",
                                       "",
                                       "VOL ARRI",
                                       "",
                                       "INICIOWEB",
                                       "N\xc3\x9aM COMA",
                                       "",
                                       "N\xc3\x9aM DIV",
                                       "",
                                       "PETSIS",
                                       "ALT DCHA",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "PAUSA",
                                       "",
                                       "INICIO",
                                       "FLECHA ARR",
                                       "RE P\xc3\x81G",
                                       "",
                                       "FLECHA IZDA",
                                       "",
                                       "FLECHA DCHA",
                                       "",
                                       "FIN",
                                       "FLECHA ABAJO",
                                       "AV P\xc3\x81G",
                                       "INSERT",
                                       "SUPR",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "",
                                       "WIN ID",
                                       "RT WIN",
                                       "APPS"};

char *TextInputKeyNamesDanish[222] = {"(TOM)",
                                      "ESC",
                                      "1",
                                      "2",
                                      "3",
                                      "4",
                                      "5",
                                      "6",
                                      "7",
                                      "8",
                                      "9",
                                      "0",
                                      "PLUS",
                                      "ACCENT",
                                      "TILBAGE",
                                      "TAB",
                                      "Q",
                                      "W",
                                      "E",
                                      "R",
                                      "T",
                                      "Y",
                                      "U",
                                      "I",
                                      "O",
                                      "P",
                                      "\xc3\x85",
                                      "TREMA",
                                      "ENTER",
                                      "V CTRL",
                                      "A",
                                      "S",
                                      "D",
                                      "F",
                                      "G",
                                      "H",
                                      "J",
                                      "K",
                                      "L",
                                      "\xc3\x86",
                                      "\xc3\x98",
                                      "PARAGRAF",
                                      "V SHIFT",
                                      "APOSTROF",
                                      "Z",
                                      "X",
                                      "C",
                                      "V",
                                      "B",
                                      "N",
                                      "M",
                                      "KOMMA",
                                      "PUNKTUM",
                                      "MINUS",
                                      "H SHIFT",
                                      "GANGE",
                                      "V ALT",
                                      "MELLEMRUMSTAST",
                                      "CAPSLOCK",
                                      "F1",
                                      "F2",
                                      "F3",
                                      "F4",
                                      "F5",
                                      "F6",
                                      "F7",
                                      "F8",
                                      "F9",
                                      "F10",
                                      "NUMLOCK",
                                      "SCROLL LOCK",
                                      "NUM 7",
                                      "NUM 8",
                                      "NUM 9",
                                      "NUM MINUS",
                                      "NUM 4",
                                      "NUM 5",
                                      "NUM 6",
                                      "NUM PLUS",
                                      "NUM 1",
                                      "NUM 2",
                                      "NUM 3",
                                      "NUM 0",
                                      "NUM KOMMA",
                                      "",
                                      "",
                                      "{",
                                      "F11",
                                      "F12",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "F13",
                                      "F14",
                                      "F15",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "KANA",
                                      "",
                                      "",
                                      "ABNT_C1",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "CONVERT",
                                      "",
                                      "NOCONVERT",
                                      "",
                                      "YEN",
                                      "ABNT_C2",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "NUM LIG MED",
                                      "",
                                      "",
                                      "PREVTRACK",
                                      "ANF\xc3\x98RSELSTEGN",
                                      "STORT \xc3\x86",
                                      "SP\xc3\x98RGSM\xc3\x85LSTEGN",
                                      "KANJI",
                                      "STOP",
                                      "AX",
                                      "UDEN ANGIVELSE",
                                      "",
                                      "N\xc3\x86STESPOR",
                                      "",
                                      "",
                                      "NUM ENT",
                                      "HJR CTRL",
                                      "",
                                      "",
                                      "MUTE",
                                      "REGN",
                                      "PLAY",
                                      "",
                                      "MEDIASTOP",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "VOLNED",
                                      "",
                                      "VOLOP",
                                      "",
                                      "WEBHOME",
                                      "NUM KOMMA",
                                      "",
                                      "NUM DIV",
                                      "",
                                      "SYSRQ",
                                      "HJR ALT",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "PAUSE",
                                      "",
                                      "HOME",
                                      "PIL OP",
                                      "PG UP",
                                      "",
                                      "PIL VENSTRE",
                                      "",
                                      "PIL H\xc3\x98JRE",
                                      "",
                                      "END",
                                      "PIL NED",
                                      "PG DN",
                                      "INSERT",
                                      "DELETE",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "",
                                      "VN WIN",
                                      "HJR WIN",
                                      "APPS"};
char **g_unk0091f2b0 = TextInputKeyNamesDefault;
i32 PcInputSelectedPort = -1;
PC_INPUT_CONFIG PcStaticInputConfigs[23] = {
    {"USB Joystick     ",
     0x30e8f,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"XBOX 360 For Windows (Controller)",
     0x28e045e,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 10, 0, 1, 0, 5}},
     16,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 3, 3}, {2, 4, 4}}, {{0}, {2, 6, 6}, {0}, {2, 7, 7}}}},
     {{0}, {0}, {1, 4}, {1, 5}, {1, 3}, {1, 1}, {1}, {1, 2}, {1, 6}, {1, 8}, {1, 9}, {1, 7}, {1, 128}, {1, 129}, {1, 130}, {1, 131}}},
    {"Controller (Xbox 360 Wireless Receiver for Windows)",
     0x719045e,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 10, 0, 1, 0, 5}},
     16,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 3, 3}, {2, 4, 4}}, {{0}, {2, 6, 6}, {0}, {2, 7, 7}}}},
     {{0}, {0}, {1, 4}, {1, 5}, {1, 3}, {1, 1}, {1}, {1, 2}, {1, 6}, {1, 8}, {1, 9}, {1, 7}, {1, 128}, {1, 129}, {1, 130}, {1, 131}}},
    {"PS Vibration Feedback Converter ",
     0x50c12,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 11},
      {1, 9},
      {1, 10},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Rockfire PSX\\USB Bridge",
     0x20500583,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 1},
      {1},
      {1, 2},
      {1, 10},
      {1, 8},
      {1, 9},
      {1, 11},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Logic3 12 button vibration",
     0x31207b5,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 1},
      {1, 3},
      {1, 2},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Interact Gaming Device",
     0x262a05fd,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 10, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}}},
     {{1, 8},
      {1, 9},
      {1, 6},
      {1, 7},
      {1, 1},
      {1, 4},
      {1, 3},
      {1},
      {1, 10},
      {1, 2},
      {1, 5},
      {1, 11},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"KeyboardMouse1",
     1,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 255}},
     0,
     5,
     0,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"KeyboardMouse2",
     2,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 255}},
     0,
     5,
     0,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"Keyboard1",
     3,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 255}},
     0,
     5,
     1,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"Keyboard2",
     4,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 255}},
     0,
     5,
     1,
     {0},
     {{{{10, 30, 32}, {10, 17, 31}, {10, 203, 205}, {10, 208, 200}}}},
     {{7, 16},
      {7, 73},
      {7, 2},
      {7, 55},
      {4, 2},
      {4, 1},
      {4},
      {7, 82},
      {7, 59},
      {7, 29},
      {7, 157},
      {7, 60},
      {7, 200},
      {7, 205},
      {7, 208},
      {7, 203}}},
    {"PLAYSTATION(R)3 Controller",
     0x268054c,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 2}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {0, 5, 5}, {0, 2, 2}}}},
     {{1, 8}, {1, 9}, {1, 10}, {1, 11}, {1, 12}, {1, 13}, {1, 14}, {1, 15}, {1}, {1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {1, 6}, {1, 7}}},
    {"Saitek P2900 Wireless Pad",
     0x40c06a3,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 14, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"4 axis 16 button joystick",
     0x6676666,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 16, 0, 0, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}}},
     {{1, 4}, {1, 5}, {1, 6}, {1, 7}, {1}, {1, 1}, {1, 2}, {1, 3}, {1, 8}, {1, 9}, {1, 10}, {1, 11}, {1, 12}, {1, 13}, {1, 14}, {1, 15}}},
    {"MP-8888 USB Joypad",
     0x88880925,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}}},
     {{1, 4},
      {1, 5},
      {1, 6},
      {1, 7},
      {1},
      {1, 1},
      {1, 2},
      {1, 3},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"2 in 1 DT",
     0xb320044f,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Logitech RumblePad 2 USB",
     0xc218046d,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     10,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Logitech Dual Action",
     0xc216046d,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     8,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 2, 2}, {2, 5, 5}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Dual Analog Rumble Pad",
     0x1100f30,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     16,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 1},
      {1, 3},
      {1, 2},
      {1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Thrustmaster vibrating gamepad",
     0xb312044f,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"4-Axis,12-Button with POV",
     0xa0090583,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"Saitek P2600 Rumble Force Pad",
     0x5f0d06a3,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     0,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 2, 2}}}},
     {{1, 6},
      {1, 7},
      {1, 4},
      {1, 5},
      {1, 3},
      {1, 2},
      {1, 1},
      {1},
      {1, 9},
      {1, 10},
      {1, 11},
      {1, 8},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}},
    {"T Mini",
     0xd001044f,
     {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 73, 68, 86, 73, 68, 12, 0, 1, 0, 4}},
     32,
     0,
     1,
     {0},
     {{{{2}, {2, 1, 1}, {2, 5, 5}, {2, 6, 6}}}},
     {{1, 5},
      {1, 7},
      {1, 4},
      {1, 6},
      {1, 3},
      {1, 2},
      {1},
      {1, 1},
      {1, 8},
      {1, 10},
      {1, 11},
      {1, 9},
      {1, 128},
      {1, 129},
      {1, 130},
      {1, 131}}}};
extern "C" {
    u8 TextInputKeyboardOverride[24] = {0, 0, 0, 0, 0, 0, 0, 0, 200, 205, 208, 203, 60, 1, 28, 59};
    char PcInputPovBits[8] = {1, 3, 2, 6, 4, 12, 8, 9};
    i8 TextInputAxisLabelIndex[16] = {14, 15, 16, 17, 0, 0, 18, 19, 20, 21, 0, 0, 28, 28, 29, 29};
    i8 TextInputButtonLabelIndex[11] = {24, 23, 25, 22, 26, 27, 33, 32, 30, 31};
}

/*2975970..29759ef*/
extern const GUID PcWbemClassId = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
extern const GUID PcWbemInterfaceId = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
// Uncompiled PC control-flow reconstruction. All indexed records require native initialized domains.
extern u8 PcMouseAxisModes[8];
extern "C" const char *PcKeyboardLayoutNames[256];
extern "C" char PcKeyboardLayoutText[512];

/* DIJOYSTATE2 (dinput.h): the joystick state whose axes ConfigureJoystickRanges gives a range, by offset. */
struct PC_DI_JOYSTATE2 {          // size 0x110
    LONG x;                       // 0x000
    LONG y;                       // 0x004
    LONG z;                       // 0x008
    LONG rx;                      // 0x00c
    LONG ry;                      // 0x010
    LONG rz;                      // 0x014
    LONG sliders[2];              // 0x018
    DWORD pov[4];                 // 0x020
    BYTE buttons[128];            // 0x030
    LONG velocity_x;              // 0x0b0
    LONG velocity_y;              // 0x0b4
    LONG velocity_z;              // 0x0b8
    LONG angular_velocity_x;      // 0x0bc
    LONG angular_velocity_y;      // 0x0c0
    LONG angular_velocity_z;      // 0x0c4
    LONG velocity_sliders[2];     // 0x0c8
    LONG acceleration_x;          // 0x0d0
    LONG acceleration_y;          // 0x0d4
    LONG acceleration_z;          // 0x0d8
    LONG angular_acceleration_x;  // 0x0dc
    LONG angular_acceleration_y;  // 0x0e0
    LONG angular_acceleration_z;  // 0x0e4
    LONG acceleration_sliders[2]; // 0x0e8
    LONG force_x;                 // 0x0f0
    LONG force_y;                 // 0x0f4
    LONG force_z;                 // 0x0f8
    LONG torque_x;                // 0x0fc
    LONG torque_y;                // 0x100
    LONG torque_z;                // 0x104
    LONG force_sliders[2];        // 0x108
};

/* DirectInput's C++ device interface, as far as ConfigureJoystickRanges calls it. */
struct PC_DI_DEVICE_INTERFACE {
    virtual HRESULT __stdcall QueryInterface(REFIID, void **) = 0;
    virtual ULONG __stdcall AddRef(void) = 0;
    virtual ULONG __stdcall Release(void) = 0;
    virtual HRESULT __stdcall GetCapabilities(PC_DI_CAPS *) = 0;
    virtual HRESULT __stdcall EnumObjects(void *, void *, DWORD) = 0;
    virtual HRESULT __stdcall GetProperty(REFGUID, PC_DI_PROPERTY_HEADER *) = 0;
    virtual HRESULT __stdcall SetProperty(REFGUID, const PC_DI_PROPERTY_HEADER *) = 0;
};

void Unk_00515460(void) {
}

void Unk_00515470(void) {
}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
static f32 PCInputFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" {
    static u8 g_nuKeyboardPages[0x200] = {0};
    i8 g_nuKeyboardPageIndex = 0;
    u8 PcMouseAxisModes[8] = {0};
}
extern u32 areaSuitBits;
void NuMemCpy(void *destination, const void *source, u32 count);
void NuPadSetConnected(int pad, char connected);

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

extern InputRemapClass *g_inputRemap;

struct Unk_00515570_s {
    u8 unk_00[0x408];
    u8 value; // 0x408
    u8 Get();
};

u8 Unk_00515570_s::Get() {
    return value;
}

struct Unk_00515580_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

i32 Unk_00515580_s::Get() {
    return value;
}

struct Unk_00515590_s {
    u8 unk_00[0x4e0a];
    u8 value; // 0x4e0a
    void Set(u8 v);
};

void Unk_00515590_s::Set(u8 v) {
    value = v;
}

struct Unk_005155a0_s {
    u8 unk_00[0x4e54];

    struct {
        u8 action_keys_active;
        u8 pad[0x17c - 1];
    } devices[14]; // 0x4e54

    void SetActionKeysActive(i32 port, u8 active);
};

// from lb1 legogame/unk_0051e910.cpp
void Unk_005155a0_s::SetActionKeysActive(i32 port, u8 active) {
    devices[port].action_keys_active = active;
}

struct Unk_005155c0_s {
    u8 unk_00[0x657c];
    i32 value; // 0x657c
    void Set(i32 v);
};

void Unk_005155c0_s::Set(i32 v) {
    value = v;
}

struct Unk_005155d0_s {
    u8 unk_00[0x657c];
    i32 value; // 0x657c
    i32 Get();
};

i32 Unk_005155d0_s::Get() {
    return value;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::KeyboardPortFor(i32 port, i32 index) {
    if (port >= 10 && port <= 13) {
        if (index != captured_port) {
            ++port;
        }
        if (index >= 0) {
            port += index * 2;
        }
    }
    return port;
}

extern VUFNT *g_unk009caae0;
VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);

void Unk_005156b0(VARIPTR *buffer, VARIPTR *end) {
    g_unk009caae0 = NuQFntDuplicate(system_qfont, 4, 0x16, buffer, end);
}

void TextInputSelectKeyNames(void) {
    switch (NuLanguageGet()) {
        case 5:
            TextInputKeyNames = TextInputKeyNamesFrench;
            break;
        case 4:
            TextInputKeyNames = TextInputKeyNamesGerman;
            break;
        case 7:
            TextInputKeyNames = TextInputKeyNamesItalian;
            break;
        case 6:
            TextInputKeyNames = TextInputKeyNamesSpanish;
            break;
        case 10:
            TextInputKeyNames = TextInputKeyNamesDanish;
            break;
        case 15:
            TextInputKeyNames = TextInputKeyNamesCzech;
            break;
        case 3:
            TextInputKeyNames = TextInputKeyNamesEnglish;
            break;
        default:
            TextInputKeyNames = TextInputKeyNamesDefault;
            break;
    }
}

struct Unk_005156e0_s {
    u8 unk_00[0x66d0];
    i32 value; // 0x66d0
    void Set();
};

void Unk_005156e0_s::Set() {
    value = 0;
}

struct ThresholdView {
    char pad0[0x656c];
    i32 axis_threshold;
    i32 motion_threshold;
    f32 ramp_seconds;
    void SetThresholds(f32 threshold, i32 motion, f32 ramp);
};

// from lb1 legogame/unk_0051e910.cpp
void ThresholdView::SetThresholds(f32 threshold, i32 motion, f32 ramp) {
    if (threshold >= 0.0f && threshold <= 1.0f) {
        axis_threshold = (i32)(threshold * 32767.0);
    }
    if (motion > 0) {
        motion_threshold = motion;
    }
    if (ramp >= 0.0f) {
        ramp_seconds = ramp;
    }
}

void PC_INPUT_RUNTIME::SetMouseAxisModes(u8 x_mode, u8 y_mode, u8 wheel_mode) {
    memset(PcMouseAxisModes, 0, sizeof(PcMouseAxisModes));
    PcMouseAxisModes[0] = x_mode;
    PcMouseAxisModes[1] = y_mode;
    PcMouseAxisModes[2] = wheel_mode;
}

extern "C" {
    static PC_INPUT_RUNTIME *nu_input_state = 0;
}

f32 Unk_InlineUser_00515540(i32 angle) {
    return NuCosApprox(angle);
}

extern "C" PC_INPUT_RUNTIME *PcInputGetRuntime(void) {
    return nu_input_state;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ClearResetPairs() {
    for (i32 port = 0; port < 14; ++port) {
        for (i32 action = 0; action < 32; ++action) {
            devices[port].reset_pairs[action].first = 0;
            devices[port].reset_pairs[action].second = 0;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::GetDeviceCounts(i32 port, i32 *buttons, i32 *axes, i32 *povs) {
    *buttons = devices[port].button_count;
    *axes = devices[port].axis_count;
    *povs = devices[port].pov_count;
}

i32 PC_INPUT_RUNTIME::FindConfigRecord(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            return index;
        }
    }
    return -1;
}

i32 PC_INPUT_RUNTIME::ConfigChecksumStep(i32 previous, i32 value) {
    if (previous & 0x80000000) {
        return (previous * 2 + 1) ^ value ^ 0x12345678;
    }
    return (previous * 2) ^ value ^ 0x12345678;
}

// from lb1 batman/unk_0051e8d0.cpp
i32 PC_INPUT_RUNTIME::HashAuxiliaryBindings() {
    i32 hash = 0;
    for (i32 bank = 0; bank < 4; ++bank) {
        if (NuPadGetPort(bank) < 0) {
            continue;
        }
        for (i32 action = 0; action < 32; ++action) {
            hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^ auxiliary_bindings[bank][action].value ^ 0x12345678;
            hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^ auxiliary_bindings[bank][action].kind ^ 0x12345678;
        }
    }
    return hash;
}

i32 PC_INPUT_RUNTIME::FindPrimaryConfig(PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < 64; ++index) {
        if (config->product_id == primary[index].product_id && config->key == primary[index].key) {
            return index;
        }
    }
    return -1;
}

void PC_INPUT_RUNTIME::PromoteConfig(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    i32 index = 0;
    for (; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            break;
        }
    }
    if (index == count) {
        index = count - 1;
    }
    if (index > 0) {
        PCByteCopy(records + 1, records, index * sizeof(*records));
    }
    PCByteCopy(records, config, sizeof(*records));
}

void PC_INPUT_RUNTIME::PromotePrimaryConfig(PC_INPUT_CONFIG *config) {
    PromoteConfig(primary, 64, config);
}

void PC_INPUT_RUNTIME::fun_006d3980(i32) {
}

struct Unk0051ccb0 {
    void FUN_00515a80(void *dest, const char *path);
    void FUN_0051ccb0();
};

// from lb1 legogame/unk_0051e910.cpp
void Unk0051ccb0::FUN_00515a80(void *dest, const char *path) {
    char name[0x400];
    int magic;
    int version = 0;
    if (PcWindowOptions.unknown_408 == 0) {
        NuStrCpy(name, path);
        NuStrCat(name, "Mappings.dat");
        memset(dest, 0, 0x2700);
        FILE *f = (FILE *)PcOpenPlatformFile(name, "", 0, "rb");
        if (f != NULL) {
            int size;
            fseek(f, 0, 2);
            size = ftell(f);
            fseek(f, 0, 0);
            fread(&magic, 4, 1, f);
            if (magic == 0x4d415056) {
                fread(&version, 4, 1, f);
                size -= 8;
            } else {
                fseek(f, 0, 0);
            }
            if (version == 0x12) {
                fread(dest, size, 1, f);
            }
            fclose(f);
        }
    }
}

void PC_INPUT_RUNTIME::InitConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    memset(primary, 0, sizeof(primary));
    ReadConfiguration(primary, directory);
}

void PC_INPUT_RUNTIME::fun_006d3b10(i32) {
}

void PC_INPUT_RUNTIME::SanitizeConfigName(const char *name, char *destination) {
    PCByteCopy(destination, name, 63);
    destination[63] = 0;
    char *out = destination;
    for (char *in = destination; *in; ++in) {
        char c = *in;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
            *out++ = c;
        }
    }
    *out = 0;
}

struct PcInputConfigWriter : PC_INPUT_RUNTIME {
    void WriteConfigData(const char *dir, PC_INPUT_CONFIG *m);
};

// from lb1 batman/unk_0051e8d0.cpp
void PcInputConfigWriter::WriteConfigData(const char *dir, PC_INPUT_CONFIG *m) {
    char name[0x40];
    char path[0x400];
    if (m->name[0] != 0) {
        FILE *f;
        SanitizeConfigName(m->name, name);
        sprintf(path, "%s%s_v%d.dat", dir, name, m->key);
        f = (FILE *)PcOpenPlatformFile(path, "", 0, "wb");
        if (f != 0) {
            fwrite(m, sizeof(*m), 1, f);
            fclose(f);
        }
    }
}

const char *PcInputBindingKindNames[14] = {"NOTSET",          "PADDIGITAL",      "PADANALOGUEPOS", "PADANALOGUENEG", "MOUSEDIGITAL",
                                           "MOUSEMOVEPOS",    "MOUSEMOVENEG",    "KEYDIGITAL",     "KEYDIGITALPOS",  "KEYDIGITALNEG",
                                           "KEYANALOGUEPAIR", "PADANALOGUEPAIR", "FORCEDMOUSEX",   "FORCEDMOUSEY"};

void PC_INPUT_RUNTIME::FormatConfigText(char *destination, PC_INPUT_CONFIG *config) {
    char text[256];
    char part[256];
    char character[2];
    sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id, config->guid_data2, config->guid_data3);
    for (i32 i = 0; i < 8; ++i) {
        i32 c = config->guid_data4[i];
        if (c < 32) {
            sprintf(part, "%d", c);
            strcat(text, part);
        } else {
            character[0] = (char)c;
            character[1] = 0;
            sprintf(part, "'%s'", character);
            strcat(text, part);
        }
        if (i < 7) {
            strcat(text, ",");
        } else {
            strcat(text, "}, //Guid stuff\n");
        }
    }
    NuStrCpy(destination, text);
    sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n", config->button_count, config->pov_count, config->axis_count,
            config->deadzone, config->alternate_deadzone, config->key);
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]], config->axes[i][1], config->axes[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue thumb sticks\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axis_bindings[i][0]], config->axis_bindings[i][1],
                config->axis_bindings[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue shoulder buttons\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//l2,r2,l1,r1\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 4; i < 8; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//rup,rright,rdown,rleft\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 8; i < 12; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//select,l3,r3,start\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 12; i < 16; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//lup,lright,ldown,lleft\n");
    NuStrCat(destination, text);
}

// from lb1 batman/unk_0051e8d0.cpp
void PC_INPUT_RUNTIME::ExportConfig(i32 port, PC_INPUT_CONFIG *config, i32 auxiliary, i32 bank, i32 key) {
    PC_INPUT_BINDING *bindings = auxiliary ? auxiliary_bindings[bank] : devices[port].bindings;
    for (i32 i = 0; i < 8; ++i) {
        config->axes[i][0] = 0;
        config->axes[i][1] = 255;
        config->axes[i][2] = 255;
    }
    for (i32 i = 0; i < 16; ++i) {
        config->buttons[i][0] = 0;
        config->buttons[i][1] = 0;
    }
    for (i32 action = 0; action < shutdown_state; ++action) {
        i32 active = commands[action].active;
        i32 axis = commands[action].axis;
        i32 button = commands[action].button;
        i32 kind = bindings[action].kind;
        if (!kind) {
            continue;
        }
        if (axis >= 0) {
            if (kind == 12 || kind == 13) {
                config->axes[axis][0] = (u8)kind;
                u8 value = (u8)bindings[action].value;
                config->axes[axis][1] = value;
                config->axes[axis][2] = value;
                goto next;
            }
            if (kind == PC_BINDING_JOYSTICK_AXIS || kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
                config->axes[axis][1] = (u8)bindings[action].value;
                config->axes[axis][2] = (u8)bindings[action].value;
                if (active == 3) {
                    config->axes[axis][0] = kind == PC_BINDING_JOYSTICK_AXIS ? 2 : 3;
                } else if ((active == 2 && kind == PC_BINDING_JOYSTICK_AXIS) ||
                           (active == 1 && kind == PC_BINDING_JOYSTICK_AXIS_REVERSED)) {
                    config->axes[axis][0] = 2;
                } else {
                    config->axes[axis][0] = 3;
                }
                goto next;
            }
            if (kind == PC_BINDING_MOUSE_AXIS || kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
                config->axes[axis][1] = (u8)bindings[action].value;
                config->axes[axis][2] = (u8)bindings[action].value;
                if (active == 3) {
                    config->axes[axis][0] = kind == PC_BINDING_MOUSE_AXIS ? 5 : 6;
                } else if ((active == 2 && kind == PC_BINDING_MOUSE_AXIS) || (active == 1 && kind == PC_BINDING_MOUSE_AXIS_REVERSED)) {
                    config->axes[axis][0] = 5;
                } else {
                    config->axes[axis][0] = 6;
                }
                goto next;
            }
            if (kind == PC_BINDING_JOYSTICK_BUTTON) {
                config->axes[axis][0] = 11;
                if (active == 2 || active == 3) {
                    config->axes[axis][2] = (u8)bindings[action].value;
                    goto next;
                }
                config->axes[axis][1] = (u8)bindings[action].value;
                goto next;
            }
            if (kind == PC_BINDING_KEY) {
                config->axes[axis][0] = 10;
                if (active == 2 || active == 3) {
                    config->axes[axis][2] = (u8)bindings[action].value;
                } else {
                    config->axes[axis][1] = (u8)bindings[action].value;
                }
            }
        }

    next:
        if (button >= 0 && (kind == PC_BINDING_JOYSTICK_AXIS || kind == PC_BINDING_JOYSTICK_AXIS_REVERSED ||
                            kind == PC_BINDING_JOYSTICK_BUTTON || kind == PC_BINDING_KEY || kind == 4 || kind == PC_BINDING_MOUSE_AXIS ||
                            kind == PC_BINDING_MOUSE_AXIS_REVERSED || kind == 12 || kind == 13)) {
            config->buttons[button][0] = (u8)kind;
            config->buttons[button][1] = (u8)bindings[action].value;
        }
    }
    for (i32 i = 0; i < 8; ++i) {
        if (config->axes[i][1] == 255 || config->axes[i][2] == 255) {
            config->axes[i][0] = 0;
            config->axes[i][2] = 0;
            config->axes[i][1] = 0;
        }
    }
    memset(config->name, 0, sizeof(config->name));
    NuMemCpy(config->name, devices[port].name, NuStrLen(devices[port].name));
    config->product_id = devices[port].product.Data1;
    config->guid_data2 = devices[port].product.Data2;
    config->guid_data3 = devices[port].product.Data3;
    for (i32 i = 0; i < 8; ++i) {
        config->guid_data4[i] = devices[port].product.Data4[i];
    }
    config->button_count = devices[port].button_count;
    config->pov_count = devices[port].pov_count;
    config->axis_count = devices[port].axis_count;
    u16 deadzone = devices[port].deadzone;
    i16 saved_key = (i16)key;
    config->deadzone = deadzone;
    config->alternate_deadzone = devices[port].alternate_deadzone;
    config->key = saved_key;
}

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindConfig(u8 mask, i32 port, i32 key) {
    if (port < 0) {
        return NULL;
    }
    if (mask & 4) {
        for (i32 i = 0; i < 64; ++i) {
            if (secondary[i].product_id == devices[port].product.Data1 && (key < 0 || secondary[i].key == key)) {
                return &secondary[i];
            }
        }
    }
    if (mask & 2) {
        for (i32 i = 0; i < 64; ++i) {
            if (primary[i].product_id == devices[port].product.Data1 && (key < 0 || primary[i].key == key)) {
                return &primary[i];
            }
        }
    }
    if (mask & 1) {
        for (u32 i = 0; i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]); ++i) {
            if (PcStaticInputConfigs[i].product_id == devices[port].product.Data1 && (key < 0 || PcStaticInputConfigs[i].key == key)) {
                return &PcStaticInputConfigs[i];
            }
        }
    }
    return NULL;
}

// from lb1 legogame/unk_0051e910.cpp
PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindConfigByName(u8 mask, const char *name) {
    if (mask & 4) {
        for (i32 i = 0; i < 64; ++i) {
            if (NuStrICmp(secondary[i].name, name) == 0) {
                return &secondary[i];
            }
        }
    }
    if (mask & 2) {
        for (i32 i = 0; i < 64; ++i) {
            if (NuStrICmp(primary[i].name, name) == 0) {
                return &primary[i];
            }
        }
    }
    if (mask & 1) {
        for (u32 i = 0; i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]); ++i) {
            if (NuStrICmp(PcStaticInputConfigs[i].name, name) == 0) {
                return &PcStaticInputConfigs[i];
            }
        }
    }
    return NULL;
}

struct Unk_00516780_s {
    u8 unk_00[0x6578];
    i32 value; // 0x6578
    void Set(i32 v);
};

void Unk_00516780_s::Set(i32 v) {
    value = v;
}

extern "C" i32 g_unk009cb360;

static inline i32 PortIsKeyboard(i32 port) {
    if (port < 10) {
        return 0;
    }
    if (port >= 14) {
        return 0;
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
    if (PortIsKeyboard(auxiliary_ports[bank])) {
        if (kind == 7) {
            const char *key = blocked_keys;
            i32 blocked;
            while ((blocked = *key++) != 0) {
                if (value == blocked) {
                    return 0;
                }
            }
        }
        for (i32 other = 0; other < bank_count; ++other) {
            i32 port = auxiliary_ports[other];
            if (other != bank && port != -1 && port >= 10 && port <= 13) {
                PC_INPUT_BINDING *bindings = auxiliary_bindings[other];
                if (PcInputActionOrder[0] >= 0) {
                    i8 *order = PcInputActionOrder;
                    i32 action;
                    while ((action = *order++) >= 0) {
                        if (value == bindings[action].value && kind == bindings[action].kind) {
                            return 0;
                        }
                    }
                } else {
                    for (i32 action = 0; action < 32; ++action) {
                        if (value == bindings[action].value && kind == bindings[action].kind) {
                            return 0;
                        }
                    }
                }
            }
        }
        return 1;
    }
    return 1;
}

i32 PC_INPUT_RUNTIME::ResolveAuxiliaryConflicts(i32 auxiliary_index, i32 bank_count) {
    i32 changed = 0;
    if (PortIsKeyboard(auxiliary_ports[auxiliary_index])) {
        PC_INPUT_BINDING *bindings = auxiliary_bindings[auxiliary_index];
        for (i32 bank = 0; bank < bank_count; ++bank) {
            if (bank == auxiliary_index || !PortIsKeyboard(auxiliary_ports[bank])) {
                continue;
            }
            PC_INPUT_BINDING *others = auxiliary_bindings[bank];
            if (PcInputActionOrder[0] >= 0) {
                i32 action;
                const i8 *order = PcInputActionOrder;
                while ((action = *order++) >= 0) {
                    if (bindings[action].kind == 0) {
                        continue;
                    }
                    i32 other;
                    const i8 *other_order = PcInputActionOrder;
                    while ((other = *other_order++) >= 0) {
                        if (bindings[other].kind != 0 && bindings[action].value == others[other].value &&
                            bindings[action].kind == others[other].kind) {
                            bindings[action].value = 0;
                            bindings[action].kind = 0;
                            changed = 1;
                            break;
                        }
                    }
                }
            } else {
                for (i32 action = 0; action < 32; ++action) {
                    if (bindings[action].kind == 0) {
                        continue;
                    }
                    for (i32 other = 0; other < 32; ++other) {
                        if (bindings[other].kind != 0 && bindings[action].value == others[other].value &&
                            bindings[action].kind == others[other].kind) {
                            bindings[action].value = 0;
                            bindings[action].kind = 0;
                            changed = 1;
                            break;
                        }
                    }
                }
            }
        }
        return changed;
    }
    return 0;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ClearOtherBankConflicts(i32 bank, i32 bank_count) {
    if (!PortIsKeyboard(auxiliary_ports[bank])) {
        return;
    }
    PC_INPUT_BINDING *source = auxiliary_bindings[bank];
    for (i32 other = 0; other < bank_count; ++other) {
        if (other != bank && PortIsKeyboard(auxiliary_ports[other])) {
            PC_INPUT_BINDING *target = auxiliary_bindings[other];
            for (i32 action = 0; action < 32; ++action) {
                if (source[action].value == target[action].value && source[action].kind == target[action].kind) {
                    target[action].value = 0;
                    target[action].kind = 0;
                }
            }
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port) {
    PC_INPUT_BINDING *bindings;
    if (auxiliary) {
        auxiliary_ports[auxiliary_port] = port;
        bindings = auxiliary_bindings[auxiliary_port];
    } else {
        bindings = devices[port].bindings;
    }
    devices[port].config_present = config != NULL;
    devices[port].config_dirty = 0;
    for (i32 i = 0; i < 32; ++i) {
        bindings[i].kind = PC_BINDING_NONE;
        bindings[i].value = 0;
    }
    if (config != NULL) {
        devices[port].config_installed = 1;
        if (!auxiliary) {
            devices[port].deadzone = config->deadzone;
            devices[port].alternate_deadzone = config->alternate_deadzone;
        }
        PC_INPUT_BINDING *binding = bindings;
        for (i32 i = 0; i < 32; ++i, ++binding) {
            if (commands[i].active) {
                i32 axis = commands[i].axis;
                i32 button = commands[i].button;
                if (axis >= 0) {
                    i32 kind = config->axes[axis][0];
                    i32 primary = config->axes[axis][1];
                    i32 secondary = config->axes[axis][2];
                    switch (kind) {
                        case 10:
                            binding->kind = PC_BINDING_KEY;
                            if (commands[i].active == 2) {
                                binding->value = secondary;
                            } else {
                                binding->value = primary;
                            }
                            break;
                        case 11:
                            binding->kind = PC_BINDING_JOYSTICK_BUTTON;
                            if (commands[i].active == 2) {
                                binding->value = secondary;
                            } else {
                                binding->value = primary;
                            }
                            break;
                        case PC_BINDING_JOYSTICK_AXIS:
                        case PC_BINDING_JOYSTICK_AXIS_REVERSED:
                        case PC_BINDING_MOUSE_AXIS:
                        case PC_BINDING_MOUSE_AXIS_REVERSED:
                        case 12:
                        case 13:
                            binding->kind = kind;
                            binding->value = secondary;
                            break;
                    }
                }
                if ((u32)button <= 15 && binding->kind == PC_BINDING_NONE) {
                    i32 kind = config->buttons[button][0];
                    i32 value = config->buttons[button][1];
                    switch (kind) {
                        case PC_BINDING_JOYSTICK_BUTTON:
                        case PC_BINDING_JOYSTICK_AXIS:
                        case PC_BINDING_JOYSTICK_AXIS_REVERSED:
                            binding->value = value;
                            binding->kind = kind;
                            break;
                        case PC_BINDING_MOUSE_BUTTON:
                        case PC_BINDING_MOUSE_AXIS:
                        case PC_BINDING_MOUSE_AXIS_REVERSED:
                        case PC_BINDING_KEY:
                            binding->value = value;
                            binding->kind = kind;
                            break;
                    }
                }
            }
        }
    }
}

i32 PC_INPUT_RUNTIME::fun_006d4790(i32) {
    return 0;
}

void PC_INPUT_RUNTIME::InitXInputCaps(const PC_XINPUT_CAPABILITIES *caps, PC_INPUT_DEVICE *record) {
    record->pov_count = 0;
    record->button_count = 0;
    record->axis_count = 5;
    if (record->product.Data1 == 0x028e045e || record->product.Data1 == 0x0719045e) {
        record->button_count = 10;
        record->pov_count = 1;
        record->left_trigger = 0xffff;
        record->right_trigger = 0xffff;
    } else {
        record->left_trigger = caps->motor_left;
        record->right_trigger = caps->motor_right;
        for (i32 bit = 0; bit < 32; ++bit) {
            if (caps->gamepad.buttons & (1 << bit)) {
                ++record->button_count;
            }
        }
        if ((caps->gamepad.buttons & 15) == 15) {
            record->button_count -= 4;
            record->pov_count = 1;
        }
    }
}

// Native input_runtime.cpp member.
void PC_INPUT_RUNTIME::NormalizeAxisPair(i16 *x, i16 *y) {
    f32 vx = (f32)*x;
    f32 vy = (f32)*y;
    f32 ax = PCInputFabs(vx);
    f32 ay = PCInputFabs(vy);
    f32 square = ax * ax + ay * ay;
    f32 magnitude = NuFsqrt(square);
    f32 ratio;
    if (ay > ax) {
        ratio = (f32)(32767.0 / ay);
    } else if (ax != 0.0f) {
        ratio = (f32)(32767.0 / ax);
    } else {
        ratio = 1.0f;
    }
    f32 scale = ratio * magnitude;
    ratio = (f32)(scale * 0.000030517578125);
    vx = ratio * vx;
    vy = ratio * vy;
    if (vx < -32767.0) {
        vx = -32767.0f;
    }
    if (vx > 32767.0) {
        vx = 32767.0f;
    }
    if (vy < -32767.0) {
        vy = -32767.0f;
    }
    if (vy > 32767.0) {
        vy = 32767.0f;
    }
    *x = (i16)(i32)vx;
    *y = (i16)(i32)vy;
}

struct PC_DI_JOYSTICK_STATE { // size 0x110
    i32 axes[8];              // 0x00
    i32 pov[4];               // 0x20
    u8 buttons[128];          // 0x30
    i32 extended_axes[24];    // 0xb0
};

// from lb1 batman/unk_0051e8d0.cpp
i32 PC_INPUT_RUNTIME::SampleDevice(i32 port, PC_INPUT_RAW_SAMPLE *sample) {
    memset(sample->axes, 0, sizeof(sample->axes));
    memset(sample->buttons, 0, sizeof(sample->buttons));
    if (port < 0) {
        return 0;
    }
    if (port < 4) {
        if (devices[port].kind != PC_INPUT_DEVICE_XINPUT) {
            return 0;
        }
        PC_XINPUT_STATE state;
        if (XInputGetState(port, (XINPUT_STATE *)&state) != 0) {
            return 0;
        }
        if (!devices[port].capabilities_valid) {
            PC_XINPUT_CAPABILITIES caps;
            devices[port].capabilities_valid = XInputGetCapabilities(port, 1, (XINPUT_CAPABILITIES *)&caps) == 0;
            if (devices[port].capabilities_valid) {
                InitXInputCaps(&caps, &devices[port]);
            }
        }
        sample->buttons[7] = (state.gamepad.buttons & 0x10) != 0;
        sample->buttons[6] = (state.gamepad.buttons & 0x20) != 0;
        sample->buttons[128] = (u8)(state.gamepad.buttons & 1);
        sample->buttons[130] = (state.gamepad.buttons & 0x2) != 0;
        sample->buttons[131] = (state.gamepad.buttons & 0x4) != 0;
        sample->buttons[129] = (state.gamepad.buttons & 0x8) != 0;
        sample->buttons[3] = (state.gamepad.buttons & 0x8000) != 0;
        sample->buttons[1] = (state.gamepad.buttons & 0x2000) != 0;
        sample->buttons[0] = (state.gamepad.buttons & 0x1000) != 0;
        sample->buttons[2] = (state.gamepad.buttons & 0x4000) != 0;
        sample->buttons[4] = (state.gamepad.buttons & 0x100) != 0;
        sample->buttons[5] = (state.gamepad.buttons & 0x200) != 0;
        sample->buttons[8] = (state.gamepad.buttons & 0x40) != 0;
        sample->buttons[9] = (state.gamepad.buttons & 0x80) != 0;
        sample->axes[0] = state.gamepad.thumb_lx;
        if (state.gamepad.thumb_ly == -32768) {
            state.gamepad.thumb_ly = -32767;
        }
        sample->axes[1] = (i16)-state.gamepad.thumb_ly;
        sample->axes[3] = state.gamepad.thumb_rx;
        if (state.gamepad.thumb_ry == -32768) {
            state.gamepad.thumb_ry = -32767;
        }
        sample->axes[4] = (i16)-state.gamepad.thumb_ry;
        sample->axes[6] = (i16)((u16)state.gamepad.left_trigger << 7);
        sample->axes[7] = (i16)((u16)state.gamepad.right_trigger << 7);
        NormalizeAxisPair(&sample->axes[0], &sample->axes[1]);
        NormalizeAxisPair(&sample->axes[3], &sample->axes[4]);
    } else if ((u32)(port - 10) <= 3) {
        return nu_keyboard_owner.poll_status;
    } else {
        NuKeyboardDevice *device = devices[port].device;
        if (device == NULL) {
            return 0;
        }
        if (device->Poll() < 0) {
            device->Acquire();
            return 0;
        }
        PC_DI_JOYSTICK_STATE state;
        if (device->GetDeviceState(0x110, &state) != 0) {
            return 0;
        }
        sample->axes[0] = state.axes[0];
        sample->axes[1] = state.axes[1];
        sample->axes[2] = state.axes[2];
        sample->axes[3] = state.axes[3];
        sample->axes[4] = state.axes[4];
        sample->axes[5] = state.axes[5];
        sample->axes[6] = state.axes[6];
        sample->axes[7] = state.axes[7];
        sample->axes[8] = state.extended_axes[0];
        sample->axes[9] = state.extended_axes[1];
        sample->axes[10] = state.extended_axes[2];
        sample->axes[11] = state.extended_axes[3];
        sample->axes[12] = state.extended_axes[4];
        sample->axes[13] = state.extended_axes[5];
        sample->axes[14] = state.extended_axes[6];
        sample->axes[15] = state.extended_axes[7];
        sample->axes[16] = state.extended_axes[8];
        sample->axes[17] = state.extended_axes[9];
        sample->axes[18] = state.extended_axes[10];
        sample->axes[19] = state.extended_axes[11];
        sample->axes[20] = state.extended_axes[12];
        sample->axes[21] = state.extended_axes[13];
        sample->axes[22] = state.extended_axes[14];
        sample->axes[23] = state.extended_axes[15];
        sample->axes[24] = state.extended_axes[16];
        sample->axes[25] = state.extended_axes[17];
        sample->axes[26] = state.extended_axes[18];
        sample->axes[27] = state.extended_axes[19];
        sample->axes[28] = state.extended_axes[20];
        sample->axes[29] = state.extended_axes[21];
        sample->axes[30] = state.extended_axes[22];
        sample->axes[31] = state.extended_axes[23];
        NuMemCpy(sample->buttons, state.buttons, devices[port].button_count);
        if (state.pov[0] >= 0) {
            i32 direction = state.pov[0] / 4500;
            sample->buttons[128] = PcInputPovBits[direction] & 1;
            sample->buttons[129] = (PcInputPovBits[direction] & 2) != 0;
            sample->buttons[130] = (PcInputPovBits[direction] & 4) != 0;
            sample->buttons[131] = (PcInputPovBits[direction] & 8) != 0;
        } else {
            sample->buttons[131] = 0;
            sample->buttons[130] = 0;
            sample->buttons[129] = 0;
            sample->buttons[128] = 0;
        }
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::TranslateBindings(i32 port, PC_INPUT_SAMPLE *out, i32 valid, PC_INPUT_RAW_SAMPLE *raw, PC_INPUT_MOUSE_RUNTIME *motion,
                                        u8 **keys) {
    u8 *key_state = *keys;
    u32 buttons = 0;
    i32 step;
    if (ramp_seconds == 0.0f) {
        step = 32768;
    } else {
        step = (i32)(NuTimeGetFrameTime() * (32768.0 / ramp_seconds));
        if (step == 0) {
            step = 1;
        }
    }
    i32 device = port;
    if (device >= 10 && device < 14 && keyboard_ui_override) {
        step = 32768;
    }
    i16 sums[8];
    memset(sums, 0, sizeof(sums));
    for (i32 n = 0; n < shutdown_state; ++n) {
        PC_INPUT_BINDING *binding = &devices[port].bindings[n];
        PC_INPUT_COMMAND *command = &commands[n];
        i16 *retained = (i16 *)&devices[port].reset_pairs[n].first;
        i32 index = binding->value;
        u8 digital = 1;
        u8 pressed = 0;
        if (index >= 0) {
            i32 value;
            switch (binding->kind) {
                case PC_BINDING_MOUSE_BUTTON:
                    pressed = motion->buttons[index];
                    break;
                case PC_BINDING_MOUSE_AXIS:
                case PC_BINDING_MOUSE_AXIS_REVERSED:
                    if (valid) {
                        if (PcMouseAxisModes[index] == 0) {
                            value = (i32)motion->delta[index];
                            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
                                value = -value;
                            }
                            pressed = value > 0;
                            value *= 8;
                            if (value > 32767) {
                                value = 32767;
                            }
                            if (value < -32767) {
                                value = -32767;
                            }
                        } else {
                            if (PcMouseAxisModes[index] == 2) {
                                if (motion->accumulated[index] > 256.0f) {
                                    motion->accumulated[index] = 256.0f;
                                }
                                if (motion->accumulated[index] < -256.0f) {
                                    motion->accumulated[index] = -256.0f;
                                }
                                i32 moved = (i32)motion->delta[index];
                                if (abs(moved) < 5) {
                                    PcMouseAxisIdle[index] += NuTimeGetFrameTime();
                                } else {
                                    PcMouseAxisIdle[index] = 0.0f;
                                }
                                if (PcMouseAxisIdle[index] > 0.5f) {
                                    f32 accumulated = motion->accumulated[index];
                                    if (accumulated != 0.0f) {
                                        if (accumulated > 0.0f && accumulated < 128.0f) {
                                            accumulated -= 1.0f;
                                        } else if (accumulated < 0.0f && accumulated > -128.0f) {
                                            accumulated += 1.0f;
                                        } else {
                                            accumulated = (f32)(accumulated - accumulated * 0.0078125);
                                        }
                                        motion->accumulated[index] = accumulated;
                                    }
                                }
                            }
                            value = (i32)motion->accumulated[index];
                            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
                                value = -value;
                            }
                            if (value >= 32) {
                                value = ((value - 31) * 32512) / 96;
                            } else if (value < -32) {
                                value = ((value + 32) * 32512) / 96;
                            } else {
                                value = 0;
                            }
                            if (value > 32767) {
                                value = 32767;
                            }
                            if (value < -32767) {
                                value = -32767;
                            }
                        }
                        if (command->active == 2 || command->active == 3) {
                            *retained = (i16)(value > 0 ? value : 0);
                        } else {
                            *retained = (i16)(value < 0 ? value : 0);
                        }
                        digital = 0;
                    }
                    break;
                case PC_BINDING_KEY:
                    if (!suppress_key_1 || index != 1) {
                        pressed = key_state[index];
                    }
                    break;
                case PC_BINDING_JOYSTICK_BUTTON:
                    if (valid) {
                        pressed = raw->buttons[index];
                    }
                    break;
                case PC_BINDING_JOYSTICK_AXIS:
                case PC_BINDING_JOYSTICK_AXIS_REVERSED:
                    if (valid) {
                        value = raw->axes[index];
                        if (binding->kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
                            value = -value;
                        }
                        if (value > 32767) {
                            value = 32767;
                        }
                        if (command->active == 2 || command->active == 3) {
                            *retained = (i16)(value > 0 ? value : 0);
                        } else {
                            *retained = (i16)(value < 0 ? value : 0);
                        }
                        i32 magnitude = abs(*retained);
                        pressed = magnitude > axis_threshold;
                        digital = 0;
                    }
                    break;
            }
            i8 button = command->button;
            if (button >= 0) {
                if (pressed) {
                    buttons |= 1u << button;
                } else if (!digital) {
                    if (*retained > axis_threshold) {
                        buttons |= 1u << button;
                    }
                    if (*retained < -axis_threshold) {
                        buttons |= 1u << button;
                    }
                }
            }
        }
        if (command->axis >= 0) {
            if (digital) {
                i32 value;
                if (pressed) {
                    if (command->active == 2 || command->active == 3) {
                        value = *retained + step;
                        if (value > 32767) {
                            value = 32767;
                        }
                    } else {
                        value = *retained - step;
                        if (value < -32768) {
                            value = -32768;
                        }
                    }
                } else {
                    value = *retained;
                    if (value < 0) {
                        value += step;
                        if (value > 0) {
                            value = 0;
                        }
                    } else {
                        value -= step;
                        if (value < 0) {
                            value = 0;
                        }
                    }
                }
                *retained = (i16)value;
            }
            sums[command->axis] = (i16)((u16)sums[command->axis] + (u16)*retained);
        }
    }
    out->analog[0] = (u8)((sums[0] + 32768) >> 8);
    out->analog[1] = (u8)((sums[1] + 32768) >> 8);
    out->analog[2] = (u8)((sums[2] + 32768) >> 8);
    out->analog[3] = (u8)((sums[3] + 32768) >> 8);
    out->analog[4] = (u8)(sums[4] >> 7);
    out->analog[5] = (u8)(sums[5] >> 7);
    out->analog[6] = (u8)(sums[6] >> 7);
    out->analog[7] = (u8)(sums[7] >> 7);
    out->buttons = buttons;
    return 1;
}

struct Unk_005178e0_s {
    u8 unk_00[0x6580];
    i32 value; // 0x6580
    u8 unk_6584[0x83];
    u8 active; // 0x6607
    void Reset();
};

void Unk_005178e0_s::Reset() {
    active = 1;
    value = -1;
}

struct PC_INPUT_CMD {
    i8 active;
    i8 axis;
    i8 button;
    i8 pad3;
    u16 value;
};

struct PC_INPUT_RUNTIME_CMDVIEW {
    char pad0[0x66d0];
    i32 record_count;
    char pad1[0x67f0 - 0x67e8];
    PC_INPUT_CMD commands[32];
    i32 FindButtonCommand(i32 button);
    i32 FindAxisCommand(i32 axis, i32 active);
    i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
    i32 FindCommand(i32 active, i32 code);
    void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
};

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindButtonCommand(i32 button) {
    for (i32 index = 0; index < record_count; ++index) {
        if (commands[index].active == 3 && commands[index].button == button) {
            return index;
        }
    }
    return -1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindAxisCommand(i32 axis, i32 active) {
    for (i32 index = 0; index < record_count; ++index) {
        if (commands[index].active == active && commands[index].axis == axis) {
            return index;
        }
    }
    return -1;
}

struct Unk00517990View {
    void CopyCapture(i32 idx, i32 flag, i32 slot);
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
void Unk00517990View::CopyCapture(i32 idx, i32 flag, i32 slot) {
    char *base = (char *)this;
    if (idx >= 0) {
        if (flag != 0) {
            *(i32 *)(base + slot * 4 + 0x655c) = idx;
            PCByteCopy(base + slot * 0x80 + 0x635c, base + idx * 0x17c + 0x4e9a, 0x80);
        } else {
            PCByteCopy(base + idx * 0x17c + 0x4e9a, base + slot * 0x80 + 0x635c, 0x80);
        }
    }
}

extern "C" {
    const char *PcKeyboardLayoutNames[256] = {0};
    char PcKeyboardLayoutText[512] = {0};
}

void PC_INPUT_RUNTIME::BuildKeyboardLayoutNames(u32 layout_id) {
    char *text = PcKeyboardLayoutText;
    char name[16];
    sprintf(name, "%08.8i32x", layout_id);
    HKL layout = LoadKeyboardLayoutA(name, 1);
    for (i32 key = 0; key < 255; ++key) {
        PcKeyboardLayoutNames[key] = "?";
        u32 character = MapVirtualKeyExA(key, 3, layout);
        if (character >= 0x20 && character <= 0x5a) {
            PcKeyboardLayoutNames[key] = text;
            text[0] = character;
            text[1] = 0;
            text += 2;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::SetKeyboardUiOverride(i32 value) {
    if (value != keyboard_ui_override) {
        g_unk009cb360 = 6;
    }
    keyboard_ui_override = value;
}

extern "C" void fun_006d3b20(void) {
}

extern "C" void fun_006d4d60(void) {
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ResetInputRecords() {
    for (i32 i = 0; i < 32; i++) {
        commands[i].active = 0;
        commands[i].button = -1;
        commands[i].axis = -1;
        commands[i].value = 0;
    }
    shutdown_state = 0;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ClearMouseAccumulation() {
    mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = 0.0f;
}

extern "C" void PcInput_SetStringUCGfxRemapFn(void (*callback)(i32, char *)) {
    TextInputNameCallback = callback;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::IsActionBound(i32 port, i32 action, i32 auxiliary, i32 bank) {
    if (auxiliary) {
        return auxiliary_bindings[bank][action].kind != 0;
    }
    return devices[port].bindings[action].kind != 0;
}

extern "C" {
    i8 PcInputActionOrder[20] = {0};
}

struct Unk_00517b80_s {
    u8 unk_00[0x6358];
    i32 value; // 0x6358
    void Set(i32 v);
};

void Unk_00517b80_s::Set(i32 v) {
    value = v;
}

// from lb1 batman/unk_0051e8d0.cpp
i32 InputRemapClass::MakeCtrlStringEx(i32 device, i32 button, char *destination, i32 custom, i32 custom_index, i32 use_callback,
                                      i32 alternate_labels, char *delimiters) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)this;
    i32 open = 0;
    i32 close = 0;
    char name[16];
    if (button >= 256) {
        if (TextInputNameCallback != NULL) {
            TextInputNameCallback(button, destination);
        } else {
            NuStrCpy(destination, "GFX?");
        }
        return 1;
    }
    TEXT_INPUT_LABELS *labels = alternate_labels == 0 ? TextInputAlternateLabels : TextInputDefaultLabels;
    i32 simple = device < 4;
    if (delimiters != NULL && delimiters[0] != 0 && delimiters[1] != 0) {
        open = delimiters[0];
        close = delimiters[1];
        if (open != 0) {
            *destination++ = (char)open;
        }
    }
    i32 type;
    i32 value;
    if (custom != 0) {
        type = runtime->auxiliary_bindings[custom_index][button].kind;
        value = runtime->auxiliary_bindings[custom_index][button].value;
    } else {
        simple = device < 4;
        type = runtime->devices[device].bindings[button].kind;
        value = runtime->devices[device].bindings[button].value;
    }
    if (runtime->keyboard_ui_override != 0 && runtime->mouse.custom_bindings_active == 0 && ((device >= 10 && device < 14) || device < 0) &&
        TextInputKeyboardOverride[button] > 0) {
        type = PC_BINDING_KEY;
        value = TextInputKeyboardOverride[button];
    }
    i32 expected = 2;
    switch (type) {
        case PC_BINDING_JOYSTICK_BUTTON: {
            *destination = 0;
            if (simple != 0) {
                if (TextInputNameCallback != NULL && use_callback != 0) {
                    TextInputNameCallback(value, name);
                    if (name[0] != 0) {
                        if (open != 0) {
                            --destination;
                        }
                        NuStrCpy(destination, name);
                        return 1;
                    }
                }
                if (value <= 10) {
                    NuStrCpy(destination, labels->indexed_names[TextInputButtonLabelIndex[value]]);
                    break;
                }
            }
            if ((u32)(value - 128) <= 3) {
                NuStrCpy(destination, labels->indexed_names[value - 128]);
            } else {
                sprintf(destination, "%s %d", labels->button_prefix, value + 1);
            }
            break;
        }
        case PC_BINDING_JOYSTICK_AXIS_REVERSED:
            expected = 1;
        case PC_BINDING_JOYSTICK_AXIS: {
            if (value < 0) {
                break;
            }
            PC_INPUT_COMMAND *command = &runtime->commands[button];
            if (command->active == 3 && type == PC_BINDING_JOYSTICK_AXIS) {
                expected = 3;
            }
            if (simple != 0 && value < 8) {
                value *= 2;
                if (command->active == expected) {
                    ++value;
                }
                *destination = 0;
                if (TextInputNameCallback != NULL) {
                    if (value == 13 || value == 14) {
                        TextInputNameCallback(11, destination);
                    } else if (value == 15 || value == 12) {
                        TextInputNameCallback(10, destination);
                    }
                    if (destination[0] != 0) {
                        return 1;
                    }
                }
                NuStrCpy(destination, labels->indexed_names[TextInputAxisLabelIndex[value]]);
            } else if (value < 6) {
                if (command->active == expected) {
                    sprintf(destination, "%s %s", labels->axis_names[value], labels->axis_positive);
                } else {
                    sprintf(destination, "%s %s", labels->axis_names[value], labels->axis_negative);
                }
            } else {
                i32 reversed = NuLanguageGet() == 0x10;
                if (command->active == expected) {
                    if (reversed == 0) {
                        sprintf(destination, labels->axis_format, value, labels->axis_positive);
                    } else {
                        sprintf(destination, labels->axis_format, labels->axis_positive, value);
                    }
                } else {
                    if (reversed == 0) {
                        sprintf(destination, labels->axis_format, value, labels->axis_negative);
                    } else {
                        sprintf(destination, labels->axis_format, labels->axis_negative, value);
                    }
                }
            }
            break;
        }
        case 12:
            if (runtime->commands[button].active == 1) {
                NuStrCpy(destination, labels->direction_positive[0]);
            } else {
                NuStrCpy(destination, labels->direction_negative[0]);
            }
            break;
        case 13:
            if (runtime->commands[button].active == 1) {
                NuStrCpy(destination, labels->direction_positive[1]);
            } else {
                NuStrCpy(destination, labels->direction_negative[1]);
            }
            break;
        case PC_BINDING_MOUSE_BUTTON:
            if ((u32)value <= 2) {
                NuStrCpy(destination, labels->hat_names[value]);
            } else {
                sprintf(destination, labels->hat_format, value + 1);
            }
            break;
        case PC_BINDING_MOUSE_AXIS_REVERSED:
            if ((u32)value <= 2) {
                if (runtime->commands[button].active == 2 || runtime->commands[button].active == 3) {
                    NuStrCpy(destination, labels->direction_positive[value]);
                } else {
                    NuStrCpy(destination, labels->direction_negative[value]);
                }
            }
            break;
        case PC_BINDING_MOUSE_AXIS:
            if ((u32)value <= 2) {
                if (runtime->commands[button].active == 2 || runtime->commands[button].active == 3) {
                    NuStrCpy(destination, labels->direction_negative[value]);
                } else {
                    NuStrCpy(destination, labels->direction_positive[value]);
                }
            }
            break;
        case PC_BINDING_KEY:
        case 8:
        case 9:
            if (value >= 1) {
                NuStrCpy(destination, TextInputKeyNames[value]);
            }
            break;
        default:
            NuStrCpy(destination, labels->fallback_name);
            break;
    }
    if (close != 0) {
        i32 length = NuStrLen(destination);
        destination[length] = (char)close;
        destination[length + 1] = 0;
    }
    return 0;
}

extern i32 g_PcInputValue;

struct TextLabels00517b90 {
    char *indexed_names[4];      // 0x00
    char *button_prefix;         // 0x10
    char *axis_negative;         // 0x14
    char *axis_positive;         // 0x18
    char *axis_format;           // 0x1c
    char *axis_names[29];        // 0x20
    char *direction_positive[3]; // 0x94
    char *direction_negative[3]; // 0xa0
    char *hat_names[3];          // 0xac
    char *hat_format;            // 0xb8
    char *unknown_name;          // 0xbc
};

extern TextLabels00517b90 *g_unk009cfb1c;
extern TextLabels00517b90 *g_unk009cfae8;
extern u8 g_unk0094aaa0[24];
extern i8 g_unk0094ba50[16];
extern i8 g_unk0094ba40[16];
extern char **g_PcInputValue_0094aa98;

// PC_INPUT_RUNTIME (nu2api/PCInput.h) view: only what AssignBinding touches.
struct AssignBindingBinding {
    u8 kind;
    u8 unknown_01;
    i16 value;
};

struct AssignBindingDevice {
    char pad0[0x6e];
    AssignBindingBinding bindings[32];
    char pad0ee[0x17c - 0x6e - 0x80];
};

struct AssignBindingCommand {
    i8 active;
    i8 axis;
    i8 button;
    u8 unknown_03;
    u16 value;
};

struct Fwd521f40View {
    u8 gap0[0x4e2c - 0x0];
    AssignBindingDevice devices[14];
    u8 pad62f4[0x635c - 0x62f4];
    AssignBindingBinding auxiliary_bindings[4][32];
    u8 pad655c[0x66dc - 0x655c];
    AssignBindingCommand commands[32];
    void AssignBinding(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded);
};

struct Unk_00518040_s {
    u8 unk_00[0x66d0];
    i32 value; // 0x66d0
    i32 Get();
};

i32 Unk_00518040_s::Get() {
    return value;
}

struct Unk_00518050_s {
    u8 unk_00[0x66d4];
    i32 value; // 0x66d4
    i32 Get();
};

i32 Unk_00518050_s::Get() {
    return value;
}

struct Unk_00518060_s {
    u8 unk_00[0x66d8];
    i32 value; // 0x66d8
    i32 Get();
};

i32 Unk_00518060_s::Get() {
    return value;
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME_CMDVIEW::InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04) {
    if ((u32)index > 31) {
        return;
    }
    for (i32 i = 0; i < 32; ++i) {
        if (unknown_00 == commands[i].active) {
            if (field_01 >= 0 && field_01 == commands[i].axis) {
                return;
            }
            if (unknown_02 >= 0 && unknown_02 == commands[i].button) {
                return;
            }
        }
    }
    commands[index].active = (i8)unknown_00;
    commands[index].axis = (i8)field_01;
    commands[index].button = (i8)unknown_02;
    commands[index].value = unknown_04;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value) {
    if (action < 0 || action >= 32) {
        return 0;
    }
    if (active != NULL) {
        *active = commands[action].active;
    }
    if (axis != NULL) {
        *axis = commands[action].axis;
    }
    if (button != NULL) {
        *button = commands[action].button;
    }
    if (value != NULL) {
        *value = commands[action].value;
    }
    return 1;
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME_CMDVIEW::FindCommand(i32 active, i32 code) {
    i32 button;
    i32 axis;
    i32 mode;
    for (i32 action = 0; action < 32; ++action) {
        GetCommand(action, &mode, &axis, &button, NULL);
        if (active == mode) {
            if (active == 3) {
                if (button == code) {
                    return action;
                }
            } else if (active == 1) {
                if (axis == code) {
                    return action;
                }
            } else if (active == 2) {
                if (axis == code) {
                    return action;
                }
            }
        }
    }
    return -1;
}

// from lb1 batman/unk_0051e8d0.cpp
void Fwd521f40View::AssignBinding(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded) {
    AssignBindingBinding *bindings;
    i32 simple;
    if (auxiliary) {
        simple = (u32)port <= 3;
        bindings = auxiliary_bindings[bank];
    } else {
        simple = (u32)port <= 3;
        bindings = devices[port].bindings;
    }
    i32 active = commands[action].active;
    i32 positive;
    i32 negative;
    if (kind == 5 || kind == 6) {
        positive = 5;
        negative = 6;
    } else {
        positive = 2;
        negative = 3;
    }
    static u8 axis_remap[16] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, (u8)positive, (u8)positive, (u8)negative, (u8)negative, 0, 0,
    };
    if (kind != positive && kind != negative) {
        for (i32 i = 0; i < 32; ++i) {
            if (bindings[i].kind == kind && bindings[i].value == value && !(excluded & (1u << i))) {
                bindings[i].kind = 0;
                bindings[i].value = 0;
            }
        }
        bindings[action].value = (u16)value;
        bindings[action].kind = (u8)kind;
        return;
    }
    if (active == 3) {
        bindings[action].kind = (u8)kind;
        bindings[action].value = (u16)value;
        for (i32 i = 0; i < 32; ++i) {
            if (i != action && (bindings[i].kind == positive || bindings[i].kind == negative) && bindings[i].value == value) {
                i32 index = 0;
                if (kind == positive) {
                    index = 4;
                }
                if (bindings[i].kind == positive) {
                    index += 2;
                }
                // Exact, but this spelling is a guess: the tests inside the first arm
                // never pass; their blocks keep the commands[i] pointer in memory.
                if (commands[i].active == 2) {
                    ++index;
                    if (commands[i].active >= 3) {
                        if (commands[i].active == 3) {
                            index += 8;
                        }
                    }
                } else if (commands[i].active == 3) {
                    index += 8;
                }
                bindings[i].kind = axis_remap[index];
                if (bindings[i].kind != 0) {
                    bindings[i].value = (u16)value;
                } else {
                    bindings[i].value = 0;
                }
            }
        }
        return;
    }
    if ((kind == positive && active == 2) || (kind == negative && active == 1)) {
        kind = positive;
    } else {
        kind = negative;
    }
    for (i32 i = 0; i < 32; ++i) {
        if ((bindings[i].kind == positive || bindings[i].kind == negative) && bindings[i].value == value && !(excluded & (1u << i))) {
            bindings[i].kind = 0;
            bindings[i].value = 0;
        }
    }
    i32 axis = commands[action].axis;
    if (axis < 0) {
        return;
    }
    // Exact, but this spelling is a guess: the test of active stands in both
    // arms and is merged again; the extra reads give active the lower slot.
    if (simple) {
        if (value == 6 || value == 7) {
            bindings[action].value = (u16)value;
            bindings[action].kind = (u8)kind;
            return;
        }
        if (active != 2 && active != 1) {
            return;
        }
    } else if (active != 2 && active != 1) {
        return;
    }
    for (i32 i = 0; i < 32; ++i) {
        if ((commands[i].active == 2 || commands[i].active == 1) && commands[i].axis == axis) {
            bindings[i].kind = (u8)kind;
            bindings[i].value = (u16)value;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::SetBlockedKeys(const char *keys) {
    blocked_keys[0] = 0;
    if (keys != NULL) {
        NuStrCpy(blocked_keys, keys);
    }
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::HasBinding(i32 port, i32 kind, i32 value) {
    for (i32 action = 0; action < 32; ++action) {
        if (devices[port].bindings[action].kind == kind && devices[port].bindings[action].value == value) {
            return 1;
        }
    }
    return 0;
}

extern "C" void PcInputSetActionOrder(const i8 *order) {
    i8 *destination;
    i32 value;
    PcInputActionOrder[0] = -1;
    if (order != NULL) {
        destination = PcInputActionOrder;
        do {
            value = *order++;
            *destination++ = value;
        } while (value >= 0);
    }
}

// The DirectX SDK "XInput and DirectInput" IsXInputDevice sample.
extern "C" BOOL IsXInputProduct(const GUID *product) {
    IWbemLocator *locator = NULL;
    IEnumWbemClassObject *enumerator = NULL;
    IWbemClassObject *devices[20] = {NULL};
    IWbemServices *services = NULL;
    BSTR namespace_name = NULL;
    BSTR device_id = NULL;
    BSTR class_name = NULL;
    DWORD returned = 0;
    bool is_xinput = false;
    UINT index = 0;
    VARIANT value;
    HRESULT hr;

    hr = CoInitialize(NULL);
    bool cleanup_com = SUCCEEDED(hr);

    hr = CoCreateInstance(PcWbemClassId, NULL, CLSCTX_INPROC_SERVER, PcWbemInterfaceId, (LPVOID *)&locator);
    if (FAILED(hr) || locator == NULL) {
        goto cleanup;
    }

    namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
    if (namespace_name == NULL) {
        goto cleanup;
    }
    class_name = SysAllocString(L"Win32_PNPEntity");
    if (class_name == NULL) {
        goto cleanup;
    }
    device_id = SysAllocString(L"DeviceID");
    if (device_id == NULL) {
        goto cleanup;
    }

    hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL, &services);
    if (FAILED(hr) || services == NULL) {
        goto cleanup;
    }

    CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL,
                      EOAC_NONE);

    hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
    if (FAILED(hr) || enumerator == NULL) {
        goto cleanup;
    }

    for (;;) {
        hr = enumerator->Next(10000, 20, devices, &returned);
        if (FAILED(hr)) {
            goto cleanup;
        }
        if (returned == 0) {
            break;
        }

        for (index = 0; index < returned; index++) {
            hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
            if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
                if (wcsstr(value.bstrVal, L"IG_")) {
                    DWORD pid = 0;
                    DWORD vid = 0;
                    WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
                    if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
                        vid = 0;
                    }
                    WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
                    if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
                        pid = 0;
                    }

                    DWORD vid_pid = MAKELONG(vid, pid);
                    if (vid_pid == product->Data1) {
                        is_xinput = true;
                        goto cleanup;
                    }
                }
            }
            if (devices[index]) {
                devices[index]->Release();
                devices[index] = NULL;
            }
        }
    }

cleanup:
    if (namespace_name) {
        SysFreeString(namespace_name);
    }
    if (device_id) {
        SysFreeString(device_id);
    }
    if (class_name) {
        SysFreeString(class_name);
    }
    for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
        if (devices[index]) {
            devices[index]->Release();
            devices[index] = NULL;
        }
    }
    if (enumerator) {
        enumerator->Release();
        enumerator = NULL;
    }
    if (locator) {
        locator->Release();
        locator = NULL;
    }
    if (services) {
        services->Release();
        services = NULL;
    }

    if (cleanup_com) {
        CoUninitialize();
    }

    return is_xinput;
}

extern "C" void ConfigureJoystickRanges(NuKeyboardDevice *device) {
    if (device == NULL) {
        return;
    }
    PC_DI_RANGE range;
    // MATCH-EXCEPTION: retail calls SetProperty through the C++ interface (method loaded before the arguments).
    PC_DI_DEVICE_INTERFACE *input = (PC_DI_DEVICE_INTERFACE *)device;
    range.header.size = 24;
    range.header.header_size = 16;
    range.header.how = 1;
    range.minimum = -32768;
    range.maximum = 32767;
    range.header.object = offsetof(PC_DI_JOYSTATE2, x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rx);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, ry);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rz);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
}

// from lb1 batman/unk_0051e8d0.cpp
NuKeyboardOwner::NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_timer = 0.0f;
    mouse_enabled = 1;
    rescan_count = 0;
    device_count = 0;
    mouse_cooperative = 1;
    poll_status = 0;
    device = 0;
    g_nuKeyboardPageIndex = 0;
    memset(&g_nuKeyboardPages[0], 0, 0x100);
    memset(&g_nuKeyboardPages[0x100], 0, 0x100);
}

NuKeyboardOwner::~NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_count = 0;
    rescan_timer = 0.0f;
    device_count = 0;
}

i32 NuKeyboardOwner::GetMouseCaps(i32 *axes, i32 *buttons) {
    if (mouse_axes != 0 && mouse_buttons != 0) {
        *axes = mouse_axes;
        *buttons = mouse_buttons;
        return 1;
    }
    *axes = 0;
    *buttons = 0;
    return 0;
}

// Native NuKeyboardOwner cohort, append to pc_input.cpp.
i32 NuKeyboardOwner::SetMouseCooperative(i32 value) {
    i32 previous = mouse_cooperative;
    if (previous == value) {
        return value;
    }
    mouse_cooperative = value;
    if (mouse != NULL) {
        mouse->Unacquire();
        if (value) {
            mouse->SetCooperativeLevel(PCInputInstance, 5);
        } else {
            mouse->SetCooperativeLevel(PCInputInstance, 6);
        }
        mouse->Acquire();
    }
    return previous;
}

void NuKeyboardOwner::SetMouseEnabled(u8 enabled) {
    mouse_enabled = enabled;
}

extern "C" {
    PC_DI_MOUSE_STATE PcMouseSamples[2] = {0};
    static i32 nu_keyboard_device_flags = 0;
    i8 PcMouseSampleIndex = 0;
}

const PC_DI_MOUSE_STATE *NuKeyboardOwner::PollMouse() {
    if ((nu_keyboard_device_flags & 1) || mouse == NULL || !mouse_enabled) {
        return NULL;
    }
    if (mouse->Poll() < 0) {
        mouse->Acquire();
        i32 old = mouse_cooperative;
        mouse_cooperative = old == 0;
        SetMouseCooperative(old);
        return NULL;
    }
    PcMouseSampleIndex ^= 1;
    mouse->GetDeviceState(20, &PcMouseSamples[PcMouseSampleIndex]);
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" {
    i32 dat_00824fb8 = 20;
}

extern "C" void fun_006d5860(void) {
}

extern "C" i32 fun_006d5870(void) {
    return dat_00824fb8;
}

extern "C" i32 fun_006d5880(void) {
    return dat_00824fb8;
}

extern "C" {
    u32 mbuttons = 0;
}

extern "C" void fun_006d5890(void) {
}

void NuMouseRead(void) {
}

u32 NuMouseReadButtons(void) {
    return mbuttons;
}

u32 PcMousePressedMask = 0;

extern "C" u32 PcMouseGetPressedMask(void) {
    return PcMousePressedMask;
}

extern "C" u32 NuMouseButtonDown(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & mbuttons;
    }
    return 0;
}

extern "C" u32 PcMouseButtonPressed(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & PcMousePressedMask;
    }
    return 0;
}

struct Unk00518df0View {
    u8 pad[0x66d0];
    i32 shutdown_state;
    void *ScalarDelete(u32 flags);
};

// from lb1 legogame/unk_0051e910.cpp
void *Unk00518df0View::ScalarDelete(u32 flags) {
    shutdown_state = 0;
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}

/* Add out-of-line definitions to existing pc_input.cpp. The actual global
   nu_keyboard_owner in data.cpp then uses genuine VC8 CRT construction/destruction. */
void NuKeyboardOwner::ScheduleRescan(f32 interval, i32 repetitions) {
    rescan_interval = interval;
    rescan_count = repetitions;
    rescan_timer = interval;
}

i32 NuKeyboardOwner::HasMouse() {
    return mouse != NULL;
}

i32 NuKeyboardOwner::HasDevice() {
    return device != NULL;
}

struct RsKeyboardVt {
    char p0[0x1c];
    i32(__stdcall *fn1c)(void *);
    char p1c[0x24 - 0x20];
    i32(__stdcall *fn24)(void *, i32, void *);
    char p28[0x64 - 0x28];
    i32(__stdcall *fn64)(void *);
};

struct RsKeyboard {
    RsKeyboardVt *methods;
};

struct Unk009d0888Obj {
    char p0[0x24];
    NuKeyboardDevice *device;
    i32 poll_status;
    i32 key_count;
    u8 *Fn00518e70();
};

extern i32 g_unk009cb38c;
extern "C" i32 g_unk009cb360;
extern i32 nu_keyboard_no_key_state;

// from lb1 legogame/unk_0051e910.cpp
u8 *Unk009d0888Obj::Fn00518e70() {
    i8 page_index;
    i32 i;
    i32 next_key_index;
    i32 pressed;

    poll_status = 0;
    if ((nu_keyboard_device_flags & 2) == 0 && device != 0) {
        poll_status = 1;
        if (device->Poll() < 0) {
            if (device->Acquire() < 0) {
                memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0, nu_keyboard_owner.key_count);
                return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
            }
            device->Poll();
        }

        g_nuKeyboardPageIndex ^= 1;
        if (device->GetDeviceState(0x100, g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100) != 0) {
            memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0, nu_keyboard_owner.key_count);
            return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
        }
        page_index = g_nuKeyboardPageIndex;
        g_unk009cb38c = nu_keyboard_key_index;
        next_key_index = 0;
        pressed = 0;
        for (i = 0; i < nu_keyboard_owner.key_count; ++i) {
            if (g_nuKeyboardPages[page_index * 0x100 + i] != 0 && nu_keyboard_key_index != i) {
                next_key_index = i;
                break;
            }
        }

        if (g_unk009cb360 != 0) {
            --g_unk009cb360;
            if (next_key_index != 0) {
                g_unk009cb360 = 6;
            }
            memset(g_nuKeyboardPages + page_index * 0x100, 0, nu_keyboard_owner.key_count);
        } else if (next_key_index != 0) {
            nu_keyboard_key_index = next_key_index;
            pressed = 1;
        }
        if (!pressed && nu_keyboard_key_index != 0 && g_nuKeyboardPages[page_index * 0x100 + nu_keyboard_key_index] == 0) {
            nu_keyboard_key_index = 0;
        }
        if (nu_keyboard_key_index == 0) {
            nu_keyboard_no_key_state = 0;
        }
        return g_nuKeyboardPages + page_index * 0x100;
    }

    memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0, nu_keyboard_owner.key_count);
    return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
}

void Unk_00518fe0(void) {
    nu_input_state->EndFrame();
}

void NuKeyboardOwner::fun_006d5940() {
}

extern "C" f32 PcMouseGetAccumulatedX(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[0];
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcMouseGetAccumulatedY(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[1];
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcMouseGetAccumulatedZ(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[2];
}

/* Eases the smoothed mouse axis towards the latest delta and returns it scaled, with a small dead zone. */
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
    f32 value = nu_input_state->mouse.delta[axis] - nu_input_state->mouse.smoothed[axis];
    value = value * 0.125 + nu_input_state->mouse.smoothed[axis];
    nu_input_state->mouse.smoothed[axis] = value;
    value = value * 4.0;
    if (PCInputFabs(value) < 0.01f) {
        value = 0.0f;
    }
    return value;
}

extern "C" f32 NuMouseReadXRel(void) {
    return NuMouseSmoothAxis(0);
}

extern "C" f32 NuMouseReadYRel(void) {
    return NuMouseSmoothAxis(1);
}

struct MouseSmoothView {
    char pad[0x6308];
    f32 accumulated[3];
    f32 delta[3];
    f32 smoothed[3];
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadZRel(void) {
    return (f32)(nu_input_state->mouse.delta[2] * -4.0);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadXVel(void) {
    return (f32)(nu_input_state->mouse.delta[0] * -4.0);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadYVel(void) {
    return (f32)(nu_input_state->mouse.delta[1] * -4.0);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 NuMouseReadZVel(void) {
    return (f32)(nu_input_state->mouse.delta[2] * -4.0);
}

struct Unk00519150MouseRuntime {
    u8 pad0[0x6324 - 0x0];
    f32 position_x;
    f32 position_y;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcInputMouseX(void) {
    return ((Unk00519150MouseRuntime *)g_inputRemap)->position_x;
}

struct Unk0051ee50MouseRuntime {
    u8 pad0[0x6324 - 0x0];
    f32 position_x;
    f32 position_y;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" f32 PcInputMouseY(void) {
    return ((Unk0051ee50MouseRuntime *)g_inputRemap)->position_y;
}

extern "C" void PcInputSetThresholds(f32 threshold, i32 motion, f32 ramp) {
    nu_input_state->SetThresholds(threshold, motion, ramp);
}

void Unk_005191a0(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    runtime->unknown_6607 = 1;
    runtime->unknown_6580 = -1;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputBindingKind(i32 device, i32 binding, i32 auxiliary, i32 auxiliary_port) {
    if (auxiliary != 0) {
        return ((PC_INPUT_RUNTIME *)g_inputRemap)->auxiliary_bindings[auxiliary_port][binding].kind;
    }
    return ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[device].bindings[binding].kind;
}

i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind, i32 *value, i32 skip_active) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    runtime->mouse.scan_skip_active = skip_active;
    runtime->mouse.scan_excluded = excluded;
    runtime->mouse.unknown_49 = kinds;
    runtime->mouse.clear_end = 1;
    *value = runtime->mouse.scan_value;
    *kind = runtime->mouse.scan_kind;
    i32 port = runtime->mouse.scan_port;
    runtime->mouse.scan_port = -1;
    return port;
}

// from lb1 legogame/unk_0051e910.cpp
void PcInputForward00519260(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded) {
    ((Fwd521f40View *)g_inputRemap)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAssignButtonBinding(i32 button, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_button;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, NULL, NULL, &command_button, NULL);
        if (command_button == button) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAssignAxisBinding(i32 axis, i32 active, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank,
                                         u32 excluded) {
    PC_INPUT_RUNTIME_CMDVIEW *runtime = (PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap;
    i32 command_active;
    i32 command_axis;
    for (i32 action = 0; action < 32; ++action) {
        runtime->GetCommand(action, &command_active, &command_axis, NULL, NULL);
        if (command_axis == axis && command_active == active) {
            ((Fwd521f40View *)runtime)->AssignBinding(action, port, kind, value, unused, auxiliary, bank, excluded);
            return;
        }
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputClearBindings(i32 device, i32 auxiliary, i32 auxiliary_port) {
    PC_INPUT_BINDING *bindings;
    if (auxiliary != 0) {
        bindings = ((PC_INPUT_RUNTIME *)g_inputRemap)->auxiliary_bindings[auxiliary_port];
    } else {
        if (device < 0) {
            return;
        }
        bindings = ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[device].bindings;
    }
    for (i32 i = 0; i < 32; ++i) {
        bindings[i].kind = 0;
        bindings[i].value = 0;
    }
}

extern "C" i32 PcInputHasBinding(i32 port, i32 kind, i32 value) {
    return nu_input_state->HasBinding(port, kind, value);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputDevicePresent(i32 device) {
    if (device >= 0) {
        return ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[device].kind != 0;
    }
    return 0;
}

extern "C" void PcInputCopyBindings(i32 port, i32 to_auxiliary, i32 bank) {
    nu_input_state->CopyBindings(port, to_auxiliary, bank);
}

struct Unk00519460MouseRuntime {
    u8 pad0[0x6300 - 0x0];
    f32 motion_x;
    f32 motion_y;
    f32 motion_z;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputResetMouseMotion(void) {
    Unk00519460MouseRuntime *runtime = (Unk00519460MouseRuntime *)g_inputRemap;
    runtime->motion_z = 0.0f;
    runtime->motion_y = 0.0f;
    runtime->motion_x = 0.0f;
}

extern "C" i32 PcInputPlayerOnKeyboardMouse(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

extern "C" i32 PcInputPlayerOnKeyboardMouse2(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
    i32 port = NuPadGetPort(player);
    return port >= 10 && port <= 13;
}

extern "C" void PcInputSetStateInitializedCallback(void (*callback)(PC_INPUT_RUNTIME *)) {
    PcInputStateInitializedCallback = callback;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputAuxiliaryMasks(u32 *buttons, u32 *axes, i32 bank) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
    u32 button_mask = 0;
    u32 axis_mask = 0;
    for (i32 action = 0; action < 32; ++action) {
        i32 active;
        i32 axis;
        i32 button;
        if (((PC_INPUT_RUNTIME_CMDVIEW *)runtime)->GetCommand(action, &active, &axis, &button, NULL) && active != 0 &&
            runtime->auxiliary_bindings[bank][action].kind != 0) {
            if (button >= 0) {
                button_mask |= 1 << button;
            }
            if (axis >= 0) {
                axis_mask |= 1 << axis;
            }
        }
    }
    *buttons = button_mask;
    *axes = axis_mask;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" u32 PcInputAuxiliaryActionMask(i32 bank) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
    u32 mask = 0;
    for (i32 action = 0; action < 32; ++action) {
        i32 active;
        if (((PC_INPUT_RUNTIME_CMDVIEW *)runtime)->GetCommand(action, &active, 0, 0, 0) && active != 0 &&
            runtime->auxiliary_bindings[bank][action].kind != 0) {
            mask |= 1 << action;
        }
    }
    return mask;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputFindActionForMasks(u32 buttons, u32 axes) {
    i32 action;
    i32 active;
    i32 axis;
    i32 button;
    i32 value;
    if (buttons == 0 && axes == 0) {
        return -2;
    }
    if (buttons != 0 && axes != 0) {
        return -3;
    }
    if (buttons != 0) {
        for (action = 0; action < 32; ++action) {
            if (((PC_INPUT_RUNTIME_CMDVIEW *)g_inputRemap)->GetCommand(action, &active, &axis, &button, &value) && button >= 0 &&
                (buttons & (1 << button))) {
                if (buttons & ~(1 << button)) {
                    return -4;
                }
                return action;
            }
        }
    } else {
        for (action = 0; action < 32; ++action) {
            i32 a = -1;
            if ((u32)action <= 0x1f) {
                a = *((i8 *)g_inputRemap + 0x66dd + action * 6);
            }
            if (a >= 0 && (axes & (1 << a))) {
                if (axes & ~(1 << a)) {
                    return -5;
                }
                return action;
            }
        }
    }
    return -1;
}

extern "C" i32 GamePadReadBackend(FRAME_PAD *pad, i32 ignored) {
    return NuPadRead(pad);
}

extern "C" void fun_006d6030(void) {
}

extern "C" i32 fun_006d6040(void) {
    return 0;
}

extern "C" i32 fun_006d6050(void) {
    return 0;
}

extern "C" PC_DI_MOUSE_STATE *PcMouseCurrentSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" PC_DI_MOUSE_STATE *PcMousePreviousSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex ^ 1];
}

extern "C" i32 NuPad_Interface_GetMaxDevices(void) {
    return 14;
}

extern "C" void NuPadOpenPS(FRAME_PAD *pad) {
    pad->flags |= 4;
}

extern "C" void fun_006d60c0(void) {
}

extern "C" void NuPadClosePS(FRAME_PAD *pad) {
    pad->flags &= ~4;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputGetDeadzone(i32 port) {
    if ((u32)(port - 10) <= 3) {
        return 0;
    }
    return nu_input_state->devices[port].deadzone;
}

i32 Unk_005197c0(i32 port) {
    if ((u32)(port - 10) <= 3) {
        return nu_input_state->devices[port].alternate_deadzone;
    }
    return 0;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICE *device = (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e2c) + port;
    if ((u32)(port - 10) > 3) {
        device->deadzone = value;
    } else {
        device->deadzone = 0;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
    PC_INPUT_DEVICE *device = (PC_INPUT_DEVICE *)((u8 *)g_inputRemap + 0x4e2c) + port;
    if ((u32)(port - 10) <= 3) {
        device->alternate_deadzone = value;
    } else {
        device->alternate_deadzone = 0;
    }
}

void NuPadInitPS(void) {
}

struct PadMotorView {
    char pad[0x20];
    i32 left_trigger;
    i16 right_trigger;
};

struct XVIB {
    u16 left;
    u16 right;
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void Unk00519860(i32 port, i32 motor0, i32 motor1) {
    PadMotorView *device = (PadMotorView *)((u8 *)g_inputRemap + 0x4e2c) + 0 * port;
    device = (PadMotorView *)((u8 *)g_inputRemap + (u32)port * 0x17c + 0x4e2c);
    if (port >= 0 && port < 4) {
        XVIB vibration;
        vibration.left = device->left_trigger * motor1 / 256;
        if (motor0 != 0) {
            motor0 = 1;
        }
        vibration.right = device->right_trigger * motor0;
        XInputSetState(port, (XINPUT_VIBRATION *)&vibration);
    }
}

// name is a pairing hint (saga-pc-guess): verify
i32 PcInputPlayerOnPadPort(i32 player) {
    return (u32)NuPadGetPort(player) <= 3u;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputKeyboardDeadzone(void) {
    return ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[10].alternate_deadzone;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetKeyboardDeadzone(i32 value) {
    if (value < 1) {
        value = 1;
    } else if (value > 10) {
        value = 10;
    }
    ((PC_INPUT_RUNTIME *)g_inputRemap)->devices[10].alternate_deadzone = value;
}

void Unk_00519930(void) {
}

extern "C" void PcInputEndFrame(void) {
    nu_input_state->EndFrame();
}

void Unk_00519960(void) {
}

extern i32 g_unk009cb38c;

extern f32 FmvOverlayTimer;

extern i32 nu_keyboard_no_key_state;

extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
    if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
        return 0;
    }
    if (nu_keyboard_no_key_state == 0) {
        FmvOverlayTimer = 0.5f;
        nu_keyboard_no_key_state = 1;
        return 1;
    }
    FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
    if (FmvOverlayTimer <= 0.0f) {
        FmvOverlayTimer += 0.125;
        if (FmvOverlayTimer <= 0.0f) {
            FmvOverlayTimer = 0.0f;
        }
        return 1;
    }
    return 0;
}

extern "C" i32 NuKeyboard(i32 key) {
    return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

extern "C" i32 NuKeyboard_db(i32 key) {
    i32 page = g_nuKeyboardPageIndex;
    u8 current = g_nuKeyboardPages[(page << 8) + key];
    if (current != 0 && (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
        return 1;
    }
    return 0;
}

i32 Unk_00519a80(void) {
    return g_unk009cb38c;
}

extern i32 nu_keyboard_key_index;

i32 Unk_00519a90(void) {
    return nu_keyboard_key_index;
}

static i32 PcKeyboardPressedKey = 0;

struct Unk009cbc88Obj {
    char p0[0x24];
    RsKeyboard *device;
    i32 poll_status;
    i32 key_count;
    u8 *Fnlb1x_51e_b90();
};

extern Unk009cbc88Obj g_unk009cbc88;

static i32 PcKeyboardHeldKey = 0;

static i32 PcKeyboardPreviousKey = 0;

void PcKeyboardReadKey(i32 *key, i32 *pressed, i32 *shift, i32 *repeat) {
    i32 i;
    PcKeyboardPreviousKey = PcKeyboardHeldKey;
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + PcKeyboardHeldKey] == 0) {
        PcKeyboardHeldKey = 0;
    }
    for (i = 0; i < g_unk009cbc88.key_count; ++i) {
        if (i != 0x2a && i != 0x36 && g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + i] != 0 && i != PcKeyboardPreviousKey) {
            PcKeyboardHeldKey = i;
            break;
        }
    }
    PcKeyboardPressedKey = PcKeyboardPreviousKey != PcKeyboardHeldKey ? PcKeyboardHeldKey : 0;
    if (shift != NULL) {
        *shift =
            g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + 0x2a] != 0 || g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + 0x36] != 0;
    }
    if (key != NULL) {
        *key = PcKeyboardHeldKey;
    }
    if (pressed != NULL) {
        *pressed = PcKeyboardPressedKey;
    }
    *repeat = PcKeyboardKeyAutoRepeat(PcKeyboardHeldKey) ? PcKeyboardHeldKey : 0;
}

// name is a pairing hint (saga-pc-guess): verify
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
    if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
        PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
        PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
        PcKeyQueueTail = PcKeyQueueTail + 1;
        return 1;
    }
    return 0;
}

//  from saga-pc nu2api/PCInput.cpp
extern "C" void PcKeyUp(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 0;
}

extern "C" void NuKeyboardEnableAllDevices(void) {
    nu_keyboard_device_flags = 7;
}

extern "C" void NuKeyboardEnableKeyboardMouse(void) {
    nu_keyboard_device_flags = 3;
}

extern "C" void NuKeyboardDisableDevices(void) {
    nu_keyboard_device_flags = 0;
}

extern "C" {
    i8 TextInputLastDeviceIndex = 0;

    void PcInput_SetCtrlStringPlayer(i32 device) {
        TextInputLastDeviceIndex = (i8)device;
    }

    i32 PcInput_GetCtrlStringPlayer(void) {
        return TextInputLastDeviceIndex;
    }
}

extern "C" void PcKeyDown(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 1;
    i32 modifiers = 0;
    if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
        modifiers = 1;
    }
    if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
        modifiers |= 2;
    }
    if (PcPressedScanCodes[184]) {
        modifiers |= 4;
    }
    switch (scan_code) {
        case 0x1d:
        case 0x2a:
        case 0x36:
        case 0x38:
        case 0x9d:
        case 0xb8:
            return;
    }
    QueueKeyPress(scan_code, modifiers);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void TextInputSetKeyboardOverride(i32 value) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    if (value != runtime->keyboard_ui_override) {
        g_unk009cb360 = 6;
    }
    runtime->keyboard_ui_override = value;
}

// from lb1 batman/unk_0051e8d0.cpp
void SetPadDescriptor(i32 product_id, const u16 *descriptor) {
    PC_INPUT_CONFIG *config = 0;
    for (u32 index = 0; index < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]); ++index) {
        if (PcStaticInputConfigs[index].product_id == (u32)product_id) {
            config = &PcStaticInputConfigs[index];
            break;
        }
    }
    if (config == 0) {
        return;
    }
    for (i32 index = 0; index < 4; ++index) {
        config->axes[index][0] = 10;
        config->axes[index][1] = (u8)descriptor[0];
        config->axes[index][2] = (u8)descriptor[1];
        descriptor += 2;
    }
    for (i32 index = 0; index < 4; ++index) {
        config->axis_bindings[index][0] = 0;
        config->axis_bindings[index][1] = 0;
        config->axis_bindings[index][2] = 0;
    }
    for (i32 index = 0; index < 16; ++index) {
        if ((i16)*descriptor != -1) {
            config->buttons[index][0] = 7;
            config->buttons[index][1] = (u8)*descriptor;
        } else {
            config->buttons[index][0] = 0;
            config->buttons[index][1] = 0;
        }
        ++descriptor;
    }
    while ((i16)*descriptor != -1) {
        config->buttons[(i16)descriptor[0]][0] = (u8)descriptor[1];
        config->buttons[(i16)descriptor[0]][1] = (u8)descriptor[2];
        descriptor += 3;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInputPadButtonName(i32 player, i32 button, char *destination, i32, i32, i32 use_callback, i32 alternate_labels,
                                    char *delimiters) {
    InputRemapClass *manager = (InputRemapClass *)g_inputRemap;
    i32 port = NuPadGetPort(player);
    return manager->MakeCtrlStringEx(port, button, destination, 0, 0, use_callback, alternate_labels, delimiters);
}

// from lb1 legogame/unk_0051e910.cpp
void PcInputSuppressKeyOne(u8 key) {
    ((u8 *)g_inputRemap)[0x4e0a] = key;
}

extern "C" f32 PcInputRampCurve(f32 period, f32 time) {
    time /= period;
    return 1.0f - 1.0f / NuPow(2.0f, time);
}

extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
    i32 current = *value;
    f32 step = (target - current) * rate;
    step += current;
    *value = step;
}

extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
    target -= *value;
    target *= rate;
    *value += target;
}

extern "C" {
    f32 PcMouseInterpolation = 0;
}

void PcMouseUpdateInterpolation(void) {
    f32 elapsed = NuTimeGetFrameTime();
    PcMouseInterpolation = 1.0f - 1.0f / NuPow(2.0f, (f32)(elapsed * 4.0));
}

extern "C" f32 NuPow(f32 x, f32 y);

// from lb1 legogame/unk_0051e910.cpp
void PC_INPUT_RUNTIME::ApplyMouseAxis(PC_INPUT_SAMPLE *sample) {
    (void)NuTimeGetFrameTime();
    f32 goal = 0.0f;
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)g_inputRemap;
    f32 x = (f32)(runtime->mouse.delta[0] * -4.0);
    f32 y = (f32)(runtime->mouse.delta[1] * -4.0);
    f32 square = x * x + y * y;
    if (square > 100000.0f) {
        PcMouseTargetAngle = NuAtan2D(x, y);
        i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
        if (difference > 32768) {
            PcMouseCurrentAngle += 65536;
        } else if (difference < -32768) {
            PcMouseCurrentAngle -= 65536;
        }
    }
    f32 frame_time = NuTimeGetFrameTime();
    PcMouseInterpolation = 1.0f - 1.0f / NuPow(2.0f, frame_time * 4.0);
    i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    f32 movement = PcMouseInterpolation * (f32)difference;
    f32 angle = movement + (f32)PcMouseCurrentAngle;
    PcMouseCurrentAngle = (i32)angle;
    difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    if (difference > 32768) {
        difference -= 65536;
    } else if (difference < -32768) {
        difference += 65536;
    }
    if (abs(difference) > 100) {
        goal = 0.3f;
    }
    if (sample->analog[1] < 112) {
        goal = 0.7f;
    }
    if (sample->analog[1] > 144) {
        goal = 1.0f;
    }
    f32 radius_delta = goal - PcMouseRadius;
    radius_delta *= PcMouseInterpolation;
    PcMouseRadius += radius_delta;
    i32 cosine_angle = PcMouseCurrentAngle + 16384;
    i32 sine_angle = PcMouseCurrentAngle;
    f32 fx = -NuSinApprox(cosine_angle) * PcMouseRadius;
    fx += 1.0;
    f32 scaled_x;
    f32 *px = &scaled_x;
    *px = (f32)(fx * 127.5);
    f32 fy = -NuSinApprox(sine_angle) * PcMouseRadius;
    fy += 1.0;
    f32 scaled_y = (f32)(fy * 127.5);
    sample->analog[0] = (u8)(i32)scaled_y;
    sample->analog[1] = (u8)(i32)scaled_x;
}

extern "C" {
    volatile u8 PcKeyQueueHead = 0;
    volatile u8 PcKeyQueueTail = 0;
    volatile u8 PcKeyQueueScanCodes[256] = {0};
    volatile u8 PcKeyQueueModifiers[256] = {0};
}

void Unk_0051a220(void) {
}

void PcInput_Call0051a230(i32 a, i32 b) {
    nu_input_state->ResolveAuxiliaryConflicts(a, b);
}

struct PC_INPUT_BANKBIND {
    u8 kind;
    u8 pad1;
    u16 value;
};

struct PC_INPUT_RUNTIME_BANKVIEW {
    u8 pad0[0x635c - 0x0];
    PC_INPUT_BANKBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    void ClearOtherBankConflicts(i32 bank, i32 bank_count);
};

// from lb1 legogame/unk_0051e910.cpp
extern "C" void FUN_0051a250(i32 bank, i32 bank_count) {
    ((PC_INPUT_RUNTIME_BANKVIEW *)g_inputRemap)->ClearOtherBankConflicts(bank, bank_count);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetMouseField(i32 value) {
    *(i32 *)((u8 *)g_inputRemap + 0x6358) = value;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
    if (port < 10) {
        return port;
    }
    if (port >= 14) {
        return port;
    }
    if (slot != *(i32 *)((u8 *)g_inputRemap + 0x657c)) {
        port++;
    }
    if (slot >= 0) {
        port += slot * 2;
    }
    return port;
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetCapturedPort(i32 port) {
    *(i32 *)((u8 *)g_inputRemap + 0x657c) = port;
}

// from lb1 legogame/unk_0051e910.cpp
// (PCInput.h)
extern "C" i32 PcInputCapturedPort(void) {
    return *(i32 *)((u8 *)g_inputRemap + 0x657c);
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void Unk0051a2f0(void) {
    u8 *keyboard = (u8 *)g_inputRemap + 0x5d2c;
    for (i32 i = 4; i != 0; i--) {
        *keyboard = 0;
        keyboard += 0x17c;
    }
}

struct NuKbRecView {
    u8 active;
    char pad[0x17b];
};

struct NuKeyboardActionState {
    u8 pad0[0x4e54 - 0x0];
    NuKbRecView records[14];
    u8 pad631c[0x657c - 0x631c];
    i32 fallback_action;
};

// from lb1 legogame/unk_0051e910.cpp
void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
    NuKeyboardActionState *state;
    i32 i;
    i32 recognized;

    state = (NuKeyboardActionState *)g_inputRemap;
    recognized = 0;
    for (i = 0; i < count; ++i) {
        i32 key;
        key = keys[i];
        if ((u32)(key - 10) <= 3) {
            recognized = 1;
            state->records[key].active = 1;
        }
    }
    if (!recognized) {
        i32 key = 10;
        if (state->fallback_action != 0) {
            key = 11;
        }
        state->records[key].active = 1;
    }
}

// from lb1 legogame/unk_0051e910.cpp
extern "C" void PcInputSetBlockedKeys(const char *keys) {
    char *blocked = (char *)g_inputRemap + 0x4e0b;
    *blocked = 0;
    if (keys != NULL) {
        NuStrCpy(blocked, keys);
    }
}

struct PC_INPUT_AVAILBIND {
    u8 kind;
    u8 pad1;
    i16 value;
};

struct PC_INPUT_RUNTIME_AVAILVIEW {
    u8 pad0[0x4e13 - 0x0];
    char blocked_keys[0x6358 - 0x4e13];
    u8 pad6358[0x635c - 0x6358];
    PC_INPUT_AVAILBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    i32 BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
};

// from lb1 legogame/unk_0051e910.cpp
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
    return ((PC_INPUT_RUNTIME_AVAILVIEW *)g_inputRemap)->BindingAvailable(bank, bank_count, kind, value);
}

extern "C" i32 NuKeyGet(u32 *modifiers) {
    i32 scan_code;
    if (PcKeyQueueTail != PcKeyQueueHead) {
        scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
        if (modifiers != NULL) {
            *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
        }
        PcKeyQueueHead = PcKeyQueueHead + 1;
        return scan_code;
    }
    return -1;
}

extern "C" void NuKeyFlush(void) {
    PcKeyQueueHead = PcKeyQueueTail;
}

void PC_INPUT_RUNTIME::WriteConfigText(const char *directory, PC_INPUT_CONFIG *config) {
    char name[64];
    char path[1024];
    char text[2048];
    if (!config->name[0]) {
        return;
    }
    SanitizeConfigName(config->name, name);
    sprintf(path, "%s%s_v%d.txt", directory, name, config->key);
    FILE *file = PcOpenPlatformFile(path, "", 0, "w");
    if (file != NULL) {
        FormatConfigText(text, config);
        i32 length = NuStrLen(text);
        fwrite(text, length, 1, file);
        fclose(file);
    }
}

void PC_INPUT_RUNTIME::ExportPortConfig(i32 port, PC_INPUT_CONFIG *config) {
    ExportConfig(port, config, 0, 0, 0);
}

PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindPortConfig(u8 mask, i32 port) {
    return FindConfig(mask, port, 0);
}

void PC_INPUT_RUNTIME::InstallConfigFor(u8 mask, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port, i32 fallback) {
    PC_INPUT_CONFIG *config = FindConfig(mask, port, key);
    if (config == NULL) {
        if (!fallback) {
            return;
        }
        config = FindConfig(mask, port, -1);
        if (config == NULL) {
            return;
        }
    }
    InstallConfig(config, port, config->key, auxiliary, auxiliary_port);
}

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::SelectConfiguration(i32 port, i32 key, i32 auxiliary_index) {
    PC_INPUT_CONFIG *config = NULL;
    i32 search_key = key;
    for (i32 attempt = 0; attempt < 4; ++attempt) {
        config = FindConfig(3, port, search_key);
        if (config != NULL) {
            break;
        }
        if (++search_key == 4) {
            search_key = 0;
        }
    }
    InstallConfig(config, port, key, auxiliary_index >= 0, auxiliary_index);
    if (auxiliary_index >= 0 && (u32)(port - 10) <= 3) {
        i32 ports[4];
        for (i32 device = 0; device < 4; ++device) {
            ports[device] = NuPadGetPort(device);
        }
        if (ResolveAuxiliaryConflicts(auxiliary_index, 4)) {
            config = NULL;
        }
    }
    return config != NULL;
}

struct Unk0051a640View {
    u8 Fn(i32 port, i32 player_index);
};

extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
u8 Unk0051a640View::Fn(i32 port, i32 player_index) {
    char *base = (char *)this;
    i32 ports[4];
    for (i32 bank = 0; bank < 4; ++bank) {
        if (bank == player_index) {
            continue;
        }
        i32 linked_port = ports[bank] = NuPadGetPort(bank);
        if (linked_port < 0) {
            continue;
        }
        *(i32 *)(base + 0x655c + bank * 4) = linked_port;
        PCByteCopy(base + 0x635c + bank * 0x80, base + 0x4e9a + linked_port * 0x17c, 0x80);
    }
    PC_INPUT_RUNTIME *v = (PC_INPUT_RUNTIME *)this;
    PC_INPUT_CONFIG *config = NULL;
    ports[player_index] = port;
    i32 search_key = player_index;
    for (i32 attempt = 0; attempt < 4; ++attempt) {
        config = v->FindConfig(3, port, search_key);
        if (config != NULL) {
            break;
        }
        if (++search_key == 4) {
            search_key = 0;
        }
    }
    if (config == NULL) {
        return 0;
    }
    v->InstallConfig(config, port, player_index, 1, player_index);
    return v->ResolveAuxiliaryConflicts(player_index, 4) ? 0 : 1;
}

i32 PC_INPUT_RUNTIME::SelectConfigurationKey(i32 key, i32 port) {
    return SelectConfiguration(port, key, key);
}

struct Unk_0051a720_s : PC_INPUT_RUNTIME {
    i32 Poll();
};

i32 Unk_0051a720_s::Poll() {
    return PollKeyboard();
}

extern "C" f32 PcInputAspectRatio(void);
extern "C" void PCByteCopy(void *destination, const void *source, u32 count);

// from lb1 legogame/unk_0051e910.cpp
i32 PC_INPUT_RUNTIME::UpdateMouse() {
    if (!(nu_keyboard_device_flags & 1) && !mouse_polled) {
        i32 button_count = nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons ? nu_keyboard_owner.mouse_buttons : 0;
        mouse_polled = 1;
        const PC_DI_MOUSE_STATE *state = nu_keyboard_owner.PollMouse();
        mouse.previous[0] = mouse.current[0];
        mouse.previous[1] = mouse.current[1];
        mouse.previous[2] = mouse.current[2];
        if (state != NULL) {
            f32 multiplier = (f32)devices[10].alternate_deadzone * 2.0f;
            multiplier *= multiplier;
            mouse.current[0] = state->axes[0];
            mouse.current[1] = state->axes[1];
            mouse.current[2] = state->axes[2];
            if (first_mouse) {
                first_mouse = 0;
                mouse.accumulated[0] = 0;
                mouse.previous[0] = mouse.current[0];
                mouse.accumulated[1] = 0;
                mouse.previous[1] = mouse.current[1];
                mouse.accumulated[2] = 0;
                mouse.previous[2] = mouse.current[2];
                mouse.position[0] = 0.5f;
                mouse.position[1] = 0.5f;
            }
            f32 change = mouse.current[0] - mouse.previous[0];
            if (change > 32767.0) {
                change -= 65536.0;
            }
            if (change < -32768.0f) {
                change += 65536.0;
            }
            mouse.delta[0] = multiplier * change;
            change = mouse.current[1] - mouse.previous[1];
            if (change > 32767.0) {
                change -= 65536.0;
            }
            if (change < -32768.0f) {
                change += 65536.0;
            }
            mouse.delta[1] = multiplier * change;
            change = mouse.current[2] - mouse.previous[2];
            if (change > 32767.0) {
                change -= 65536.0;
            }
            if (change < -32768.0f) {
                change += 65536.0;
            }
            mouse.delta[2] = change;
            mouse.accumulated[0] += mouse.delta[0] * 0.00390625;
            mouse.accumulated[1] += mouse.delta[1] * 0.00390625;
            mouse.accumulated[2] += mouse.delta[2];
            f32 reciprocal = 1.0f / PcInputAspectRatio();
            mouse.position[0] += mouse.delta[0] * reciprocal * 7.62939453125e-6;
            mouse.position[1] += mouse.delta[1] * 7.62939453125e-6;
            if (mouse.position[0] < 0.0f) {
                mouse.position[0] = 0.0f;
            } else if (mouse.position[0] > 1.0f) {
                mouse.position[0] = 1.0f;
            }
            if (mouse.position[1] < 0.0f) {
                mouse.position[1] = 0.0f;
            } else if (mouse.position[1] > 1.0f) {
                mouse.position[1] = 1.0f;
            }
            u32 previous = mbuttons;
            mbuttons = 0;
            for (i32 button = 0; button < button_count; ++button) {
                if (mouse.buttons[button]) {
                    mbuttons |= 1 << button;
                }
            }
            PcMousePressedMask = (mbuttons ^ previous) & mbuttons;
            memset(mouse.buttons, 0, 8);
            PCByteCopy(mouse.buttons, state->buttons, button_count);
            return 1;
        }
        memset(mouse.buttons, 0, sizeof(mouse.buttons));
        mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = mouse.delta[0] = mouse.delta[1] = mouse.delta[2] = 0.0f;
        mouse.previous[0] = mouse.current[0];
        mouse.previous[1] = mouse.current[1];
        mouse.previous[2] = mouse.current[2];
    }
    return 0;
}

// from lb1 legogame/unk_0051e910.cpp
u32 PC_INPUT_RUNTIME::MergeKeyMouseButton(i32 port, u32 buttons, i32 key, i32 mouse_button, i32 axis, i32 direction, u32 bit) {
    if (key >= 0 && g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + key]) {
        buttons |= bit;
    }
    if (mouse_button >= 0 && mouse.buttons[mouse_button]) {
        buttons |= bit;
    }
    if (axis >= 0) {
        if ((direction > 0 && mouse.delta[axis] > 0.0f) || (direction < 0 && mouse.delta[axis] < 0.0f)) {
            buttons |= bit;
        }
    }
    return buttons;
}

struct PcInputScanner : PC_INPUT_RUNTIME {
    void ScanDevices();
};

void PcInputScanner::ScanDevices() {
    i32 mouse_axes;
    i32 mouse_buttons;
    nu_keyboard_owner.GetMouseCaps(&mouse_axes, &mouse_buttons);
    mouse.scan_port = -1;
    PollKeyboard();
    UpdateMouse();
    unknown_66ce[0] = 1;
    for (i32 port = 0; port < 14; ++port) {
        if (mouse.scan_excluded & (1 << port)) {
            continue;
        }
        i32 valid = SampleDevice(port, &raw_sample);
        if ((u32)(port - 10) > 3 && !valid) {
            continue;
        }
        if ((u32)(port - 10) <= 3) {
            if (mouse.unknown_49 & 0x10) {
                for (i32 key = 0; key < nu_keyboard_owner.key_count; ++key) {
                    if (keyboard_state[key]) {
                        mouse.scan_kind = PC_BINDING_KEY;
                        mouse.scan_value = key;
                        mouse.scan_port = port;
                        port = 14;
                        break;
                    }
                }
            }
            if ((port == 10 || port == 12) && mouse_axes >= 2 && mouse_buttons >= 2) {
                if (mouse.unknown_49 & 8) {
                    for (i32 button = 0; button < 8; ++button) {
                        if (mouse.buttons[button]) {
                            mouse.scan_kind = PC_BINDING_MOUSE_BUTTON;
                            mouse.scan_value = button;
                            mouse.scan_port = port;
                            port = 14;
                            break;
                        }
                    }
                }
                if (mouse.unknown_49 & 4) {
                    i32 x = (i32)mouse.accumulated[0];
                    i32 y = (i32)mouse.accumulated[1];
                    i32 z = (i32)mouse.accumulated[2];
                    if (abs(x) > abs(y)) {
                        if (abs(x) > motion_threshold) {
                            mouse.scan_value = 0;
                            mouse.scan_kind = x > 0 ? PC_BINDING_MOUSE_AXIS : PC_BINDING_MOUSE_AXIS_REVERSED;
                            mouse.scan_port = port;
                            break;
                        }
                    } else if (abs(y) > motion_threshold) {
                        mouse.scan_value = 1;
                        mouse.scan_kind = y > 0 ? PC_BINDING_MOUSE_AXIS : PC_BINDING_MOUSE_AXIS_REVERSED;
                        mouse.scan_port = port;
                        break;
                    }
                    if (z) {
                        mouse.scan_value = 2;
                        mouse.scan_kind = z > 0 ? PC_BINDING_MOUSE_AXIS : PC_BINDING_MOUSE_AXIS_REVERSED;
                        mouse.scan_port = port;
                        break;
                    }
                }
            }
        } else {
            if (mouse.unknown_49 & 1) {
                for (i32 axis = 0; axis < 32; ++axis) {
                    if (raw_sample.axes[axis] > 16384) {
                        mouse.scan_kind = PC_BINDING_JOYSTICK_AXIS;
                        mouse.scan_value = axis;
                        mouse.scan_port = port;
                        port = 14;
                        break;
                    }
                    if (raw_sample.axes[axis] < -16384) {
                        mouse.scan_kind = PC_BINDING_JOYSTICK_AXIS_REVERSED;
                        mouse.scan_value = axis;
                        mouse.scan_port = port;
                        port = 14;
                        break;
                    }
                }
            }
            if (mouse.unknown_49 & 2) {
                for (i32 button = 0; button < devices[port].button_count; ++button) {
                    if (raw_sample.buttons[button]) {
                        mouse.scan_kind = PC_BINDING_JOYSTICK_BUTTON;
                        mouse.scan_value = button;
                        mouse.scan_port = port;
                        port = 14;
                        break;
                    }
                }
                for (i32 button = 128; button <= 131; ++button) {
                    if (raw_sample.buttons[button]) {
                        mouse.scan_kind = PC_BINDING_JOYSTICK_BUTTON;
                        mouse.scan_value = button;
                        mouse.scan_port = port;
                        port = 14;
                        break;
                    }
                }
            }
        }
    }
    if (mouse.scan_skip_active) {
        if (mouse.scan_cooldown) {
            --mouse.scan_cooldown;
            if (mouse.scan_port >= 0) {
                mouse.scan_cooldown = 5;
            }
            mouse.scan_port = -1;
        } else if (mouse.scan_port >= 0) {
            mouse.scan_cooldown = 5;
        }
    } else {
        mouse.scan_cooldown = 0;
    }
}

// from lb1 batman/unk_0051e8d0.cpp
u32 PC_INPUT_RUNTIME::fun_006d4a80(i32 port, u32 buttons) {
    if (port >= 10 && port <= 13) {
        buttons = 0;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x1c]) {
        buttons |= 0x40;
    }
    if (mouse.buttons[0]) {
        buttons |= 0x40;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x9c]) {
        buttons |= 0x40;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x39]) {
        buttons |= 0x40;
    }
    if (mouse.buttons[2]) {
        buttons |= 0x40;
    }
    if (!suppress_key_1) {
        if (port >= 10 && port <= 13) {
            buttons &= ~0x800;
        }
        if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 1]) {
            buttons |= 0x20;
        }
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xe]) {
        buttons |= 0x20;
    }
    if (mouse.buttons[1]) {
        buttons |= 0x20;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x3b]) {
        buttons |= 0x80;
    }
    u32 result = buttons;
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x3c]) {
        result |= 0x10;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xcd]) {
        result |= 0x2000;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xcb]) {
        result |= 0x8000;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xd0]) {
        result |= 0x4000;
    }
    if (mouse.delta[2] < 0.0f) {
        result |= 0x4000;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xc8]) {
        result |= 0x1000;
    }
    if (mouse.delta[2] > 0.0f) {
        result |= 0x1000;
    }
    return result;
}

// from lb1 batman/unk_0051e8d0.cpp
i32 PC_INPUT_RUNTIME::ButtonNameDefault(i32 device, i32 button, char *destination, i32 custom, i32 custom_index) {
    return ((InputRemapClass *)this)->MakeCtrlStringEx(device, button, destination, custom, custom_index, 1, 1, "()");
}

// from lb1 batman/unk_0051e8d0.cpp
void PC_INPUT_RUNTIME::AddInputRecord(i32 a, i32 b, i32 c, u16 d) {
    if (shutdown_state < 32) {
        ((PC_INPUT_RUNTIME_CMDVIEW *)this)->InsertInputRecord(shutdown_state, a, b, c, d);
        shutdown_state++;
    }
}

// from lb1 batman/unk_0051e8d0.cpp
void NuKeyboardOwner::Shutdown() {
    if (g_inputRemap == NULL) {
        return;
    }
    PC_INPUT_DEVICE *devices = ((PC_INPUT_RUNTIME *)g_inputRemap)->devices;
    if (device != NULL) {
        device->Unacquire();
        if (device != NULL) {
            device->Release();
            device = NULL;
        }
    }
    for (u16 index = 10; index < 14; ++index) {
        devices[index].device = NULL;
    }
    for (i32 index = 4; index < 14; ++index) {
        if (devices[index].device != NULL) {
            devices[index].device->Unacquire();
            if (devices[index].device != NULL) {
                devices[index].device->Release();
                devices[index].device = NULL;
            }
        }
        devices[index].kind = 0;
        devices[index].capabilities_valid = 0;
    }
    if (mouse != NULL) {
        mouse->Unacquire();
        mouse->Release();
        mouse = NULL;
    }
    if (factory != NULL) {
        factory->Release();
        factory = NULL;
    }
    PC_INPUT_RUNTIME *released = (PC_INPUT_RUNTIME *)g_inputRemap;
    if (released != NULL) {
        released->shutdown_state = 0;
        ::operator delete(released);
    }
}

extern char g_pcInputName[];

class InputRemapClass;

// static in saga-pc too; also used by the PCSettingsManager code further down
static InputRemapClass *g_inputRemap = 0;

extern "C" char *TextInputActionLabel(int pad, int ctrl, int a3, int a4) {
    g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
    return g_pcInputName;
}

extern "C" void NuKeyboardRead(void) {
    nu_input_state->PollKeyboard();
}

extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
    InputRemapClass *remap = g_inputRemap;
    if (pad < 0) {
        pad = 0;
    }
    pad = NuPadGetPort(pad);
    if (ctrl >= 0) {
        return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
    }
    *out = 0;
    return 0;
}

extern "C" u8 PcInput_SafeGetMapping(i32 port, i32 key, i32 auxiliary_index) {
    return nu_input_state->SelectConfiguration(port, key, auxiliary_index);
}

// from lb1 legogame/unk_0051e910.cpp
void PcInput_Call520220(i32 a, i32 b) {
    ((Unk0051a640View *)g_inputRemap)->Fn(a, b);
}

// from lb1 batman/unk_0051e8d0.cpp
void PC_INPUT_RUNTIME::InitializeDefaultRecords() {
    ResetInputRecords();
    AddInputRecord(1, 0, -1, 0);
    AddInputRecord(2, 0, -1, 0);
    AddInputRecord(1, 1, -1, 0);
    AddInputRecord(2, 1, -1, 0);
    AddInputRecord(1, 2, -1, 0);
    AddInputRecord(2, 2, -1, 0);
    AddInputRecord(1, 3, -1, 0);
    AddInputRecord(2, 3, -1, 0);
    AddInputRecord(3, -1, 12, 0);
    AddInputRecord(3, -1, 13, 0);
    AddInputRecord(3, -1, 14, 0);
    AddInputRecord(3, -1, 15, 0);
    AddInputRecord(3, -1, 4, 0);
    AddInputRecord(3, -1, 5, 0);
    AddInputRecord(3, -1, 6, 0);
    AddInputRecord(3, -1, 7, 0);
    AddInputRecord(2, 4, 2, 0);
    AddInputRecord(2, 5, 0, 0);
    AddInputRecord(2, 6, 3, 0);
    AddInputRecord(2, 7, 1, 0);
    AddInputRecord(3, -1, 9, 0);
    AddInputRecord(3, -1, 10, 0);
    AddInputRecord(3, -1, 8, 0);
    AddInputRecord(3, -1, 11, 0);
}

i32 PC_INPUT_RUNTIME::HasConfig(i32 port, u8 mask) {
    return FindConfig(mask, port, 0) != NULL;
}

extern u8 PcInputWriteConfigData;
extern u8 PcInputWriteConfigText;

// from lb1 batman/unk_0051e8d0.cpp
void PC_INPUT_RUNTIME::WriteConfiguration(PC_INPUT_CONFIG *records, i32 count, const char *directory) {
    if (PcWindowOptions.unknown_408 == 0) {
        char path[1024];
        i32 i;
        NuStrCpy(path, directory);
        NuStrCat(path, "Mappings.dat");
        FILE *file = (FILE *)PcOpenPlatformFile(path, "", 0, "wb");
        if (file != 0) {
            i = 0x4d415056;
            fwrite(&i, 4, 1, file);
            i = 18;
            fwrite(&i, 4, 1, file);
            fwrite(records, count * sizeof(*records), 1, file);
            fclose(file);
        }
        for (i = 0; i < count; ++i) {
            if (records[i].name[0]) {
                if (PcInputWriteConfigText) {
                    WriteConfigText(directory, &records[i]);
                }
                if (PcInputWriteConfigData) {
                    ((PcInputConfigWriter *)this)->WriteConfigData(directory, &records[i]);
                }
            }
        }
    }
}

struct Unk522be0View {
    void FUN_0051b610(KNOWNJOYPADMAPPINGS *records, i32 count, char *directory);
};

struct PCSettingsManager {
    i32 file_version;
    char path[0x400];
    const char *p404;
    u8 f408;
    u8 gap409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 gap429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 gap43a[0x43c - 0x43a];
    i32 f43c;
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 gap44d[0x450 - 0x44d];
    bool invert_y;
    bool vibration;
    bool f452;
    bool bloom_enabled;
    bool f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457[0x458 - 0x457];
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    u8 f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool ssaoenabled;
    u8 f475;
    bool allow_vendor_extensions;
    u8 f477;
    u8 f478;
    PCSettingsManager();
    void FUN_00524140();
    void FUN_00524330();
    void SetV(i32 v);
    void SetFlag(bool v);
    void Validate();
    void FUN_00524d80(const char *a, bool b, u8 c);
    void FUN_00524df0();
    static void xReadFileVersion(nufpar_s *parser);
    static void xReadScreenWidth(nufpar_s *parser);
    static void xReadScreenHeight(nufpar_s *parser);
    static void xReadWindowWidth(nufpar_s *parser);
    static void xReadWindowHeight(nufpar_s *parser);
    static void xReadWindowLeft(nufpar_s *parser);
    static void xReadWindowTop(nufpar_s *parser);
    static void xReadScreenRefreshRate(nufpar_s *parser);
    static void xReadVerticalSync(nufpar_s *parser);
    static void xReadFSAA(nufpar_s *parser);
    static void xReadWidescreen(nufpar_s *parser);
    static void xReadTextureQuality(nufpar_s *parser);
    static void xReadForceMultithreadedD3D(nufpar_s *parser);
    static void xReadIgnoreVendorPresets(nufpar_s *parser);
    static void xReadSFXVolume(nufpar_s *parser);
    static void xReadMusicVolume(nufpar_s *parser);
    static void xReadMasterVolume(nufpar_s *parser);
    static void xReadMusicEnabled(nufpar_s *parser);
    static void xReadMouseSensitivity(nufpar_s *parser);
    static void xReadInvertY(nufpar_s *parser);
    static void xReadVibration(nufpar_s *parser);
    static void xReadBloomEnabled(nufpar_s *parser);
    static void xReadDofEnabled(nufpar_s *parser);
    static void xReadDesiredShadowMethod(nufpar_s *parser);
    static void xReadShadowsEnabled(nufpar_s *parser);
    static void xReadDesiredDynamicLightQuality(nufpar_s *parser);
    static void xReadSpeedBlurEnabled(nufpar_s *parser);
    static void xReadProcessColourEnabled(nufpar_s *parser);
    static void xReadEdgeAAEnabled(nufpar_s *parser);
    static void xReadSSAOEnabled(nufpar_s *parser);
    static void xReadAllowVendorExtensions(nufpar_s *parser);
    static void xReadUseHires(nufpar_s *parser);
    static void xReadUseHiresPending(nufpar_s *parser);
    static void xReadForceShaderModel(nufpar_s *parser);
};

extern PCSettingsManager g_PCSettings;
extern u8 g_unk009cff50;

void PC_INPUT_RUNTIME::SaveConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    WriteConfiguration(primary, 64, directory);
}

struct DiInstance {
    u32 size;
    GUID instance;
    GUID product;
    u32 device_type;
    char instance_name[260];
    char product_name[260];
};

struct DiCaps {
    u32 size;
    u32 flags;
    u32 device_type;
    u32 axes;
    u32 buttons;
    u32 povs;
    u32 rest[5];
};

// IDirectInputDevice8A and IDirectInput8A, in vtable order.
struct DiDevice {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0;
    virtual i32 __stdcall GetCapabilities(DiCaps *caps) = 0;
    virtual i32 __stdcall EnumObjects(void *callback, void *ref, u32 flags) = 0;
    virtual i32 __stdcall GetProperty(const GUID &property, void *header) = 0;
    virtual i32 __stdcall SetProperty(const GUID &property, const void *header) = 0;
    virtual i32 __stdcall Acquire() = 0;
    virtual i32 __stdcall Unacquire() = 0;
    virtual i32 __stdcall GetDeviceState(u32 size, void *data) = 0;
    virtual i32 __stdcall GetDeviceData(u32 size, void *data, u32 *count, u32 flags) = 0;
    virtual i32 __stdcall SetDataFormat(const void *format) = 0;
    virtual i32 __stdcall SetEventNotification(void *event) = 0;
    virtual i32 __stdcall SetCooperativeLevel(void *window, u32 flags) = 0;
};

extern i32 PcXInputDeviceCount;

struct XICapsView {
    char pad0[4];
    u16 buttons;
    char pad1[10];
    u16 motor_left;
    u16 motor_right;
};

struct XIRecordView {
    char pad0[8];
    u32 Data1;
    char pad1[0x18 - 0xc];
    i16 button_count;
    u8 axis_count;
    u8 pov_count;
    char pad2[4];
    u32 left_trigger;
    u32 right_trigger;
};

struct XIRuntimeView {
    void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
    void FUN_0051da90(i16 *x, i16 *y);
};

struct DiFactory {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0;
    virtual i32 __stdcall CreateDevice(const GUID &guid, DiDevice **device, void *outer) = 0;
    virtual i32 __stdcall EnumDevices(u32 device_class, i32(__stdcall *callback)(const DiInstance *, void *), void *context, u32 flags) = 0;
};
struct _DIDATAFORMAT;
extern "C" const struct _DIDATAFORMAT c_dfDIJoystick2;
extern HWND g_hwnd;
extern "C" const GUID GUID_SysKeyboard;
extern "C" const struct _DIDATAFORMAT c_dfDIKeyboard;

i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused);

struct BindCfgView {
    u8 pad0[0x6578 - 0x0];
    i32 preferred_key;
    void BindPreferredConfig(i32 mask, i32 port);
};

// from lb1 legogame/unk_0051e910.cpp
void BindCfgView::BindPreferredConfig(i32 mask, i32 port) {
    PC_INPUT_RUNTIME *runtime = (PC_INPUT_RUNTIME *)this;
    PC_INPUT_CONFIG *config = runtime->FindConfig((u8)mask, port, preferred_key);
    if (!config) {
        config = runtime->FindConfig((u8)mask, port, -1);
    }
    if (config) {
        runtime->InstallConfig(config, port, config->key, 0, 0);
    }
}

// from lb1 batman/unk_0051e8d0.cpp
i32 __stdcall DIEnumDevicesCallback(const DiInstance *instance, void *unused) {
    PC_INPUT_RUNTIME *state = (PC_INPUT_RUNTIME *)g_inputRemap;
    PC_INPUT_DEVICE *devices = state->devices;
    DiDevice *device;
    if (IsXInputProduct(&instance->product)) {
        PcInputSelectedPort = PcXInputDeviceCount;
        i32 port = PcInputSelectedPort;
        devices[port].product = instance->product;
        i32 length = (i32)strlen(instance->product_name);
        if (length > 63) {
            length = 63;
        }
        memset(devices[port].name, 0, 63);
        NuMemCpy(devices[port].name, instance->product_name, length);
        devices[port].kind = PC_INPUT_DEVICE_XINPUT;
        devices[port].capabilities_valid = 0;
        devices[port].deadzone = 64;
        PC_XINPUT_CAPABILITIES capabilities;
        if (XInputGetCapabilities(port, 1, (XINPUT_CAPABILITIES *)&capabilities) == 0) {
            state->InitXInputCaps(&capabilities, &devices[port]);
            if (devices[port].button_count == 10 && devices[port].axis_count == 5 && devices[port].pov_count == 1) {
                devices[port].product.Data1 = 0x028e045e;
            }
        }
        PC_INPUT_CONFIG *config = state->FindConfig(7, port, state->preferred_key);
        if (!config) {
            config = state->FindConfig(7, port, -1);
        }
        if (config) {
            state->InstallConfig(config, port, config->key, 0, 0);
        }
        ++PcXInputDeviceCount;
        return 1;
    }
    u32 type = (u8)instance->device_type;
    DiFactory *factory = (DiFactory *)nu_keyboard_owner.GetFactory();
    if (type != 19) {
        if (type - 20 > 1) {
            return 1;
        }
        if (factory->CreateDevice(instance->instance, &device, NULL) < 0) {
            return 1;
        }
        i32 port;
        for (port = 4; port < 10; ++port) {
            if (devices[port].kind == PC_INPUT_DEVICE_NONE) {
                if (PcInputSelectedPort == -1) {
                    PcInputSelectedPort = port;
                }
                DiCaps caps;
                caps.size = sizeof(caps);
                devices[port].capabilities_valid = device->GetCapabilities(&caps) == 0;
                devices[port].button_count = (i8)caps.buttons;
                devices[port].pov_count = (u8)caps.povs;
                devices[port].axis_count = (u8)caps.axes;
                devices[port].device = (NuKeyboardDevice *)device;
                devices[port].deadzone = 32;
                devices[port].kind = PC_INPUT_DEVICE_DIRECTINPUT;
                devices[port].config_dirty = 1;
                devices[port].product = instance->product;
                i32 length = (i32)strlen(instance->product_name);
                if (length > 63) {
                    length = 63;
                }
                memset(devices[port].name, 0, 63);
                NuMemCpy(devices[port].name, instance->product_name, length);
                device->SetDataFormat(&c_dfDIJoystick2);
                device->SetCooperativeLevel(g_hwnd, 9);
                device->Acquire();
                ConfigureJoystickRanges((NuKeyboardDevice *)device);
                state->BindPreferredConfig(7, port);
                ++nu_keyboard_owner.device_count;
                break;
            }
        }
        return 1;
    }
    if (factory->CreateDevice(GUID_SysKeyboard, (DiDevice **)&nu_keyboard_owner.device, NULL) != 0) {
        return 1;
    }
    PcKeyboardCapabilities.size = sizeof(PcKeyboardCapabilities);
    nu_keyboard_owner.device->SetCooperativeLevel(g_hwnd, 22);
    nu_keyboard_owner.device->SetDataFormat((const PC_DI_DATA_FORMAT *)&c_dfDIKeyboard);
    nu_keyboard_owner.device->Acquire();
    nu_keyboard_owner.device->GetCapabilities(&PcKeyboardCapabilities);
    state->InitKeyboardProfiles();
    devices[10].device = nu_keyboard_owner.device;
    devices[10].button_count = (i16)PcKeyboardCapabilities.buttons;
    devices[12].device = nu_keyboard_owner.device;
    devices[12].button_count = (i16)PcKeyboardCapabilities.buttons;
    devices[11].device = nu_keyboard_owner.device;
    devices[11].button_count = (i16)PcKeyboardCapabilities.buttons;
    devices[13].device = nu_keyboard_owner.device;
    devices[13].button_count = (i16)PcKeyboardCapabilities.buttons;
    nu_keyboard_owner.key_count = 256;
    return 1;
}

// from lb1 batman/unk_0051e8d0.cpp
void PC_INPUT_RUNTIME::InitKeyboardProfiles() {
    PC_INPUT_CONFIG *config;
    NuStrCpy(devices[10].name, "KeyboardMouse1");
    devices[10].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE1;
    devices[10].product.Data1 = 1;
    devices[10].config_dirty = 1;
    devices[10].capabilities_valid = 1;
    devices[10].button_count = 255;
    config = FindConfig(3, 10, preferred_key);
    if (!config) {
        config = FindConfig(3, 10, -1);
    }
    if (config) {
        InstallConfig(config, 10, config->key, 0, 0);
    }
    devices[11].device = nu_keyboard_owner.device;
    NuStrCpy(devices[11].name, "Keyboard1");
    devices[11].kind = PC_INPUT_DEVICE_KEYBOARD1;
    devices[11].product.Data1 = 3;
    devices[11].config_dirty = 1;
    devices[11].capabilities_valid = 1;
    devices[11].button_count = 255;
    config = FindConfig(3, 11, preferred_key);
    if (!config) {
        config = FindConfig(3, 11, -1);
    }
    if (config) {
        InstallConfig(config, 11, config->key, 0, 0);
    }
    NuStrCpy(devices[12].name, "KeyboardMouse2");
    devices[12].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE2;
    devices[12].product.Data1 = 2;
    devices[12].config_dirty = 1;
    devices[12].capabilities_valid = 1;
    devices[12].button_count = 255;
    config = FindConfig(3, 12, preferred_key);
    if (!config) {
        config = FindConfig(3, 12, -1);
    }
    if (config) {
        InstallConfig(config, 12, config->key, 0, 0);
    }
    devices[13].device = nu_keyboard_owner.device;
    NuStrCpy(devices[13].name, "Keyboard2");
    devices[13].kind = PC_INPUT_DEVICE_KEYBOARD2;
    devices[13].product.Data1 = 4;
    devices[13].config_dirty = 1;
    devices[13].capabilities_valid = 1;
    devices[13].button_count = 255;
    config = FindConfig(3, 13, preferred_key);
    if (!config) {
        config = FindConfig(3, 13, -1);
    }
    if (config) {
        InstallConfig(config, 13, config->key, 0, 0);
    }
}

struct RsCom;

struct RsVt {
    char p0[8];
    void(__stdcall *release)(RsCom *);
    char p1[0x10 - 0xc];
    void(__stdcall *enum_devices)(RsCom *, u32, void *, void *, u32);
    char p2[0x20 - 0x14];
    void(__stdcall *unacquire)(RsCom *);
};

struct RsCom {
    RsVt *methods;
};

struct RsOwner {
    char p0[0xc];
    i32 device_count;
    char p1[0x30 - 0x10];
    DiFactory *factory;
    void RescanDevices();
};

struct RsDevice {
    i32 kind;
    RsCom *device;
    u8 pad8[0x29 - 0x8];
    u8 config_dirty;
    char p3[2];
    u8 capabilities_valid;
    char p2[0x17c - 0x2e];
    u8 pad17b[0x17c - 0x17b];
};

struct RsRuntime {
    u8 pad0[0x4e2c - 0x0];
    RsDevice devices[14];
};

// from lb1 legogame/unk_0051e910.cpp
void RsOwner::RescanDevices() {
    RsDevice *devices = ((RsRuntime *)g_inputRemap)->devices;
    RsRuntime *runtime = (RsRuntime *)g_inputRemap;
    device_count = 0;
    PcXInputDeviceCount = 0;
    for (i32 port = 0; port < 4; ++port) {
        u32 caps[5];
        RsDevice *record = &devices[port];
        if (XInputGetCapabilities(port, 1, (XINPUT_CAPABILITIES *)caps) == 0) {
            record->capabilities_valid = 1;
            ((XIRuntimeView *)runtime)->InitXInputCaps((XICapsView *)caps, (XIRecordView *)record);
            record->config_dirty = 1;
            ++device_count;
        } else {
            record->kind = 0;
            record->capabilities_valid = 0;
            record->device = NULL;
        }
    }
    for (i32 port = 4; port < 10; ++port) {
        RsDevice *record = &devices[port];
        if (record->device != NULL) {
            record->device->methods->unacquire(record->device);
            if (record->device != NULL) {
                record->device->methods->release(record->device);
                record->device = NULL;
            }
        }
        record->kind = 0;
        record->capabilities_valid = 0;
    }
    if (((RsCom *)nu_keyboard_owner.device) != NULL) {
        ((RsCom *)nu_keyboard_owner.device)->methods->unacquire(((RsCom *)nu_keyboard_owner.device));
        if (((RsCom *)nu_keyboard_owner.device) != NULL) {
            ((RsCom *)nu_keyboard_owner.device)->methods->release(((RsCom *)nu_keyboard_owner.device));
            nu_keyboard_owner.device = NULL;
        }
        for (i32 port = 10; port < 14; ++port) {
            devices[port].device = NULL;
            devices[port].kind = 0;
            devices[port].capabilities_valid = 0;
        }
    }
    device_count = 0;
    PcXInputDeviceCount = 0;
    factory->EnumDevices(3, DIEnumDevicesCallback, NULL, 1);
    factory->EnumDevices(2, DIEnumDevicesCallback, NULL, 1);
    factory->EnumDevices(4, DIEnumDevicesCallback, NULL, 1);
}

extern "C" void PcInputSavePlayerConfig(i32 player) {
    PC_INPUT_RUNTIME *state = nu_input_state;
    PC_INPUT_CONFIG config;
    i32 port = NuPadGetPort(player);
    state->ExportConfig(port, &config, 0, 0, 0);
    state->PromoteConfig(state->primary, 64, &config);
    state->SaveConfiguration();
}

extern i32 SoundVoiceEnabledGate;

i32 PC_INPUT_RUNTIME::ReadSample(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                                 i32 *flags) {
    i32 valid = 0;
    if (port >= 10 && port <= 13 && !devices[port].action_keys_active) {
        return 0;
    }
    if (!keyboard_polled) {
        if (nu_keyboard_owner.rescan_count > 0) {
            nu_keyboard_owner.rescan_timer = (f32)((f64)nu_keyboard_owner.rescan_timer - NuTimeGetFrameTime());
            if (nu_keyboard_owner.rescan_timer <= 0.0f) {
                nu_keyboard_owner.rescan_timer += nu_keyboard_owner.rescan_interval;
                --nu_keyboard_owner.rescan_count;
                nu_keyboard_owner.RescanDevices();
            }
        }
        PollKeyboard();
    }
    UpdateMouse();
    if (port == 0) {
        if (unknown_6607 && unknown_6580 == 0) {
            unknown_6607 = 0;
        }
        unknown_6580 = 0;
        if (unknown_66ce[0] != unknown_66ce[1]) {
            mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = 0.0f;
        }
        unknown_66ce[1] = unknown_66ce[0];
        unknown_66ce[0] = 0;
        if (mouse.clear_end) {
            mouse.clear_end = 0;
            ((PcInputScanner *)this)->ScanDevices();
        } else {
            mouse.scan_port = -1;
        }
    }
    PC_INPUT_SAMPLE *sample = &devices[port].sample;
    if (!(read_mask & (1 << port))) {
        read_mask |= 1 << port;
        valid = SampleDevice(port, &raw_sample);
        TranslateBindings(port, sample, valid, &raw_sample, &mouse, &keyboard_state);
        if ((port == 10 || port == 12) && !keyboard_ui_override) {
            ApplyMouseAxis(sample);
        }
        if (!mouse.clear_end && keyboard_ui_override) {
            if (port >= 10 && port <= 13) {
                sample->buttons = 0;
            }
            i32 player = TextInputLastDeviceIndex;
            i32 linked = NuPadGetPort(player);

            if (port == linked || (linked == -1 && (port >= 10 && port <= 13))) {
                sample->buttons = fun_006d4a80(port, sample->buttons);
            }
        }
    }
    if (!(nu_keyboard_device_flags & 4) && SoundVoiceEnabledGate) {
        *lx = sample->analog[0];
        *ly = sample->analog[1];
        *rx = sample->analog[2];
        *ry = sample->analog[3];
        *l1 = sample->analog[4];
        *l2 = sample->analog[5];
        *r1 = sample->analog[6];
        *r2 = sample->analog[7];
        *buttons = sample->buttons;
    } else {
        *lx = 0x80;
        *ly = 0x80;
        *rx = 0x80;
        *ry = 0x80;
        *l1 = 0x80;
        *l2 = 0x80;
        *r1 = 0x80;
        *r2 = 0x80;
        *buttons = 0;
    }
    if (unknown_6607) {
        if (*buttons) {
            unknown_6580 |= 1 << port;
        }
        if (port == 0 && (nu_keyboard_key_index || mbuttons)) {
            unknown_6580 |= 0x400;
        }
        *buttons = 0;
    }
    *unknown = 0;
    *flags = 0;
    return valid;
}

PC_INPUT_RUNTIME::PC_INPUT_RUNTIME() {
    memset(devices, 0, sizeof(devices));
    memset(primary, 0, sizeof(primary));
    memset(secondary, 0, sizeof(secondary));
    memset(&mouse, 0, 0x48);
    keyboard_state = NULL;
    memset(&raw_sample, 0, sizeof(raw_sample));
    ResetInputRecords();
    InitConfiguration();
    pending_binding = -1;
    first_mouse = 1;
    mouse.clear_end = 0;
    unknown_6607 = 0;
    unknown_6580 = 0;
    mouse.scan_cooldown = 0;

    keyboard_ui_override = 0;
    preferred_key = 0;
    mouse.custom_bindings_active = 0;
    suppress_key_1 = 0;
    blocked_keys[0] = '\xff';
    captured_port = -1;
    ClearResetPairs();
    ramp_seconds = 0.1f;
    axis_threshold = 0x1fff;
    motion_threshold = 32;
    read_mask = 0;
    keyboard_polled = 0;
    mouse_polled = 0;
    mouse_ui_override = 0;
    InitializeDefaultRecords();
    if (PcInputStateInitializedCallback) {
        PcInputStateInitializedCallback(this);
    }
    InitKeyboardProfiles();
    switch (NuLanguageGet()) {
        case 2:
            TextInputAlternateLabels = &TextInputLabelsEnglish;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 5:
            TextInputAlternateLabels = &TextInputLabelsFrench;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 7:
            TextInputAlternateLabels = &TextInputLabelsItalian;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 4:
            TextInputAlternateLabels = &TextInputLabelsGerman;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 6:
            TextInputAlternateLabels = &TextInputLabelsSpanish;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 10:
            TextInputAlternateLabels = &TextInputLabelsDanish;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 17:
            TextInputAlternateLabels = &TextInputLabelsRussian;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 16:
            TextInputAlternateLabels = &TextInputLabelsPolish;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 15:
            TextInputAlternateLabels = &TextInputLabelsCzech;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        case 18:
            TextInputAlternateLabels = &TextInputLabelsEnglish;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
        default:
            TextInputAlternateLabels = &TextInputLabelsEnglish;
            TextInputDefaultLabels = &TextInputLabelsShort;
            break;
    }
}

extern "C" const GUID IID_IDirectInput8A;
extern "C" const GUID GUID_SysMouse;
extern "C" const struct _DIDATAFORMAT c_dfDIMouse2;

// from lb1 batman/unk_0051e8d0.cpp
void NuKeyboardOwner::Setup(HWND window, HINSTANCE instance) {
    DirectInput8Create(instance, 0x800, IID_IDirectInput8A, (void **)&factory, NULL);
    factory->CreateDevice(GUID_SysMouse, &mouse, NULL);
    {
        PC_DI_CAPS capabilities;
        capabilities.size = sizeof(capabilities);
        mouse->GetCapabilities(&capabilities);
        if (capabilities.flags & 1) {
            mouse_axes = capabilities.axes;
            mouse_buttons = capabilities.buttons;
            mouse->SetCooperativeLevel(window, 5);
            mouse->SetDataFormat((const PC_DI_DATA_FORMAT *)&c_dfDIMouse2);
            PC_DI_PROPERTY property;
            property.header.header_size = 16;
            property.header.size = sizeof(property);
            property.header.how = 0;
            property.header.object = 0;
            property.data = 0;
            mouse->SetProperty(*(const GUID *)2, &property.header);
            property.header.size = sizeof(property);
            property.header.header_size = 16;
            property.header.object = 0;
            property.header.how = 0;
            property.data = 16;
            mouse->SetProperty(*(const GUID *)1, &property.header);
            mouse->Acquire();
        } else {
            mouse_axes = 0;
            mouse_buttons = 0;
        }
    }
    g_inputRemap = (InputRemapClass *)(new PC_INPUT_RUNTIME);
    PcInput_EnableKeyboards(NULL, 0);
    device_count = 0;
    PcXInputDeviceCount = 0;
    ((DiFactory *)factory)->EnumDevices(3, DIEnumDevicesCallback, NULL, 1);
    ((DiFactory *)factory)->EnumDevices(2, DIEnumDevicesCallback, NULL, 1);
    ((DiFactory *)factory)->EnumDevices(4, DIEnumDevicesCallback, NULL, 1);
    nu_keyboard_owner.rescan_interval = 0.2f;
    nu_keyboard_owner.rescan_timer = 0.2f;
    PcInputSelectedPort = -1;
    nu_keyboard_owner.rescan_count = 3;
}

// from lb1 batman/unk_0051e8d0.cpp
void PC_INPUT_RUNTIME::AutoConfigurePads(i32 count) {
    i32 device = 0;
    for (i32 pad = 0; pad < count; ++pad) {
        for (; device < 14; ++device) {
            if (devices[device].kind != 0 && (device < 10 || device > 13 || devices[device].action_keys_active)) {
                {
                    NuPadMapPlayerToPort(pad, device);
                    NuPadSetConnected(device, 1);
                    PC_INPUT_CONFIG *config = FindConfig(7, device, preferred_key);
                    if (!config) {
                        config = FindConfig(7, device, -1);
                    }
                    if (config) {
                        InstallConfig(config, device, config->key, 0, 0);
                    }
                }
                ++device;
                break;
            }
        }
    }
}

struct PadAutoCfgRuntime {
    u8 gap0[0x4e2c - 0x0];

    struct Dev {
        i32 kind;
        char pad4[0x28 - 4];
        u8 action_keys_active;
        char pad29[0x17c - 0x29];
    } devices[14];

    u8 pad62f4[0x6578 - 0x62f4];
    i32 preferred_key;
    void AutoConfigurePads(i32 count);
};

void NuPadSetConnected(int pad, char connected);

extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                                i32 *flags) {
    if (nu_input_state != NULL) {
        return nu_input_state->ReadSample(port, lx, ly, rx, ry, l1, l2, r1, r2, buttons, unknown, flags);
    }
    return 0;
}
