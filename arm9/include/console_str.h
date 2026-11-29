/***********************************************************/
/* This source is part of SNEmulDS                         */
/* ------------------------------------------------------- */
/* (c) 1997-1999, 2006-2007 archeide, All rights reserved. */
/***********************************************************/
/*
This program is free software; you can redistribute it and/or 
modify it under the terms of the GNU General Public License as 
published by the Free Software Foundation; either version 2 of 
the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, 
but WITHOUT ANY WARRANTY; without even the implied warranty of 
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the 
GNU General Public License for more details.
*/

#define IDS_INITIALIZATION	0
#define IDS_FS_FAILED		1
#define IDS_FS_SUCCESS		2

#define IDS_OK				10
#define IDS_CANCEL			11
#define IDS_APPLY			12
#define IDS_SAVE			13

#define IDS_SELECT_ROM		20
#define IDS_LOAD_STATE		21
#define IDS_SAVE_STATE		22
#define IDS_OPTIONS			23
#define IDS_JUKEBOX			24
#define IDS_ADVANCED		25

#define IDS_RESET			27
#define IDS_SAVE_SRAM		28

#define IDS_SOUND			30

#define IDS_SPEED			32

#define IDS_SCREEN			36
#define IDS_LAYERS			37

#define IDS_HACKS			38

#define IDS_HUD				44
#define IDS_YSCROLL			49
#define IDS_SCALING			54
#define IDS_HUD_LAYERS		58

#define IDS_LAYERS_TITLE	60

#define IDS_LAYERS_HELP		62
#define IDS_AUTO_ORDER		65
#define IDS_LAYER			66
#define IDS_SPRITES			67

#define IDS_OFF				69
#define IDS_DIGIT			70

#define IDS_CHECK			80
#define IDS_AUTO_SRAM		82

#define IDS_USE_MEM_PACK	85

#define IDS_TITLE			90
#define IDS_SIZE			91
#define IDS_ROM_TYPE		92
#define IDS_COUNTRY			93

#define IDS_GFX_CONFIG		96
#define IDS_PRIO_PER_TILE	97

#define IDS_NONE			98
#define IDS_BG1				99
#define IDS_BG2				100

#define IDS_BLOCK_PRIO		101

#define IDS_GC_ON			102
#define IDS_GC_OFF			103

#define IDS_BLANK_TILE		104
#define IDS_FIX_GRAPHICS	105
#define IDS_GC_BG			106
#define IDS_GC_BG_LOW		107
#define IDS_GC_SPRITES		108
#define IDS_RESETCFG		109

#define IDS_GBA_MACRO_MODE		111

#define IDS_CAM_MENU	112
#define IDS_CAM_SELECT	113
#define IDS_CAM_FOLLOW	114
#define IDS_CAM_LOST	115
#define IDS_CAM_LOST_FREEZE	116
#define IDS_CAM_LOST_RETURN	117
#define IDS_CAM_SELECTED	118
#define IDS_CAM_NONE	119
#define IDS_CAM_KEYS_MOVE	120
#define IDS_CAM_KEYS_CONFIRM	121
#define IDS_CAM_NO_SPRITES	122
#define IDS_CAM_NEEDS_NO_SCALING	123
#define IDS_SETTINGS_SAVED	124
#define IDS_SETTINGS_SAVE_ERROR	125
#define IDS_CAM_MOTION	126
#define IDS_CAM_SMOOTH	127
#define IDS_CAM_INSTANT	128
#define IDS_ANCHOR_MENU	129
#define IDS_ANCHOR_EDIT	130
#define IDS_ANCHOR_ENABLE	131
#define IDS_ANCHOR_CLEAR	132
#define IDS_ANCHOR_COUNT	133
#define IDS_ANCHOR_NOTE	134
#define IDS_ANCHOR_T_CHOOSE	135
#define IDS_ANCHOR_T_MOVE	136
#define IDS_ANCHOR_T_IN_GROUP	137
#define IDS_ANCHOR_T_OFFSET	138
#define IDS_ANCHOR_T_DPAD	139
#define IDS_ANCHOR_T_RESET	140
#define IDS_ANCHOR_T_NO_SPRITES	141
#define IDS_ANCHOR_T_FULL	142
#define IDS_ANCHOR_T_FREE	143
#define IDS_ANCHOR_T_ANCHORED	144
#define IDS_ANCHOR_T_CHANGE	145
#define IDS_ANCHOR_T_TOGGLE	146
#define IDS_ANCHOR_T_END	147
#define IDS_WAIT_SKIP	148	//followed by its 3 values
#define IDS_ANCHOR_T_RANGE_EXACT	152
#define IDS_ANCHOR_T_RANGE_PIXELS	153
#define IDS_ANCHOR_T_RANGE_ANY	154
#define IDS_SPEED_LIMIT	155
#define IDS_LAYER_ANCHOR_EDIT	156
#define IDS_LA_T_LAYER	157
#define IDS_LA_T_COUNT	158
#define IDS_LA_T_NOT_ANCHORED	159
#define IDS_LA_T_IN_GROUP	160
#define IDS_LA_T_PICK	161
#define IDS_LA_T_ASSIGN	162
#define IDS_LA_T_EXCLUDE	163
#define IDS_LA_T_NEEDS_GROUP	164
#define IDS_LA_T_EXCLUDING	165
#define IDS_LA_T_BY_PALETTE	166
#define IDS_LA_T_BY_GRAPHIC	167
#define IDS_LA_T_BY_POSITION	168
#define IDS_LA_T_IN	169
#define IDS_LA_T_OUT	170
#define IDS_LA_T_OWN_ANCHOR	171
#define IDS_LA_T_AFFECTS	172
#define IDS_LA_T_SPRITE_TYPE	173
#define IDS_LA_T_TOGGLE	174
#define IDS_LA_T_FULL	175
#define IDS_LA_T_EMPTY	176

#ifdef __cplusplus
extern "C" {
#endif

extern sint8*  g_snemulds_str_jpn[];
extern sint8*  g_snemulds_str_eng[];
extern sint8*  g_snemulds_str_fr[];
extern sint8*  g_snemulds_str_ger[];
extern sint8*  g_snemulds_str_ita[];
extern sint8*  g_snemulds_str_spa[];
extern sint8*  g_snemulds_str_pt[];
extern sint8*  g_snemulds_str_cat[];
extern sint8*  g_snemulds_str_pol[];
extern sint8*  g_snemulds_str_nl[];
extern sint8*  g_snemulds_str_dan[];

extern void	CPU_unpack();
extern void	SNES_update();
extern void	PPU_update();
extern void	CPU_pack();
extern void PPU_ChangeLayerConf(int i);
extern void saveOptionsToConfig(sint8 *section);
extern void	APU_clear();
extern void GUI_setLanguage(int lang);


#ifdef __cplusplus
}
#endif