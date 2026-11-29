/*

			Copyright (C) 2017  Coto
This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301
USA
*/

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

//This file abstracts specific SnemulDS console code that relies on core functionality.
#include "guiTGDS.h"
#include "consoleTGDS.h"
#include "console_str.h"
#include "fs.h"
#include "snes.h"
#include "core.h"
#include "engine.h"
#include "gui_widgets.h"
#include "main.h"
#include "dsregs.h"
#include "typedefsTGDS.h"
#include "opcodes.h"
#include "common.h"
#include "gfx.h"
#include "apu.h"
#include "cfg.h"
#include "ppu.h"
#include "conf.h"
#include "snemulds_memmap.h"
#include "snapshot.h"
#include "about.h"
#include "fileBrowse.h"	//generic template functions from TGDS: maintain 1 source, whose changes are globally accepted by all TGDS Projects.
#include "spritecam.h"
#include "gamecfg.h"
#include "idleloop.h"
#include "spriteanchor.h"

////////[For custom Console implementation]:////////
//You need to override :
	//vramSetup * getProjectSpecificVRAMSetup()
	//Which provides a proper custom 2D VRAM setup

//Then override :
	//bool InitProjectSpecificConsole()
	//Which provides the console init code, example below.

//After that you can call :
	//bool project_specific_console = true;
	//GUI_init(project_specific_console);


////////[For default Console implementation simply call]:////////
	//bool project_specific_console = false;
	//GUI_init(project_specific_console);





	////////[Custom Console implementation]////////




//Definition that overrides the weaksymbol expected from toolchain to init console video subsystem
vramSetup * getProjectSpecificVRAMSetup(){
	return SNEMULDS_2DVRAM_SETUP();
}


//2) Uses subEngine: VRAM Layout -> Console Setup
bool InitProjectSpecificConsole(){
	DefaultSessionConsole = (ConsoleInstance *)(&CustomConsole);
	
	//Set subEngine
	SetEngineConsole(subEngine, DefaultSessionConsole);
	
	//Set subEngine properties
	DefaultSessionConsole->ConsoleEngineStatus.ENGINE_DISPCNT	=	(uint32)(MODE_5_2D | DISPLAY_BG3_ACTIVE | DISPLAY_BG0_ACTIVE | DISPLAY_BG1_ACTIVE);
	
	// BG0: Background layer :
	DefaultSessionConsole->ConsoleEngineStatus.EngineBGS[0].BGNUM = 0;
	DefaultSessionConsole->ConsoleEngineStatus.EngineBGS[0].REGBGCNT = BG_MAP_BASE(30) | BG_TILE_BASE(7) | BG_32x32 | BG_COLOR_16 | BG_PRIORITY_3;
	// Available : 0 - 60 Ko
	
	// BG1: Text layer : 
	DefaultSessionConsole->ConsoleEngineStatus.EngineBGS[1].BGNUM = 1;
	DefaultSessionConsole->ConsoleEngineStatus.EngineBGS[1].REGBGCNT = BG_MAP_BASE(31) | BG_TILE_BASE(7) | BG_32x32 | BG_COLOR_16;
	
	// BG3: FrameBuffer : 64(TILE:4) - 128 Kb
	DefaultSessionConsole->ConsoleEngineStatus.EngineBGS[3].BGNUM = 3;
	DefaultSessionConsole->ConsoleEngineStatus.EngineBGS[3].REGBGCNT = BG_BMP_BASE(4) | BG_BMP8_256x256 | BG_PRIORITY_1;
	
	REG_BG3X_SUB = 0;
	REG_BG3Y_SUB = 0;
	REG_BG3PA_SUB = 1 << 8;
	REG_BG3PB_SUB = 0;
	REG_BG3PC_SUB = 0;
	REG_BG3PD_SUB = 1 << 8;
	
	GUI.DSFrameBuffer = (uint16 *)BG_BMP_RAM_SUB(4);
	GUI.DSText = (uint16 *)BG_MAP_RAM_SUB(31);
	GUI.DSBack = (uint16 *)BG_MAP_RAM_SUB(30);
	GUI.DSTileMemory = (uint16 *)BG_TILE_RAM_SUB(7);
	
	BG_PALETTE_SUB[0] = RGB8(0, 0, 0);			//back-ground tile color
	BG_PALETTE_SUB[255] = RGB8(255, 192, 192);		//tile color
	
	GUI.Palette = &BG_PALETTE_SUB[216];
	GUI.ScanJoypad = 0;
	
	GUI.Palette[0] = RGB8(0, 0, 0); // Black
	GUI.Palette[1] = RGB8(32, 32, 32); // Dark Grey 2
	GUI.Palette[2] = RGB8(64, 64, 64); // Dark Grey
	GUI.Palette[3] = RGB8(128, 128, 128); // Grey
	
	GUI.Palette[4] = RGB8(160, 0, 0); // Dark red / Maroon
	GUI.Palette[5] = RGB8(255, 0, 0); // Red
	GUI.Palette[6] = RGB8(255, 128, 128); // Light red
	GUI.Palette[7] = RGB8(255, 192, 192); // Light red 2

	GUI.Palette[8] = RGB8(0, 0, 128); // Dark blue / Navy blue
	GUI.Palette[9] = RGB8(0, 0, 255); // Blue
	GUI.Palette[10] = RGB8(128, 128, 255); // Light blue
	GUI.Palette[11] = RGB8(192, 192, 255); // Light blue 2

	GUI.Palette[12] = RGB8(0, 160, 0); // Dark green
	GUI.Palette[13] = RGB8(0, 255, 0); // Green
	GUI.Palette[14] = RGB8(128, 255, 128); // Light green
	GUI.Palette[15] = RGB8(192, 255, 192); // Light green 2

	GUI.Palette[16] = RGB8(128, 128, 0); // Olive / Dark yellow 2
	GUI.Palette[17] = RGB8(192, 192, 0); // Gold / Dark yellow
	GUI.Palette[18] = RGB8(255, 255, 0); // Yellow
	GUI.Palette[19] = RGB8(255, 255, 128); // Light yellow  

	GUI.Palette[20] = RGB8(0, 128, 128); // Cerulean / Dark cyan 2
	GUI.Palette[21] = RGB8(0, 192, 192); // Turquoise / Dark cyan
	GUI.Palette[22] = RGB8(0, 255, 255); // Cyan
	GUI.Palette[23] = RGB8(128, 255, 255); // Baby blue / Light cyan    

	GUI.Palette[24] = RGB8(128, 0, 128); // Dark magenta 2 
	GUI.Palette[25] = RGB8(192, 0, 192); // Dark magenta
	GUI.Palette[26] = RGB8(255, 0, 255); // Magenta
	GUI.Palette[27] = RGB8(255, 128, 255); // Pink / Light magenta     

	GUI.Palette[28] = RGB8(255, 127, 0); // Orange
	GUI.Palette[29] = RGB8(255, 0, 127); // Cerise

	GUI.Palette[30] = RGB8(127, 255, 0); // Lime green
	GUI.Palette[31] = RGB8(0, 255, 127); // Spring green

	GUI.Palette[32] = RGB8(0, 127, 255); // Azur / Sky blue
	GUI.Palette[33] = RGB8(127, 0, 255); // Purple / Violet

	// Misc palette

	GUI.Palette[34] = RGB8(150, 75, 0); // Brown
	GUI.Palette[35] = RGB8(245, 222, 179); // Wheat

	GUI.Palette[37] = RGB8(192, 192, 192); // Light grey
	GUI.Palette[38] = RGB8(224, 224, 224); // Light grey 2
	
	GUI.Palette[39] = RGB8(255, 255, 255); // White
	
	//InitializeConsole(DefaultSessionConsole); //no, use native SnemulDS console engine, not the modified one by TGDS
	GUI.GBAMacroMode = false;	//GUI console at bottom screen
	TGDSLCDSwap();
	return true;
}


//Definition that overrides the weaksymbol expected from toolchain to init console video subsystem
//1) VRAM Layout
vramSetup * SNEMULDS_2DVRAM_SETUP(){
	
	vramSetup * vramSetupDefault = (vramSetup *)&vramSetupDefaultConsole;
	
	//vramSetBankA(VRAM_A_MAIN_BG_0x06000000);
	vramSetupDefault->vramBankSetupInst[VRAM_A_INDEX].vrambankCR = VRAM_A_0x06000000_ENGINE_A_BG;
	vramSetupDefault->vramBankSetupInst[VRAM_A_INDEX].enabled = true;
	
	//vramSetBankB(VRAM_B_MAIN_BG_0x06020000);
	vramSetupDefault->vramBankSetupInst[VRAM_B_INDEX].vrambankCR = VRAM_B_0x06020000_ENGINE_A_BG;
	vramSetupDefault->vramBankSetupInst[VRAM_B_INDEX].enabled = true;
	
	// 128Ko (+48kb) for sub screen / GUI / Console
	//vramSetBankC(VRAM_C_SUB_BG_0x06200000);
	vramSetupDefault->vramBankSetupInst[VRAM_C_INDEX].vrambankCR = VRAM_C_0x06200000_ENGINE_B_BG;
	vramSetupDefault->vramBankSetupInst[VRAM_C_INDEX].enabled = true;
	
	// Some memory for ARM7 (128 Ko!)
	//vramSetBankD(VRAM_D_ARM7_0x06000000);
	vramSetupDefault->vramBankSetupInst[VRAM_D_INDEX].vrambankCR = VRAM_D_0x06000000_ARM7;
	vramSetupDefault->vramBankSetupInst[VRAM_D_INDEX].enabled = true;
	
	// 80K for Sprites
	//(SNES:32K -NDSVRAM 64K @ 0x6400000)
	vramSetupDefault->vramBankSetupInst[VRAM_E_INDEX].vrambankCR = VRAM_E_0x06400000_ENGINE_A_BG;
	vramSetupDefault->vramBankSetupInst[VRAM_E_INDEX].enabled = true;
	
	//(NDSVRAM 16K @ 0x06410000)
	vramSetupDefault->vramBankSetupInst[VRAM_F_INDEX].vrambankCR = VRAM_F_0x06410000_ENGINE_A_BG;
	vramSetupDefault->vramBankSetupInst[VRAM_F_INDEX].enabled = true;
	
	//vramSetBankG(VRAM_G_BG_EXT_PALETTE);
	vramSetupDefault->vramBankSetupInst[VRAM_G_INDEX].vrambankCR = VRAM_G_SLOT01_ENGINE_A_BG_EXTENDED;
	vramSetupDefault->vramBankSetupInst[VRAM_G_INDEX].enabled = true;
	
	// 48ko For CPU 
	//vramSetBankH(VRAM_H_LCD);
	vramSetupDefault->vramBankSetupInst[VRAM_H_INDEX].vrambankCR = VRAM_H_LCDC_MODE;
	vramSetupDefault->vramBankSetupInst[VRAM_H_INDEX].enabled = true;
	
	//vramSetBankI(VRAM_I_LCD); //I       16K   0    -     68A0000h-68A3FFFh
	vramSetupDefault->vramBankSetupInst[VRAM_I_INDEX].vrambankCR = VRAM_I_LCDC_MODE;
	vramSetupDefault->vramBankSetupInst[VRAM_I_INDEX].enabled = true;
	
	
	return vramSetupDefault;
}




t_GUIScreen *buildGFXConfigMenu()
{
	int y = 0;
	int sy;
	t_GUIScreen *scr = GUI_newScreen(40);
	
	GUI_buildCStatic(scr, 20, 0, 0, 256, IDS_GFX_CONFIG);

	GUI_setZone(scr, 0, 180, 20, 256, 80);
	GUI_linkObject(scr, 0, (void *)IDS_FIX_GRAPHICS, GUIStrButton_handler);
	
	y += 20;
	GUI_buildLStatic(scr, 21, 0, y, 90, IDS_PRIO_PER_TILE, 0);
	GUI_buildChoice (scr, 1, 92, y, 80, IDS_NONE, 3, CFG.TilePriorityBG+1);

	y += 18;
	GUI_buildLStatic(scr, 22, 0, y, 90, IDS_BLOCK_PRIO, 0);
	GUI_buildChoice (scr, 2, 92, y, 80, IDS_GC_ON, 2, CFG.BG3TilePriority);

	 y += 18;
	GUI_buildLStatic(scr, 23, 0, y, 90, IDS_BLANK_TILE, 0);
	GUI_buildChoice (scr, 3, 92, y, 24, IDS_DIGIT, 10, CFG.Debug2 / 100);
	GUI_buildChoice (scr, 4, 92+28, y, 24, IDS_DIGIT, 10, (CFG.Debug2 / 10)%10);
	GUI_buildChoice (scr, 5, 92+56, y, 24, IDS_DIGIT, 10, CFG.Debug2 % 10);	
	
	y += 18;
	
	GUI_buildLStatic(scr, 24, 24, y, 256, IDS_AUTO_ORDER, 0);
	GUI_buildChoice (scr, 6, 0, y, 16, IDS_CHECK, 2, CFG.LayersConf == 0);
	
	y += 18;
	sy = y;
	int i;
	for (i = 0; i < 3; i++)
	{
		GUI_buildLStatic(scr, 25+i, 0, y, 50, IDS_GC_BG, i);
		GUI_buildChoice (scr, 7+i, 60, y, 60, IDS_DIGIT, 2, CFG.LayerPr[i]);
		y += 18;		
	}
	GUI_buildLStatic(scr, 28, 0, y, 50, IDS_GC_BG_LOW, CFG.TilePriorityBG+1);
	GUI_buildChoice (scr, 10, 60, y, 60, IDS_DIGIT, 4, CFG.LayerPr[3]);
	y = sy;
	for (i = 0; i < 4; i++)
	{
		GUI_buildLStatic(scr, 29+i, 132, y, 50, IDS_GC_SPRITES, i);
		GUI_buildChoice (scr, 11+i, 192, y, 60, IDS_DIGIT, 4, CFG.SpritePr[i]);
		y += 18;		
	}

	
	for (i = 0; i < 40; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	scr->zones[20].font = &trebuchet_9_font;
	
	// Three elements
	GUI_setZone(scr, 15, 0, 192-20, 0+88, 192);
	GUI_setZone(scr, 17, 88, 192-20, 88+80, 192);
	GUI_setZone(scr, 16, 88+80, 192-20, 256, 192);
	for (i = 15; i < 20; i++)
		scr->zones[i].font = &trebuchet_9_font;		
	
	GUI_linkStrButton(scr, 15, IDS_OK, KEY_X);
	GUI_linkStrButton(scr, 16, IDS_SAVE, KEY_Y);
	//GUI_linkStrButton(scr, 17, IDS_CANCEL, KEY_B);	

/*	scr->last_focus = 4;
	scr->incr_focus = 1;
	scr->flags = GUI_HANDLE_JOYPAD;*/	
	
	return scr;
}







int GUI_getConfigInt(sint8 *objname, sint8 *field, int val)
{
#if 0	
	sint8 name[32];
	
	strcpy(name, objname);
	strcat(name, ".");
	strcat(name, field);
	
	return get_config_int("GUI", name, val);
#else	
	sint8 name[32];
	
	strcpy(name, "GUI::");
	strcat(name, objname);
	
	return get_config_int(name, field, val);
#endif	
}

sint8 *GUI_getConfigStr(sint8 *objname, sint8 *field, sint8 *str){
	return get_config_string(objname, field, str);
}

void GUI_setConfigStr(sint8 *objname, sint8 *field, sint8 *value){
	set_config_string(objname, field, value);
}

void GUI_setConfigStrUpdateFile(sint8 *objname, sint8 *field, sint8 *value){
	set_config_string(objname, field, value);
	save_config_file();
}


void GUI_setObjFromConfig(t_GUIScreen *scr, int nb, sint8 *objname){
	int x = GUI_getConfigInt(objname, "x", 0);
	int y = GUI_getConfigInt(objname, "y", 0);
	int sx = GUI_getConfigInt(objname, "sx", 0);
	int sy = GUI_getConfigInt(objname, "sy", 0);
	
	GUI_setZone(scr, nb, x, y, x+sx, y+sy);
	
	if (GUI_getConfigInt(objname, "type", -1) == 3) // Image button
	{
		int h1 = GUI_addImage(GUI_getConfigStr(objname, "file1", NULL),
							  sx, sy, IMG_NOLOAD);
		int h2 = GUI_addImage(GUI_getConfigStr(objname, "file2", NULL), 
							  sx, sy, IMG_NOLOAD);
	
		GUI_linkObject(scr, nb, GUI_PARAM2(h1, h2), GUIImgButton_handler);
	}
	if (GUI_getConfigInt(objname, "type", -1) == 1) // Image static
	{
		int h = GUI_addImage(GUI_getConfigStr(objname, "file", NULL),
							  sx, sy, IMG_NOLOAD);
		GUI_linkObject(scr, nb, GUI_PARAM(h), GUIImage_handler);
	}
}

t_GUIScreen *buildMainMenu()
{
	t_GUIScreen *scr = GUI_newScreen(10);
	scr->img_list = GUI.img_list;
	scr->flags = GUI_HANDLE_JOYPAD;
	scr->last_focus = 5;
	scr->incr_focus = 3;

	// Button
	GUI_setObjFromConfig(scr, 0, "LoadROM");
	
	GUI_setObjFromConfig(scr, 1, "LoadState");
	GUI_setObjFromConfig(scr, 2, "SaveState");
	GUI_setObjFromConfig(scr, 3, "Options");
	GUI_setObjFromConfig(scr, 4, "Jukebox");
	GUI_setObjFromConfig(scr, 5, "Advanced");

	GUI_setObjFromConfig(scr, 6, "StatusBar");
	GUI_setObjFromConfig(scr, 7, "HideGUI");
	
	GUI_setObjFromConfig(scr, 9, "Title");

	int i;
	for (i = 0; i < 6; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;					
	}
	for (; i < scr->nb_zones; i++)
	{
		scr->zones[i].font = &trebuchet_9_font;					
	}
	
	return scr;
}

int ROMSelectorHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
		case GUI_DRAW:{
			GUI_clearScreen(0);
		}	
		break;
		case GUI_COMMAND:
			if (param == 3)
			{
				GUI_clearScreen(0);
				if (!CFG.Sound_output || CFG.Jukebox)
					APU_pause();
				
				GUI.ScanJoypad = 0;
				SNES.Stopped = 0;
				GUI.exit = 1;
				return 1;
			}
			//B press
			if (param == 4)
			{		
				if (!CFG.Sound_output || CFG.Jukebox)
					APU_pause();
				
				GUI.ScanJoypad = 0;
				SNES.Stopped = 0;
				GUI.exit = 1;
				return 1;
			}
		break;
	}
	
	return 0;
}

int SPCSelectorHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
		case GUI_DRAW:{
			GUI_clearScreen(0);
		}	
		break;
		case GUI_COMMAND:
			if (param == 3)
			{
				GUI_clearScreen(0);
				GUI.ScanJoypad = 0;
				SNES.Stopped = 0;
				GUI.exit = 1;
				return 1;
			}
			//B press
			if (param == 4)
			{		
				if (!CFG.Sound_output || CFG.Jukebox)
					APU_pause();
				
				GUI.ScanJoypad = 0;
				SNES.Stopped = 0;
				GUI.exit = 1;
				return 1;
			}
		break;
	}
	return 0;
}

int LoadStateHandler(t_GUIZone *zone, int msg, int param, void *arg){
	if (msg == GUI_DRAW)
		consoleClear(DefaultSessionConsole);
	if (msg == GUI_COMMAND&& (param == 3|| param == 4)) // OK ou cancel
	{
		if (param == 3)
		{
			int id;
			GUISelector_getSelected(GUI.screen, &id);	//takes current romfilename chosen

			sint8 stateFile[100];
			strcpy(stateFile, CFG.ROMFile);
			strcpy(strrchr(stateFile, '.'), ".sml");
			//save states carry some old options: keep the ones in use instead
			t_gameSettings settings;
			GameCfg_collect(&settings);
			if(read_snapshot(stateFile, id) == true){
				//GUI_printf("read_snapshot()OK:%s\n", stateFile);
			}
			else{
				//GUI_printf("read_snapshot()FAIL:%s\n", stateFile);
			}
			
			GameCfg_apply(&settings);
			
			CPU_unpack();
			SNES_update();
			PPU_update();
		}
		GUI_deleteList(GUI.screen);
		GUI_switchScreen(scr_main);

		APU_pause();
	    GUI.ScanJoypad = 0;
		SNES.Stopped = 0;
		return 1;
	}
	return 0;	
}

int SaveStateHandler(t_GUIZone *zone, int msg, int param, void *arg){
	if (msg == GUI_DRAW)
		consoleClear(DefaultSessionConsole);
	if (msg == GUI_COMMAND && (param == 3 || param == 4)) // OK ou cancel
	{
		if (param == 3)
		{
			int id;
			GUISelector_getSelected(GUI.screen, &id);	//takes current romfilename chosen

			sint8 stateName[64];
			sint8 stateFile[256+1];
			
			strcpy(stateFile, CFG.ROMFile);
			strcpy(strrchr(stateFile, '.'), ".sml");
			
			time_t unixTime = time(NULL);
			struct tm* timeStruct = gmtime((const time_t *)&unixTime);
			sprintf(stateName,	"%04d/%02d/%02d %02d:%02d",
					timeStruct->tm_year, timeStruct->tm_mon, timeStruct->tm_mday, timeStruct->tm_hour, 
					timeStruct->tm_min);
			CPU_pack();
			if(write_snapshot(stateFile, id, stateName) == true){
				//GUI_printf("write_snapshot()OK:%s\n", stateFile);
			}
			else{
				//GUI_printf("write_snapshot()FAIL:%s\n", stateFile);
			}
		}
		GUI_deleteList(GUI.screen);
		GUI_switchScreen(scr_main);

		APU_pause();
	    GUI.ScanJoypad = 0;
		SNES.Stopped = 0;
		return 1;
	}
	return 0;	
}

int GFXConfigHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
	case GUI_DRAW:
		consoleClear(DefaultSessionConsole);
		return 0;
	case GUI_COMMAND:
	{
		switch (param)
		{
		case 0: // FIX
			PPU_reset();
			return 1;
		case 1: // Prio per tile
			CFG.TilePriorityBG = ((int)arg >> 24)-1;
			return 1;
		case 2: // Block prio
			CFG.BG3TilePriority = (int)arg >> 24;
			return 1;
		case 3: // Blank tile
			CFG.Debug2 = (CFG.Debug2 % 100) + ((int)arg >> 24)*100;	
			return 1;
		case 4: // Blank tile
			CFG.Debug2 = CFG.Debug2-(CFG.Debug2 % 100)+(CFG.Debug2 % 10) 
							+ ((int)arg >> 24)*10;	
			return 1;
		case 5: // Blank tile			
			CFG.Debug2 = CFG.Debug2-(CFG.Debug2 % 10) + ((int)arg >> 24);		
			return 1;
		case 6: // Auto order			
			CFG.LayersConf = ((int)arg >> 24) ? 0 : 10;
			return 1;
		case 7: // BG			
		case 8: // BG
		case 9: // BG
		case 10: // BG			
			CFG.LayerPr[param-7] = ((int)arg >> 24);
			return 1;
		case 11: // Sprites			
		case 12: // Sprites
		case 13: // Sprites
		case 14: // Sprites		
			CFG.SpritePr[param-11] = ((int)arg >> 24);
			return 1;

		case 16: // Save
			GUI_deleteSelector(GUI.screen);
			GUI_switchScreen(scr_main);	
			saveOptionsToConfig(SNES.ROM_info.title); //after redrawing, so the message stays
			return 1;
		}
		GUI_deleteSelector(GUI.screen);
		GUI_switchScreen(scr_main);	
		return 1;
	}

	/////////////////////////////////////
	//uncaught events cause GUI closure
	default:{
		GUI.ScanJoypad = 0;
		SNES.Stopped = 0;
		GUI.exit = 1;
		GUI_deleteSelector(GUI.screen);
		GUI_switchScreen(scr_main);	
	}break;
	/////////////////////////////////////

	}
	return 0;
}


int AdvancedHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
		case GUI_DRAW:{
			consoleClear(DefaultSessionConsole);
			return 0;
		}break;
		case GUI_COMMAND:
		{
			switch (param)
			{
				case 0: // RESET
				{
					t_gameSettings settings;
					GameCfg_collect(&settings); //a reset must not undo the settings in use
					reset_SNES();
					GameCfg_apply(&settings);
					loadSRAM();
				}break;
				case 1: // SAVE SRAM
					saveSRAM();
					GUI.printfy = 23;
					GUI_printf("SRAM written");
					break;
				case 2: // GFX CONFIG
				{
					t_GUIScreen *scr = buildGFXConfigMenu();
					scr->handler = GFXConfigHandler;
					GUI_deleteSelector(GUI.screen);
					GUI_switchScreen(scr);
					return 1;
				}break;
				
				default:{ 
					GUI_deleteSelector(GUI.screen);
					GUI_createMainMenu();				
					return 1;
				}break;
			}
		}break;
	}
	return 0;
}


void LayerOptionsUpdate()
{
	int i;
	
	if (CFG.LayersConf == 0) // AUTO
	{
		for (i = 0; i < 4; i++)
		{
			GUI.screen->zones[1+i].state |= GUI_ST_HIDDEN;
			GUI.screen->zones[8+i].state |= GUI_ST_HIDDEN;
		}
		for (i = 12; i < 14; i++)
			GUI.screen->zones[i].state |= GUI_ST_HIDDEN;
	} else
	{
		for (i = 0; i < 4; i++)
		{
			GUI.screen->zones[1+i].state &= ~GUI_ST_HIDDEN;
			GUI.screen->zones[8+i].state &= ~GUI_ST_HIDDEN;
		}
		for (i = 12; i < 14; i++)
			GUI.screen->zones[i].state &= ~GUI_ST_HIDDEN;

		for (i = 0; i < 4; i++)
		{
			int c = ((CFG.BG_Layer&0x7) | ((CFG.BG_Layer&0x10)>>1)) & (1 << i) ?
					CFG.LayerPr[i]+1 : 0;
			GUI_SET_CHOICE(GUI.screen, 1+i, c);
		}
	}
}

int LayersOptionsHandler(t_GUIZone *zone, int msg, int param, void *arg){	
	switch (msg)
	{
	case GUI_DRAW:
		consoleClear(DefaultSessionConsole);
		break;
	case GUI_COMMAND:
		//printf2(0, 23, "Command %d %08x", param, arg);
		switch (param)
		{
		case 0: // Auto layer
		{
			int enabled = (int)arg >> 24;

			PPU_ChangeLayerConf(!enabled);
			if (enabled != 0)
				CFG.BG_Layer |= 0x1F; // In automatic mode, all layers are enabled
			LayerOptionsUpdate();
			GUI_drawScreen(GUI.screen, NULL);
			return 1;
		}
		case 1:
		case 2:
		case 3:			
			if ((int)arg >> 24 == 0)
				CFG.BG_Layer &= ~(1 << (param-1));
			else
				CFG.BG_Layer |= (1 << (param-1));
			CFG.LayerPr[param-1] = (int)arg >> 24;
			return 1;
		case 4: // SPRITES
			if ((int)arg >> 24 == 0)
				CFG.BG_Layer &= ~0x10;
			else
				CFG.BG_Layer |= 0x10;			
			return 1;
		case 12: // UP
		case 13: // DOWN			
		{
			if ((param == 12 && CFG.LayersConf-1 > 0) ||
				(param == 13 && CFG.LayersConf+1 < 10))
			{
				PPU_ChangeLayerConf(param == 12 ? CFG.LayersConf-1 : CFG.LayersConf+1);
				LayerOptionsUpdate();
				GUI_drawScreen(GUI.screen, NULL);
			}
			return 1;			
		}
		case 15: // IDSAVE	
			saveOptionsToConfig(SNES.ROM_info.title);
			return 1;
		case 14: // IDAPPLY
		case 16: // IDCANCEL
			TGDSARM9Free(GUI.screen);
			GUI.screen = NULL;
			GUI_switchScreen(scr_main);			
			return 1;		
		}
		
		/////////////////////////////////////
		//uncaught events cause GUI closure
		default:{
			GUI.ScanJoypad = 0;
			SNES.Stopped = 0;
			GUI.exit = 1;
			GUI_deleteSelector(GUI.screen);
			GUI_switchScreen(scr_main);	
		}break;
		/////////////////////////////////////
		
	}
	return 0;
}


t_GUIScreen *buildLayersMenu(){
	t_GUIScreen *scr = GUI_newScreen(19);
	
	GUI_setZone   (scr, 5, 0, 0, 256, 24); // Title zone
	GUI_linkObject(scr, 5, (void *)IDS_LAYERS, GUIStatic_handler);
	GUI_setZone   (scr, 6, 0, 24, 256, 56); // Description zone
	GUI_linkObject(scr, 6, (void *)IDS_LAYERS_HELP, GUIStatic_handler);
	
	GUI_setZone   (scr, 0, 0, 56, 16, 56+16); // Auto order Check button
	GUI_linkObject(scr, 0, GUI_CHOICE(IDS_CHECK, 2, CFG.LayersConf == 0), GUIChoiceButton_handler);
	GUI_setZone   (scr, 7, 24, 56, 256, 56+16); // Auto order static
	GUI_linkObject(scr, 7, GUI_STATIC_LEFT(IDS_AUTO_ORDER, 0), GUIStaticEx_handler);
	
	int i;
	for (i = 0; i < 4; i++)
	{
		GUI_setZone   (scr, 8+i, 64, 80+i*20, 120, 80+i*20+24); // Layer static
		GUI_linkObject(scr, 8+i, GUI_STATIC_RIGHT(i < 3 ? IDS_LAYER : IDS_SPRITES, i),
						GUIStaticEx_handler);
		GUI_setZone   (scr, 1+i, 128, 80+i*20, 256, 80+i*20+24); // Layer order button
		GUI_linkObject(scr, 1+i, GUI_CHOICE(IDS_OFF, 5, 0), GUIChoiceButton_handler);
	}
	LayerOptionsUpdate();

	for (i = 0; i < 12; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	scr->zones[5].font = &trebuchet_9_font;
	
	GUI_setZone(scr, 12, 20, 100, 60, 120);
	GUI_setZone(scr, 13, 20, 120, 60, 140);
	
	GUI_linkStrButton(scr, 12, (int)"\024", KEY_L);
	GUI_linkStrButton(scr, 13, (int)"\025", KEY_R);
	
	// Three elements
	GUI_setZone(scr, 14, 0, 192-20, 0+88, 192);
	GUI_setZone(scr, 16, 88, 192-20, 88+80, 192);
	GUI_setZone(scr, 15, 88+80, 192-20, 256, 192);
	for (i = 12; i < 17; i++)
		scr->zones[i].font = &trebuchet_9_font;		
	
	GUI_linkStrButton(scr, 14, IDS_OK, KEY_X);
	GUI_linkStrButton(scr, 15, IDS_SAVE, KEY_Y);
	//GUI_linkStrButton(scr, 16, IDS_CANCEL, KEY_B);	

	scr->last_focus = 4;
	scr->incr_focus = 1;
	scr->flags = GUI_HANDLE_JOYPAD;	
	
	return scr;
}


t_GUIScreen *buildCameraMenu();
int CameraOptionsHandler(t_GUIZone *zone, int msg, int param, void *arg);

t_GUIScreen *buildAnchorMenu();
int AnchorOptionsHandler(t_GUIZone *zone, int msg, int param, void *arg);

int ScreenOptionsHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
	case GUI_DRAW:
		consoleClear(DefaultSessionConsole);
		return 0;
	case GUI_COMMAND:
		switch (param)
		{
		case 0:
			CFG.BG3Squish = (int)arg >> 24;
			return 1;
		case 1:
			CFG.YScroll = (int)arg >> 24;
			GFX.YScroll = _offsetY_tab[CFG.YScroll];
			return 1;
		case 2:
			CFG.Scaled = (int)arg >> 24;
			return 1;		
		case 3: // HUD layer 1..3 check buttons
		case 4:
		case 5:
			if ((int)arg >> 24)
				CFG.HUDLayers |= 1 << (param-3);
			else
				CFG.HUDLayers &= ~(1 << (param-3));
			return 1;
		case 7: // ANCHORED SPRITES MENU
		{
			t_GUIScreen *scr = buildAnchorMenu();
			scr->handler = AnchorOptionsHandler;
			TGDSARM9Free(GUI.screen);
			GUI_switchScreen(scr);
			return 1;
		}
		case 6: // SPRITE CAMERA MENU
		{
			t_GUIScreen *scr = buildCameraMenu();
			scr->handler = CameraOptionsHandler;
			TGDSARM9Free(GUI.screen);
			GUI_switchScreen(scr);
			return 1;
		}
			
			
		case 11: // IDSAVE	
			saveOptionsToConfig(SNES.ROM_info.title);
			return 1;			
		case 10: // IDAPPLY
		case 12: // IDCANCEL
			TGDSARM9Free(GUI.screen);
			GUI.screen = NULL;
			GUI_switchScreen(scr_main);			
			return 1;
		}

		/////////////////////////////////////
		//uncaught events cause GUI closure
		default:{
			GUI.ScanJoypad = 0;
			SNES.Stopped = 0;
			GUI.exit = 1;
			GUI_deleteSelector(GUI.screen);
			GUI_switchScreen(scr_main);	
		}break;
		/////////////////////////////////////
		
	}
	return 0;
}


t_GUIScreen *buildScreenMenu(){
	t_GUIScreen *scr = GUI_newScreen(19);
	
	GUI_setZone   (scr, 17, 0, 0, 256, 24); // Title zone
	GUI_linkObject(scr, 17, (void *)IDS_SCREEN, GUIStatic_handler);

	GUI_setZone   (scr, 18, 0, 30, 80, 30+16); // Layer static
	GUI_linkObject(scr, 18, GUI_STATIC_LEFT(IDS_HUD, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 0, 80, 30, 256, 30+16); // Layer order button
	GUI_linkObject(scr, 0, GUI_CHOICE(IDS_HUD+1, 3, CFG.BG3Squish), GUIChoiceButton_handler);

	GUI_setZone   (scr, 8, 0, 50, 80, 50+16); // Layer static
	GUI_linkObject(scr, 8, GUI_STATIC_LEFT(IDS_YSCROLL, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 1, 80, 50, 256, 50+16); // Layer order button
	GUI_linkObject(scr, 1, GUI_CHOICE(IDS_YSCROLL+1, 4, CFG.YScroll), GUIChoiceButton_handler);

	GUI_setZone   (scr, 9, 0, 70, 80, 70+16); // Layer static
	GUI_linkObject(scr, 9, GUI_STATIC_LEFT(IDS_SCALING, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 2, 80, 70, 256, 70+16); // Layer order button
	GUI_linkObject(scr, 2, GUI_CHOICE(IDS_SCALING+1, 3, CFG.Scaled), GUIChoiceButton_handler);

	GUI_setZone   (scr, 13, 0, 96, 256, 96+16); // HUD layers static
	GUI_linkObject(scr, 13, GUI_STATIC_LEFT(IDS_HUD_LAYERS, 0), GUIStaticEx_handler);
	
	int layer;
	for (layer = 0; layer < 3; layer++)
	{
		int x = 4 + layer*86;
		GUI_setZone   (scr, 3+layer, x, 116, x+16, 116+16); // HUD layer check button
		GUI_linkObject(scr, 3+layer, GUI_CHOICE(IDS_CHECK, 2, (CFG.HUDLayers >> layer) & 1), GUIChoiceButton_handler);
		GUI_setZone   (scr, 14+layer, x+20, 116, x+84, 116+16); // "Layer #n" static
		GUI_linkObject(scr, 14+layer, GUI_STATIC_LEFT(IDS_LAYER, layer+1), GUIStaticEx_handler);
	}

	GUI_setZone   (scr, 6, 4, 136, 252, 136+16); // -> Sprite camera menu
	GUI_linkObject(scr, 6, GUI_PARAM(IDS_CAM_MENU), GUIStrButton_handler);
	GUI_setZone   (scr, 7, 4, 154, 252, 154+16); // -> Anchored sprites menu
	GUI_linkObject(scr, 7, GUI_PARAM(IDS_ANCHOR_MENU), GUIStrButton_handler);

	// Three elements
	GUI_setZone(scr, 10, 0, 192-20, 0+88, 192);
	GUI_setZone(scr, 12, 88, 192-20, 88+80, 192);
	GUI_setZone(scr, 11, 88+80, 192-20, 256, 192);	
	
	int i;
	for (i = 0; i < 19; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	scr->zones[17].font = &trebuchet_9_font;
	for (i = 10; i < 13; i++)
	{
		scr->zones[i].font = &trebuchet_9_font;		
		scr->zones[i].keymask = 0;	//set by GUI_linkStrButton() below
	}
	
	GUI_linkStrButton(scr, 10, IDS_OK, KEY_X);
	GUI_linkStrButton(scr, 11, IDS_SAVE, KEY_Y);
	//GUI_linkStrButton(scr, 12, IDS_CANCEL, KEY_B);	

	scr->last_focus = 7;
	scr->incr_focus = 1;
	scr->flags = GUI_HANDLE_JOYPAD;	
	
	return scr;
}


//Freezes the game and lets the user pick the sprite the camera will follow: the highlighted one blinks
static void selectCameraSprite()
{
	int slots[128];
	int count = 0, current = 0, i;
	uint16 savedAttr = 0;
	int blinking = -1; //OAM slot being blinked
	uint32 frame = 0;
	
	if (CFG.Scaled == 0)
	{
		draw_sprites(); //show exactly the sprites we are going to list
		count = SpriteCam_listVisible(slots);
	}
	
	//start at the sprite closest to the center of the screen
	{
		int best = 0x7FFFFFFF;
		for (i = 0; i < count; i++)
		{
			int x = (int)GFX.spr_info[slots[i]].pos_x SPRITE_ADD_X(slots[i]);
			int y = GFX.spr_info[slots[i]].pos_y - GFX.YScroll;
			int dist = (x-128)*(x-128) + (y-96)*(y-96);
			if (dist < best)
			{
				best = dist;
				current = i;
			}
		}
	}
	
	clrscr();
	printf("----");
	printf("----");
	printf("----");
	if (CFG.Scaled != 0)
		printf("%s", GUI.string[IDS_CAM_NEEDS_NO_SCALING]);
	else if (count == 0)
		printf("%s", GUI.string[IDS_CAM_NO_SPRITES]);
	else
	{
		printf("%s", GUI.string[IDS_CAM_KEYS_MOVE]);
		printf("%s", GUI.string[IDS_CAM_KEYS_CONFIRM]);
	}
	
	scanKeys();
	while (1)
	{
		int pressed;
		IRQWait(1, IRQ_VBLANK);
		scanKeys();
		pressed = keysDown();
		
		if (pressed & KEY_B)
			break;
		if (count == 0)
			continue;
		if (pressed & KEY_A)
		{
			SpriteCam_select(slots[current]);
			break;
		}
		if (pressed & (KEY_LEFT | KEY_RIGHT))
		{
			if (pressed & KEY_RIGHT)
				current = (current+1) % count;
			else
				current = (current+count-1) % count;
			frame = 8; //hide the new one right away
		}
		
		//restore the previously blinking sprite before touching another one
		if (blinking >= 0)
			OAM[blinking*4] = savedAttr;
		blinking = slots[current];
		savedAttr = OAM[blinking*4];
		if (frame & 8)
			OAM[blinking*4] = (savedAttr & ~0x0300) | 0x0200; //hidden
		frame++;
	}
	
	if (blinking >= 0)
		OAM[blinking*4] = savedAttr;
	
	//don't let the buttons used here reach the menu or the game
	do{
		IRQWait(1, IRQ_VBLANK);
		scanKeys();
	}
	while (keysHeld() & (KEY_A | KEY_B | KEY_LEFT | KEY_RIGHT));
}

int CameraOptionsHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
	case GUI_DRAW:
		consoleClear(DefaultSessionConsole);
		return 0;
	case GUI_COMMAND:
		switch (param)
		{
		case 0: // select sprite
		{
			selectCameraSprite();
			t_GUIScreen *scr = buildCameraMenu(); //refresh the check button and the status text
			scr->handler = CameraOptionsHandler;
			TGDSARM9Free(GUI.screen);
			GUI_switchScreen(scr);
			return 1;
		}
		case 1:
			SpriteCam_setFollow((int)arg >> 24);
			return 1;
		case 2:
			CFG.CamInstant = (int)arg >> 24;
			return 1;
		case 3:
			CFG.CamLostReturn = (int)arg >> 24;
			return 1;
		case 11: // IDSAVE
			saveOptionsToConfig(SNES.ROM_info.title);
			return 1;
		case 10: // IDAPPLY
			TGDSARM9Free(GUI.screen);
			GUI.screen = NULL;
			GUI_switchScreen(scr_main);			
			return 1;
		}
		
		/////////////////////////////////////
		//uncaught events cause GUI closure
		default:{
			GUI.ScanJoypad = 0;
			SNES.Stopped = 0;
			GUI.exit = 1;
			GUI_deleteSelector(GUI.screen);
			GUI_switchScreen(scr_main);	
		}break;
		/////////////////////////////////////
		
	}
	return 0;
}

t_GUIScreen *buildCameraMenu(){
	t_GUIScreen *scr = GUI_newScreen(12);
	int slot = SpriteCam_getSelectedSlot();
	
	GUI_setZone   (scr, 4, 0, 0, 256, 24); // Title zone
	GUI_linkObject(scr, 4, (void *)IDS_CAM_MENU, GUIStatic_handler);
	
	GUI_setZone   (scr, 0, 4, 28, 252, 28+20); // Select sprite button
	GUI_linkObject(scr, 0, GUI_PARAM(IDS_CAM_SELECT), GUIStrButton_handler);
	
	GUI_setZone   (scr, 5, 0, 52, 256, 52+16); // Selected sprite static
	GUI_linkObject(scr, 5, GUI_STATIC_LEFT(slot < 0 ? IDS_CAM_NONE : IDS_CAM_SELECTED, slot < 0 ? 0 : slot), GUIStaticEx_handler);
	
	GUI_setZone   (scr, 1, 4, 72, 20, 72+16); // Follow check button
	GUI_linkObject(scr, 1, GUI_CHOICE(IDS_CHECK, 2, SpriteCam_getFollow()), GUIChoiceButton_handler);
	GUI_setZone   (scr, 6, 24, 72, 256, 72+16); // Follow static
	GUI_linkObject(scr, 6, GUI_STATIC_LEFT(IDS_CAM_FOLLOW, 0), GUIStaticEx_handler);
	
	GUI_setZone   (scr, 7, 0, 94, 100, 94+16); // "Motion" static
	GUI_linkObject(scr, 7, GUI_STATIC_LEFT(IDS_CAM_MOTION, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 2, 104, 94, 252, 94+16); // Motion button
	GUI_linkObject(scr, 2, GUI_CHOICE(IDS_CAM_MOTION+1, 2, CFG.CamInstant), GUIChoiceButton_handler);
	
	GUI_setZone   (scr, 8, 0, 118, 256, 118+16); // "When lost" static
	GUI_linkObject(scr, 8, GUI_STATIC_LEFT(IDS_CAM_LOST, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 3, 4, 138, 252, 138+20); // "When lost" button
	GUI_linkObject(scr, 3, GUI_CHOICE(IDS_CAM_LOST+1, 2, CFG.CamLostReturn), GUIChoiceButton_handler);
	
	GUI_setZone(scr, 10, 0, 192-20, 0+88, 192);
	GUI_setZone(scr, 11, 88+80, 192-20, 256, 192);	
	
	int i;
	for (i = 0; i < 10; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	scr->zones[4].font = &trebuchet_9_font;
	for (i = 10; i < 12; i++)
	{
		scr->zones[i].font = &trebuchet_9_font;		
		scr->zones[i].keymask = 0;	//set by GUI_linkStrButton() below
	}
	
	GUI_linkStrButton(scr, 10, IDS_OK, KEY_X);
	GUI_linkStrButton(scr, 11, IDS_SAVE, KEY_Y);
	
	scr->last_focus = 3;
	scr->incr_focus = 1;
	scr->flags = GUI_HANDLE_JOYPAD;	
	
	return scr;
}


//Shows on screen the sprite being chosen, even if it is outside the DS screen: then it is 
//shown at the nearest edge. attr[] receives what must be restored
static void showCandidate(int slot, int hidden, uint16 *attr)
{
	t_camSprite s;
	uint16 attr0, attr1;
	int x, y, visible;
	
	attr[0] = OAM[slot*4];
	attr[1] = OAM[slot*4+1];
	if (!SpriteCam_read(slot, &s))
		return;
	if (!SpriteAnchor_place(slot, &x, &y, &visible))
	{
		x = s.x;
		y = s.y + 1 - GFX.YScroll;
	}
	if (x < 0) x = 0;
	if (x > 256 - s.w) x = 256 - s.w;
	if (y < 0) y = 0;
	if (y > 192 - s.h) y = 192 - s.h;
	
	attr0 = (attr[0] & 0xFC00) | (y & 0xFF);
	attr1 = (attr[1] & 0xFE00) | (x & 0x1FF);
	if (hidden)
		attr0 |= 0x0200;
	OAM[slot*4] = attr0;
	OAM[slot*4+1] = attr1;
}

static void printAnchorEditor(int moving, int group, int slot, int count, int full)
{
	clrscr();
	printf("----");
	printf(GUI.string[moving ? IDS_ANCHOR_T_MOVE : IDS_ANCHOR_T_CHOOSE], group+1);
	printf(GUI.string[IDS_ANCHOR_T_IN_GROUP], SpriteAnchor_countGroup(group));
	printf(GUI.string[IDS_ANCHOR_T_OFFSET], Anchors.dx[group], Anchors.dy[group]);
	if (moving)
	{
		printf("%s", GUI.string[IDS_ANCHOR_T_DPAD]);
		printf("%s", GUI.string[IDS_ANCHOR_T_RESET]);
	}
	else if (count == 0)
		printf("%s", GUI.string[IDS_ANCHOR_T_NO_SPRITES]);
	else
	{
		int range = SpriteAnchor_rangePixels(group);
		if (range == 0)
			printf("%s", GUI.string[IDS_ANCHOR_T_RANGE_EXACT]);
		else if (range > 0)
			printf(GUI.string[IDS_ANCHOR_T_RANGE_PIXELS], range);
		else
			printf("%s", GUI.string[IDS_ANCHOR_T_RANGE_ANY]);
		int spriteGroup = SpriteAnchor_getGroup(slot);
		if (full)
			printf("%s", GUI.string[IDS_ANCHOR_T_FULL]);
		else if (spriteGroup < 0)
			printf("%s", GUI.string[IDS_ANCHOR_T_FREE]);
		else
			printf(GUI.string[IDS_ANCHOR_T_ANCHORED], spriteGroup+1);
		printf("%s", GUI.string[IDS_ANCHOR_T_CHANGE]);
		printf("%s", GUI.string[IDS_ANCHOR_T_TOGGLE]);
	}
	printf("%s", GUI.string[IDS_ANCHOR_T_END]);
}

//Anchoring has no effect with scaling: say so and wait. Returns 0 in that case
static int anchorEditorAllowed()
{
	if (CFG.Scaled == 0)
		return 1;
	clrscr();
	printf("----");
	printf("%s", GUI.string[IDS_CAM_NEEDS_NO_SCALING]);
	scanKeys();
	do{
		IRQWait(1, IRQ_VBLANK);
		scanKeys();
	}
	while (!(keysDown() & KEY_B));
	return 0;
}

//Don't let the buttons used in an editor reach the menu or the game
static void anchorEditorRelease()
{
	do{
		IRQWait(1, IRQ_VBLANK);
		scanKeys();
	}
	while (keysHeld() & (KEY_A | KEY_B | KEY_X | KEY_Y | KEY_L | KEY_R | KEY_START | KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN));
}

//Moves a group with the D-pad: one step when pressed, then repeating while held. Returns 1 if moved
static int anchorEditorMove(int group, int pressed, int held, uint32 *heldFrames)
{
	int dx = 0, dy = 0;
	int dpad = held & (KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN);
	if (!dpad)
		*heldFrames = 0;
	else
		(*heldFrames)++;
	if ((pressed & (KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN)) || (*heldFrames > 15 && (*heldFrames & 1)))
	{
		int step = (held & KEY_R) ? 8 : 1;
		if (dpad & KEY_LEFT) dx = -step;
		if (dpad & KEY_RIGHT) dx = step;
		if (dpad & KEY_UP) dy = -step;
		if (dpad & KEY_DOWN) dy = step;
		SpriteAnchor_moveGroup(group, dx, dy);
		return 1;
	}
	return 0;
}

//Freezes the game and lets the user anchor sprites and move each group around
static void editAnchoredSprites()
{
	static t_anchorSettings backup;
	int slots[128];
	int count = 0, current = 0, group = 0, moving = 0, full = 0, redraw = 1;
	int shown = -1; //OAM slot whose attributes were changed by showCandidate()
	uint16 attr[2];
	uint32 frame = 0, heldFrames = 0;
	
	if (!anchorEditorAllowed())
		return;
	
	backup = Anchors;
	Anchors.enabled = 1;
	count = SpriteAnchor_listAll(slots);
	
	scanKeys();
	while (1)
	{
		int pressed, held;
		IRQWait(1, IRQ_VBLANK);
		
		//restore the sprite being shown before anything else touches OAM
		if (shown >= 0)
		{
			OAM[shown*4] = attr[0];
			OAM[shown*4+1] = attr[1];
			shown = -1;
		}
		if (redraw)
		{
			draw_sprites(); //preview of the anchored sprites
			printAnchorEditor(moving, group, count ? slots[current] : 0, count, full);
			redraw = full = 0;
		}
		
		scanKeys();
		pressed = keysDown();
		held = keysHeld();
		
		if (pressed & KEY_B)
		{
			Anchors = backup; //cancel
			break;
		}
		if (pressed & KEY_START)
		{
			if (Anchors.count == 0 && !SpriteAnchor_hasLayers())
				Anchors.enabled = backup.enabled;
			break;
		}
		if (pressed & KEY_Y)
		{
			moving = !moving;
			redraw = 1;
		}
		else if (moving)
		{
			if (anchorEditorMove(group, pressed, held, &heldFrames))
				redraw = 1;
			if (pressed & KEY_X)
			{
				SpriteAnchor_moveGroup(group, -Anchors.dx[group], -Anchors.dy[group]);
				redraw = 1;
			}
		}
		else
		{
			if (pressed & (KEY_L | KEY_R))
			{
				group = (group + ((pressed & KEY_R) ? 1 : ANCHOR_GROUPS-1)) % ANCHOR_GROUPS;
				redraw = 1;
			}
			if (count > 0 && (pressed & (KEY_LEFT | KEY_RIGHT)))
			{
				current = (current + ((pressed & KEY_RIGHT) ? 1 : count-1)) % count;
				frame = 0;
				redraw = 1;
			}
			if (pressed & KEY_X)
			{
				SpriteAnchor_nextRange(group);
				redraw = 1;
			}
			if (count > 0 && (pressed & KEY_A))
			{
				full = !SpriteAnchor_toggle(slots[current], group);
				frame = 0;
				redraw = 1;
			}
			if (!redraw && count > 0)
			{
				shown = slots[current];
				showCandidate(shown, (frame & 8) != 0, attr);
				frame++;
			}
		}
	}
	
	draw_sprites();
	GFX.Sprites_table_dirty = 1;
	
	anchorEditorRelease();
}

enum { LAYER_CHOOSE = 0, LAYER_MOVE, LAYER_EXCLUDE };

typedef struct {
	int mode, layer, type;	//type = kind of exclusion rule
	int current, count;		//sprite being chosen, and how many the priority has
	int slots[128];
	int message;			//string ID of a warning, 0 = none
} t_layerEditor;

static void printLayerEditor(const t_layerEditor *ed)
{
	int group = Anchors.layerGroup[ed->layer]-1;
	clrscr();
	printf("----");
	if (ed->mode == LAYER_MOVE)
	{
		printf(GUI.string[IDS_ANCHOR_T_MOVE], group+1);
		printf(GUI.string[IDS_ANCHOR_T_OFFSET], Anchors.dx[group], Anchors.dy[group]);
		printf("%s", GUI.string[IDS_ANCHOR_T_DPAD]);
		printf("%s", GUI.string[IDS_ANCHOR_T_RESET]);
	}
	else if (ed->mode == LAYER_CHOOSE)
	{
		int i, excluded = 0;
		for (i = 0; i < ed->count; i++)
			excluded += SpriteAnchor_isExcluded(ed->slots[i]);
		printf(GUI.string[IDS_LA_T_LAYER], ed->layer);
		printf(GUI.string[IDS_LA_T_COUNT], ed->count, excluded);
		if (group < 0)
			printf("%s", GUI.string[IDS_LA_T_NOT_ANCHORED]);
		else
		{
			printf(GUI.string[IDS_LA_T_IN_GROUP], group+1);
			printf(GUI.string[IDS_ANCHOR_T_OFFSET], Anchors.dx[group], Anchors.dy[group]);
		}
		if (ed->message)
			printf("%s", GUI.string[ed->message]);
		printf("%s", GUI.string[IDS_LA_T_PICK]);
		printf("%s", GUI.string[IDS_LA_T_ASSIGN]);
		printf("%s", GUI.string[IDS_LA_T_EXCLUDE]);
	}
	else
	{
		printf(GUI.string[IDS_LA_T_EXCLUDING], ed->layer);
		printf("%s", GUI.string[IDS_LA_T_BY_PALETTE+ed->type]);
		if (ed->count == 0)
			printf("%s", GUI.string[IDS_LA_T_EMPTY]);
		else
		{
			int slot = ed->slots[ed->current];
			int affected[128];
			if (SpriteAnchor_getGroup(slot) >= 0)
				printf("%s", GUI.string[IDS_LA_T_OWN_ANCHOR]);
			else if (SpriteAnchor_isExcluded(slot))
				printf("%s", GUI.string[IDS_LA_T_OUT]);
			else
				printf("%s", GUI.string[IDS_LA_T_IN]);
			printf(GUI.string[IDS_LA_T_AFFECTS], SpriteAnchor_listAffected(slot, ed->type, ed->layer, affected));
		}
		if (ed->message)
			printf("%s", GUI.string[ed->message]);
		printf("%s", GUI.string[IDS_LA_T_SPRITE_TYPE]);
		printf("%s", GUI.string[IDS_LA_T_TOGGLE]);
	}
	printf("%s", GUI.string[IDS_ANCHOR_T_END]);
}

//Hides sprites for the blinking preview, remembering what was in OAM
static void blinkSprites(const int *slots, int count, uint16 *saved)
{
	int i;
	for (i = 0; i < count; i++)
	{
		saved[i] = OAM[slots[i]*4];
		OAM[slots[i]*4] = (saved[i] & ~0x0300) | 0x0200;
	}
}

static void unblinkSprites(const int *slots, int count, const uint16 *saved)
{
	int i;
	for (i = 0; i < count; i++)
		OAM[slots[i]*4] = saved[i];
}

//Freezes the game and lets the user anchor whole sprite priorities, leaving out some sprites
static void editAnchoredLayers()
{
	static t_anchorSettings backup;
	static t_layerEditor ed;
	static int blinking[128];
	static uint16 saved[128];
	int blinkCount = 0;
	int shown = -1; //OAM slot whose attributes were changed by showCandidate()
	uint16 attr[2];
	int redraw = 1, reload = 1, i;
	uint32 frame = 0, heldFrames = 0;
	
	if (!anchorEditorAllowed())
		return;
	
	backup = Anchors;
	Anchors.enabled = 1;
	memset(&ed, 0, sizeof(ed));
	//start on the first priority with sprites, preferring the ones already anchored
	for (i = ANCHOR_LAYERS-1; i >= 0; i--)
	{
		if (SpriteAnchor_listLayer(i, ed.slots) > 0)
			ed.layer = i;
	}
	for (i = ANCHOR_LAYERS-1; i >= 0; i--)
	{
		if (Anchors.layerGroup[i])
			ed.layer = i;
	}
	
	scanKeys();
	while (1)
	{
		int pressed, held;
		IRQWait(1, IRQ_VBLANK);
		
		//restore what the preview changed, newest first, before anything else touches OAM
		unblinkSprites(blinking, blinkCount, saved);
		blinkCount = 0;
		if (shown >= 0)
		{
			OAM[shown*4] = attr[0];
			OAM[shown*4+1] = attr[1];
			shown = -1;
		}
		if (reload)
		{
			ed.count = SpriteAnchor_listLayer(ed.layer, ed.slots);
			ed.current = 0;
			reload = 0;
			redraw = 1;
		}
		if (redraw)
		{
			draw_sprites(); //preview of the anchored sprites
			printLayerEditor(&ed);
			redraw = 0;
		}
		
		scanKeys();
		pressed = keysDown();
		held = keysHeld();
		
		if (pressed & KEY_B)
		{
			Anchors = backup; //cancel
			break;
		}
		if (pressed & KEY_START)
		{
			if (Anchors.count == 0 && !SpriteAnchor_hasLayers())
				Anchors.enabled = backup.enabled;
			break;
		}
		if (pressed)
		{
			ed.message = 0;
			frame = 0;
		}
		
		if (ed.mode == LAYER_MOVE)
		{
			int group = Anchors.layerGroup[ed.layer]-1;
			if (pressed & KEY_Y)
			{
				ed.mode = LAYER_CHOOSE;
				redraw = 1;
			}
			else if (pressed & KEY_X)
			{
				SpriteAnchor_moveGroup(group, -Anchors.dx[group], -Anchors.dy[group]);
				redraw = 1;
			}
			else if (anchorEditorMove(group, pressed, held, &heldFrames))
				redraw = 1;
		}
		else if (ed.mode == LAYER_CHOOSE)
		{
			if (pressed & (KEY_LEFT | KEY_RIGHT))
			{
				ed.layer = (ed.layer + ((pressed & KEY_RIGHT) ? 1 : ANCHOR_LAYERS-1)) % ANCHOR_LAYERS;
				reload = 1;
			}
			else if (pressed & KEY_A)
			{
				SpriteAnchor_nextLayerGroup(ed.layer);
				redraw = 1;
			}
			else if (pressed & KEY_Y)
			{
				if (Anchors.layerGroup[ed.layer])
				{
					ed.mode = LAYER_MOVE;
					heldFrames = 0;
				}
				else
					ed.message = IDS_LA_T_NEEDS_GROUP;
				redraw = 1;
			}
			else if (pressed & KEY_X)
			{
				ed.mode = LAYER_EXCLUDE;
				reload = 1;
			}
		}
		else
		{
			if (pressed & KEY_Y)
			{
				ed.mode = LAYER_CHOOSE;
				redraw = 1;
			}
			else if (ed.count > 0 && (pressed & (KEY_LEFT | KEY_RIGHT)))
			{
				ed.current = (ed.current + ((pressed & KEY_RIGHT) ? 1 : ed.count-1)) % ed.count;
				redraw = 1;
			}
			else if (pressed & KEY_X)
			{
				ed.type = (ed.type+1) % EXCLUDE_TYPES;
				redraw = 1;
			}
			else if (ed.count > 0 && (pressed & KEY_A))
			{
				if (!SpriteAnchor_toggleExclusion(ed.slots[ed.current], ed.type))
					ed.message = IDS_LA_T_FULL;
				redraw = 1;
			}
		}
		
		//blinking preview, not while moving so the result can be seen
		if (!redraw && !reload && ed.mode != LAYER_MOVE && ed.count > 0)
		{
			int hide = (frame & 8) != 0;
			if (ed.mode == LAYER_CHOOSE)
			{
				//the sprites of the priority, without the excluded ones
				if (hide)
				{
					for (i = 0; i < ed.count; i++)
					{
						if (!SpriteAnchor_isExcluded(ed.slots[i]))
							blinking[blinkCount++] = ed.slots[i];
					}
					blinkSprites(blinking, blinkCount, saved);
				}
			}
			else
			{
				//the chosen sprite, shown even if outside the screen, and all which would change with it
				int slot = ed.slots[ed.current];
				shown = slot;
				showCandidate(slot, hide, attr);
				if (hide)
				{
					int affected[128];
					int n = SpriteAnchor_listAffected(slot, ed.type, ed.layer, affected);
					for (i = 0; i < n; i++)
					{
						if (affected[i] != slot)
							blinking[blinkCount++] = affected[i];
					}
					blinkSprites(blinking, blinkCount, saved);
				}
			}
			frame++;
		}
	}
	
	draw_sprites();
	GFX.Sprites_table_dirty = 1;
	anchorEditorRelease();
}

//Opens the anchored sprites menu again, to refresh its check button and counter
static void showAnchorMenu()
{
	t_GUIScreen *scr = buildAnchorMenu();
	scr->handler = AnchorOptionsHandler;
	TGDSARM9Free(GUI.screen);
	GUI_switchScreen(scr);
}

int AnchorOptionsHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
	case GUI_DRAW:
		consoleClear(DefaultSessionConsole);
		return 0;
	case GUI_COMMAND:
		switch (param)
		{
		case 0: // anchor / move sprites
			editAnchoredSprites();
			showAnchorMenu();
			return 1;
		case 1: // anchor whole sprite priorities
			editAnchoredLayers();
			showAnchorMenu();
			return 1;
		case 2:
			Anchors.enabled = (int)arg >> 24;
			GFX.Sprites_table_dirty = 1;
			return 1;
		case 3: // remove all
			SpriteAnchor_clear();
			showAnchorMenu();
			return 1;
		case 11: // IDSAVE
			saveOptionsToConfig(SNES.ROM_info.title);
			return 1;
		case 10: // IDAPPLY
			TGDSARM9Free(GUI.screen);
			GUI.screen = NULL;
			GUI_switchScreen(scr_main);			
			return 1;
		}
		
		/////////////////////////////////////
		//uncaught events cause GUI closure
		default:{
			GUI.ScanJoypad = 0;
			SNES.Stopped = 0;
			GUI.exit = 1;
			GUI_deleteSelector(GUI.screen);
			GUI_switchScreen(scr_main);	
		}break;
		/////////////////////////////////////
		
	}
	return 0;
}

t_GUIScreen *buildAnchorMenu(){
	t_GUIScreen *scr = GUI_newScreen(12);
	
	GUI_setZone   (scr, 7, 0, 0, 256, 24); // Title zone
	GUI_linkObject(scr, 7, (void *)IDS_ANCHOR_MENU, GUIStatic_handler);
	
	GUI_setZone   (scr, 0, 4, 28, 252, 28+22); // Edit sprites button
	GUI_linkObject(scr, 0, GUI_PARAM(IDS_ANCHOR_EDIT), GUIStrButton_handler);
	GUI_setZone   (scr, 1, 4, 54, 252, 54+22); // Edit priorities button
	GUI_linkObject(scr, 1, GUI_PARAM(IDS_LAYER_ANCHOR_EDIT), GUIStrButton_handler);
	GUI_setZone   (scr, 4, 0, 80, 256, 80+16); // Number of anchored sprites
	GUI_linkObject(scr, 4, GUI_STATIC_LEFT(IDS_ANCHOR_COUNT, Anchors.count), GUIStaticEx_handler);
	
	GUI_setZone   (scr, 2, 4, 100, 20, 100+16); // Enable check button
	GUI_linkObject(scr, 2, GUI_CHOICE(IDS_CHECK, 2, Anchors.enabled), GUIChoiceButton_handler);
	GUI_setZone   (scr, 5, 24, 100, 256, 100+16);
	GUI_linkObject(scr, 5, GUI_STATIC_LEFT(IDS_ANCHOR_ENABLE, 0), GUIStaticEx_handler);
	
	GUI_setZone   (scr, 3, 4, 122, 252, 122+20); // Remove all button
	GUI_linkObject(scr, 3, GUI_PARAM(IDS_ANCHOR_CLEAR), GUIStrButton_handler);
	
	GUI_setZone   (scr, 6, 0, 150, 256, 150+16);
	GUI_linkObject(scr, 6, GUI_STATIC_LEFT(IDS_ANCHOR_NOTE, 0), GUIStaticEx_handler);
	
	GUI_setZone(scr, 10, 0, 192-20, 0+88, 192);
	GUI_setZone(scr, 11, 88+80, 192-20, 256, 192);	
	
	int i;
	for (i = 0; i < 10; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	scr->zones[7].font = &trebuchet_9_font;
	for (i = 10; i < 12; i++)
	{
		scr->zones[i].font = &trebuchet_9_font;		
		scr->zones[i].keymask = 0;	//set by GUI_linkStrButton() below
	}
	
	GUI_linkStrButton(scr, 10, IDS_OK, KEY_X);
	GUI_linkStrButton(scr, 11, IDS_SAVE, KEY_Y);
	
	scr->last_focus = 3;
	scr->incr_focus = 1;
	scr->flags = GUI_HANDLE_JOYPAD;	
	
	return scr;
}


int OptionsHandler(t_GUIZone *zone, int msg, int param, void *arg){
	switch (msg)
	{
	case GUI_DRAW:
		consoleClear(DefaultSessionConsole);
		break;
	case GUI_COMMAND:
		switch (param)
		{
		case 0: // OPTIONS SCREEN
		{
			t_GUIScreen *scr = buildScreenMenu();
			scr->handler = ScreenOptionsHandler;
			GUI_switchScreen(scr);
			return 1;			
		}
		case 1: // OPTIONS LAYERS
		{
			t_GUIScreen *scr = buildLayersMenu();
			scr->handler = LayersOptionsHandler;
			GUI_switchScreen(scr);
			return 0;
		}
		case 2: // Speed limit
			CFG.SpeedLimit = (int)arg >> 24;
			return 1;
		case 3:{ // Speed
			CFG.WaitVBlank = ((int)arg >> 24);
			if(CFG.WaitVBlank > 2){
				CFG.WaitVBlank = 0;
			}
			return 1;
		}break;	
		case 4: // Wait loop skipping
			CFG.WaitSkip = (int)arg >> 24;
			if(CFG.WaitSkip > WAIT_SKIP_AGGRESSIVE){
				CFG.WaitSkip = WAIT_SKIP_OFF;
			}
			IdleLoop_setMode(CFG.WaitSkip);
			return 1;
		
		case 5: // Automatic SRAM saving
			CFG.EnableSRAM = (int)arg >> 24;
			return 1;
		
		case 6:{ //reset cfg
			bool ret = resetSnemulDSConfig();
			GUI_printf("--");
			if(ret == true){
				GUI_printf("reset cfg OK");
			}
			else{
				GUI_printf("reset cfg Error");
			}
			return 1;
		}break;
		
		case 8:{ //GBA Macro Mode
			//GUI_printf("--");
			GUI.GBAMacroMode = (int)arg >> 24;
			if (!GUI.GBAMacroMode){
				//GUI_printf("GBA Macro Mode Disabled");
			}
			else{
				//GUI_printf("GBA Macro Mode Enabled");
			}
			return 1;
		}break;

		case 14: // IDSAVE			
			saveOptionsToConfig(SNES.ROM_info.title);
			return 1;						
		case 13: // IDAPPLY
		case 15: // IDCANCEL
			GUI_deleteSelector(GUI.screen);
			GUI_createMainMenu();
			return 1;
		}		
	}
	return 0;	
}



t_GUIScreen *buildOptionsMenu(){
	t_GUIScreen *scr = GUI_newScreen(18);
	
	GUI_setZone   (scr, 7, 0, 0, 256, 24); // Title zone
	GUI_linkObject(scr, 7, (void *)IDS_OPTIONS, GUIStatic_handler);

	GUI_setZone   (scr, 0, 0, 28, 124, 28+34); // -> Layers menu
	GUI_linkObject(scr, 0, GUI_PARAM(IDS_SCREEN), GUIStrButton_handler);
	
	//"Options -> Backgrouns & Sprites Options" SEGFAULTS
	GUI_setZone   (scr, 1, 132, 28, 256, 28+34); // -> Layers menu
	GUI_linkObject(scr, 1, GUI_PARAM(IDS_LAYERS), GUIStrButton_handler);	
	
	
	GUI_setZone   (scr, 9, 0, 104, 80, 104+16); // static
	GUI_linkObject(scr, 9, GUI_STATIC_LEFT(IDS_SPEED, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 3, 80, 104, 256, 104+16); // Speed
	GUI_linkObject(scr, 3, GUI_CHOICE(IDS_SPEED+1, 3, CFG.WaitVBlank), GUIChoiceButton_handler); // CFG.WaitVBlank == 0 = vblank disabled / CFG.WaitVBlank == 1 = vblank fast / CFG.WaitVBlank == 2 = vblank full
	
	
	GUI_setZone   (scr, 11, 24, 130, 256, 130+16); // Auto order static
	GUI_linkObject(scr, 11, GUI_STATIC_LEFT(IDS_AUTO_SRAM, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 5, 0, 130, 16, 130+16); // Automatic SRAM saving
	GUI_linkObject(scr, 5, GUI_CHOICE(IDS_CHECK, 2, CFG.EnableSRAM), GUIChoiceButton_handler);
	
	//scr instance , scr index, X pixel pos , pixel Y pos , zone Y, zone width
	GUI_setZone   (scr, 12, 90, 94, 100+16, 84+10); // static
	GUI_linkObject(scr, 12, GUI_STATIC_LEFT(IDS_RESETCFG, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 6, 100+24, 84, 256, 84+10); // reset snemul.cfg
	GUI_linkObject(scr, 6, GUI_CHOICE(IDS_RESETCFG+1, 1, 0), GUIChoiceButton_handler);
	
	int py = 131;
	int px = 240;
	GUI_setZone   (scr, 16, py + 28 /*px widget coord*/, py  /*py widget coord*/, 256, py+16); // GBA Macro Mode Auto order 
	GUI_linkObject(scr, 16, GUI_STATIC_LEFT(IDS_GBA_MACRO_MODE, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 8, px, py, px+16, py+16); // GBA Macro Mode button
	GUI_linkObject(scr, 8, GUI_CHOICE(IDS_CHECK, 2, GUI.GBAMacroMode), GUIChoiceButton_handler);
	
	GUI_setZone   (scr, 10, 0, 150, 104, 150+16); // static
	GUI_linkObject(scr, 10, GUI_STATIC_LEFT(IDS_WAIT_SKIP, 0), GUIStaticEx_handler);
	GUI_setZone   (scr, 4, 104, 150, 256, 150+16); // Wait loop skipping
	GUI_linkObject(scr, 4, GUI_CHOICE(IDS_WAIT_SKIP+1, 3, CFG.WaitSkip), GUIChoiceButton_handler);
	
	GUI_setZone   (scr, 2, 0, 66, 16, 66+16); // Speed limit check button
	GUI_linkObject(scr, 2, GUI_CHOICE(IDS_CHECK, 2, CFG.SpeedLimit), GUIChoiceButton_handler);
	GUI_setZone   (scr, 17, 24, 66, 256, 66+16); // static
	GUI_linkObject(scr, 17, GUI_STATIC_LEFT(IDS_SPEED_LIMIT, 0), GUIStaticEx_handler);
	
	// Three elements
	GUI_setZone(scr, 13, 0, 192-20, 0+88, 192);
	GUI_setZone(scr, 15, 88, 192-20, 88+80, 192);
	GUI_setZone(scr, 14, 88+80, 192-20, 256, 192);	
	
	int i;
	for (i = 0; i < 13; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	scr->zones[7].font = &trebuchet_9_font;
	for (i = 16; i < 18; i++)
	{
		scr->zones[i].font = &smallfont_7_font;
		scr->zones[i].keymask = KEY_A;
	}
	for (i = 13; i < 16; i++)
		scr->zones[i].font = &trebuchet_9_font;	
	
	GUI_linkStrButton(scr, 13, IDS_OK, KEY_X);
	GUI_linkStrButton(scr, 14, IDS_SAVE, KEY_Y);
	//GUI_linkStrButton(scr, 15, IDS_CANCEL, KEY_B);	

	scr->last_focus = 5;
	scr->incr_focus = 1;
	scr->flags = GUI_HANDLE_JOYPAD;	
	
	scr->handler = OptionsHandler;	
	
	return scr;
}



int MainScreenHandler(t_GUIZone *zone, int msg, int param, void *arg){
	int i;
	
	if (msg == GUI_DRAW)
		consoleClear(DefaultSessionConsole);
	if (msg == GUI_COMMAND)
	{	
		if (param == 0) // ROM list
		{
		    //////////////////////////Halt emu, give control to GUI, and wait for A/B events//////////////////////////
			SNES.Stopped = 1;
		    GUI.ScanJoypad = 1;

			clrscr();
			printf("----");
			printf("----");
			printf("----");
			
			printf("Want to Load Rom?");
			printf("(X) No.");
			printf("(Start) Yes.");
			bool wantToLoadFile = false;
			while(1 == 1){
				scanKeys();
				if(keysDown() & KEY_X){
					break;
				}
				if(keysDown() & KEY_START){
					wantToLoadFile = true;
					break;
				}
			}

			if(wantToLoadFile == true){
				handleROMSelect=true;
			}
			else{

				GUI_deleteSelector(GUI.screen); //prevents segfaults
				GUI_createMainMenu();	//Start GUI

				SNES.Stopped = 0;
		    	GUI.ScanJoypad = 0;
			}

			////////////////////////Halt emu, give control to GUI, and wait for A/B events end////////////////////////
			return 1;
		}
		if (param == 1 || param == 2) // Load / Save
		{
		    SNES.Stopped = 1;
		    GUI.ScanJoypad = 1;		    
	    	APU_pause();
		    	
			t_GUIScreen *scr = GUI_newList(8, 32, param == 1 ? IDS_LOAD_STATE : IDS_SAVE_STATE, &trebuchet_9_font);
			
			sint8 stateName[33];
			sint8 stateFile[256+1];
			strcpy(stateFile, CFG.ROMFile);
			strcpy(strrchr(stateFile, '.'), ".sml");
			
			for (i = 0; i < 8; i++)
			{
				if (get_snapshot_name(stateFile, i, stateName))
					GUI_setItem(scr, i, stateName, 32);
				else
					GUI_setItem(scr, i, "--Empty--", 32);
			}

			scr->handler = param == 1 ? LoadStateHandler : SaveStateHandler;
			GUI_switchScreen(scr);
		    return 1;			
		}
		if (param == 3) // Options
		{
			GUI_deleteSelector(GUI.screen); //prevents segfaults
			t_GUIScreen *scr = buildOptionsMenu();
			GUI_switchScreen(scr);
			return 1;
		}
		if (param == 4) // Jukebox
		{
			//////////////////////////Halt emu, give control to GUI, and wait for A/B events//////////////////////////
			SNES.Stopped = 1;
		    GUI.ScanJoypad = 1;
				
			handleSPCSelect=true;
		    ////////////////////////Halt emu, give control to GUI, and wait for A/B events end////////////////////////
		    
			return 1;		    
		}		
		if (param == 5) // Advanced
		{
			GUI_deleteSelector(GUI.screen); //prevents segfaults
			t_GUIScreen *scr = buildMenu(3, 1, &smallfont_7_font, &trebuchet_9_font);
			GUI_linkObject(scr, 9, (void *)IDS_ADVANCED, GUIStatic_handler);
			GUI_linkObject(scr, 0, GUI_PARAM(IDS_RESET), GUIStrButton_handler);
			GUI_linkObject(scr, 1, GUI_PARAM(IDS_SAVE_SRAM), GUIStrButton_handler);
			GUI_linkObject(scr, 2, "GFX Config", GUIStrButton_handler);
			
			GUI_linkStrButton(scr, 6, IDS_OK, KEY_A);
			
			scr->handler = AdvancedHandler;
			GUI_switchScreen(scr);
			return 1;
		}		
		if (param == 7) // HideGUI
		{
			GUI.hide = 1;
			
			//On touchscreen press (* icon), turn off a desired screen
			if(GUI.GBAMacroMode == true){
				TGDSLCDSwap();
				setBacklight(POWMAN_BACKLIGHT_BOTTOM_BIT);
			}
			else{
				setBacklight(POWMAN_BACKLIGHT_TOP_BIT);
			}
		}
		return 1;
	}
	return 0;
}


//Synchronous - Reentrant GUI handlers
//First time GUI File Handler.
char * GUI_getROMList(sint8 *rompath){
	switchToTGDSConsoleColors();
	GUI.ScanJoypad = 1;
	clrscr();
	char startPath[MAX_TGDSFILENAME_LENGTH+1];
	strcpy(startPath, rompath);
	
	char curFile[MAX_TGDSFILENAME_LENGTH+1];
	memset(curFile, 0, sizeof(curFile));
	memset(CFG.ROMFile, 0, sizeof(CFG.ROMFile));
	
	while( ShowBrowser((char *)startPath, (char *)curFile) == true ){	//as long you keep using directories it will be true
		
	}
	
	scanKeys();
	while(keysDown() & KEY_START){
		scanKeys();
	}
	
	strcpy(CFG.ROMFile, curFile);
	GUI.ScanJoypad = 0;
	switchToSnemulDSConsoleColors();
	return (char *)&CFG.ROMFile[0];
}

char * GUI_getSPCList(sint8 *spcpath){
	GUI.ScanJoypad = 1;
	
	clrscr();
	char startPath[MAX_TGDSFILENAME_LENGTH+1];
	strcpy(startPath, spcpath);
	
	char curFile[MAX_TGDSFILENAME_LENGTH+1];
	memset(curFile, 0, sizeof(curFile));
	memset(CFG.SPCFile, 0, sizeof(CFG.SPCFile));
	
	while( ShowBrowser((char *)startPath, (char *)curFile) == true ){	//as long you keep using directories it will be true
		
	}
	
	scanKeys();
	while(keysDown() & KEY_START){
		scanKeys();
	}
	
	strcpy(CFG.SPCFile, curFile);
	GUI.ScanJoypad = 0;
	return (char *)&CFG.SPCFile[0];
}


void GUI_deleteROMSelector(){
	GUI_deleteSelector(GUI.screen); // Should also delete dir_list
	consoleClear(DefaultSessionConsole);
}

void GUI_createMainMenu(){
	consoleClear(DefaultSessionConsole);
	
#if 1
	// Create Main screen
	scr_main = buildMenu(6, 1, &smallfont_7_font, &trebuchet_9_font);
	GUI_linkObject(scr_main, 9, RetTitleCompiledVersion(), GUIStatic_handler);
	
	GUI_setZone(scr_main, 7, 240, 0, 256, 16);
	scr_main->zones[7].font = &smallfont_7_font;
	GUI_linkObject(scr_main, 7,  "*", GUIStrButton_handler);
	
//	scr_main->img_list = img_list;
	scr_main->handler = MainScreenHandler;

	int i;
	for (i = 0; i < 6; i++)
	{
		GUI_linkObject(scr_main, i, GUI_PARAM(IDS_SELECT_ROM+i), GUIStrButton_handler);
	}
/*	GUI_linkObject(scr_main, 6,
			"\001 \002 \003 \004 \005 \006 \016 \017 \020 \021 \022 \023 \024",
			GUIStatic_handler);*/
#else
	
	GUI_loadPalette(get_config_string("GUI", "Palette", getfatfsPath("test.dat")));
	GUI.img_list = GUI_newImageList(32);
	
	scr_main = buildMainMenu();
	GUI_linkObject(scr_main, 9, SNEMULDS_TITLE, GUIStatic_handler);	
	
	scr_main->handler = MainScreenHandler;
#endif
	
	GUI_drawScreen(scr_main, NULL);
	GUI.screen = scr_main;
}


void GUI_getConfig(){
	CFG.GUISort = get_config_int("GUI", "FileChooserSort", 1);
	CFG.Language = get_config_int("GUI", "Language", -1);
	CFG.TopScreenEmu = get_config_int("GUI", "TopScreen", 1);
	if (CFG.Language != -1){
		GUI_setLanguage(CFG.Language);
	}
}

void	GUI_showROMInfos(int size){
    GUI_printf("%s %s ", _STR(IDS_TITLE), SNES.ROM_info.title);
    GUI_printf("%s %d bytes ", _STR(IDS_SIZE), size);
    if (SNES.HiROM) 
    	GUI_printf("%s HiROM ", _STR(IDS_ROM_TYPE));
    else 
    	GUI_printf("%s LoROM ", _STR(IDS_ROM_TYPE));
    GUI_printf("%s %s ", _STR(IDS_COUNTRY), SNES.ROM_info.countrycode < 2 ? "NTSC" : "PAL");	

	//Is CX4 coprocessor?
	if((u8)SNES.ROM_info.ROMtype == 0xf3){
		S9xInitC4(); //must be called after SNES mem allocation takes place
		CFG.CX4 = 1;
		GUI_printf("CX4 game detected.");
	}
}


int GUI_drawAlignText(t_GUIZone *zone, int flags, int y, int col, sint8 *text)
{
	int		width = zone->x2 - zone->x1;
	sint8	*subtext[8];
	int		cnt = 0;
	sint8	*cur_text = text;
	int		sy = 0;
	
	//printf("-> %s\n", text);
	subtext[0] = cur_text;
	while (GUI_getStrWidth(zone, subtext[cnt]) > width - 6)
	{
		sint8 *ptr = subtext[cnt]; 
		sint8 *good_space = NULL; // Position of the space to remove
		
		//printf("%s", ptr);
		
		do 
		{
			good_space = ptr; // Le bon espace est pour l'instant ici
			if (ptr > subtext[cnt])
			{
				*ptr++ = ' '; // Remet l'espace pour l'instant
			}
			ptr = strchr(ptr, ' '); // Prochain espace
			if (ptr == NULL)
				break; // plus d'espace
			*ptr = 0;			
		}
		while (GUI_getStrWidth(zone, subtext[cnt]) <= width-6); // Testons la taille
		
		if (ptr == NULL) 
		{
			// Nous avons touchÃ¯Â¿Â½ la fin de la chaine
			if (good_space == subtext[cnt]) // Pas d'espace positionnÃ¯Â¿Â½, plus rien Ã¯Â¿Â½ faire
				break;
			// S'il on est lÃ¯Â¿Â½ c'est qui faut couper la chaine avant
		}
		
		if (good_space != subtext[cnt]) // Si l'espace a Ã¯Â¿Â½tÃ¯Â¿Â½ positionnÃ¯Â¿Â½
		{
			if (ptr)
				*ptr = ' '; // Le dernier essai doit Ã¯Â¿Â½tre effacÃ¯Â¿Â½
			*good_space = 0; // Le bon espace est marquÃ¯Â¿Â½
		} else
			good_space = ptr; // Pas de bon espace, alors coupons un mot trop grand
				
		cur_text = good_space+1; // Nouveau mot aprÃ¯Â¿Â½s l'espace
		//printf("=> %s", cur_text);		
		subtext[++cnt] = cur_text; 
	}
	
	int y0 = y - GUI_getFontHeight(zone)*(cnt+1) / 2;
	
	//printf("%d\n", cnt);
	
	int i;
	for (i = 0; i < cnt+1; i++)
	{
		int x0 = 0;
		switch (flags)
		{
		case GUI_TEXT_ALIGN_CENTER:
			x0 = width / 2 - GUI_getStrWidth(zone, subtext[i]) / 2; break;
		case GUI_TEXT_ALIGN_LEFT:
			x0 = 0; break;
		case GUI_TEXT_ALIGN_RIGHT:
			x0 = width - GUI_getStrWidth(zone, subtext[i]); break;
		}
		
		//printf("%d %d %s\n", x0, y0 + (GUI_getFontHeight(zone)-1)*i, subtext[i]);
		bool readAndBlendFromVRAM = true;	//we blend old vram characters here since it may have other valid pixel values, such as background color
		GUI_drawText(zone, x0, y0 + (GUI_getFontHeight(zone)-1)*i, col, subtext[i],readAndBlendFromVRAM);
		if (i < cnt)
			subtext[i][strlen(subtext[i])] = ' ';
		sy += GUI_getFontHeight(zone);
	}
	return sy;
}