//Per game settings, stored next to the ROM: "game.smc" -> "game.ini"
//
//They have their own small file instead of a section in snemul.cfg: that file is held in RAM
//one allocation per line, so growing it with every game quickly runs out of memory.

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "cfg.h"
#include "gfx.h"
#include "apu.h"
#include "fs.h"
#include "guiTGDS.h"
#include "main.h"
#include "gamecfg.h"
#include "idleloop.h"

#define GAMECFG_MAX_SIZE	3584

extern int _offsetY_tab[4];
extern void PPU_ChangeLayerConf(int i);

typedef struct {
	const char *name;
	int offset;
	int min, max;
} t_gameKey;

#define KEY(name, field, min, max)	{ name, offsetof(t_gameSettings, field), min, max }

enum { KEY_SRAM = 0, KEY_MACRO, KEY_BG3PRIO };	//the first keys of the table, see GameCfg_load()

static const t_gameKey gameKeys[] = {
	KEY("SRAMSaving", sramSaving, 0, 1),
	KEY("GBAMacroMode", gbaMacroMode, 0, 1),
	KEY("BG3TilePriority", bg3TilePriority, 0, 1),
	KEY("HUD", hud, 0, 3),
	KEY("HUDLayers", hudLayers, 0, 7),
	KEY("YScroll", yscroll, 0, 3),
	KEY("Scaling", scaled, 0, 2),
	KEY("CamLostReturn", camLostReturn, 0, 1),
	KEY("CamInstant", camInstant, 0, 1),
	KEY("AnchorsEnabled", anchors.enabled, 0, 1),
	KEY("AnchorGroup1X", anchors.dx[0], -ANCHOR_MAX_DX, ANCHOR_MAX_DX),
	KEY("AnchorGroup1Y", anchors.dy[0], -ANCHOR_MAX_DY, ANCHOR_MAX_DY),
	KEY("AnchorGroup2X", anchors.dx[1], -ANCHOR_MAX_DX, ANCHOR_MAX_DX),
	KEY("AnchorGroup2Y", anchors.dy[1], -ANCHOR_MAX_DY, ANCHOR_MAX_DY),
	KEY("AnchorGroup3X", anchors.dx[2], -ANCHOR_MAX_DX, ANCHOR_MAX_DX),
	KEY("AnchorGroup3Y", anchors.dy[2], -ANCHOR_MAX_DY, ANCHOR_MAX_DY),
	KEY("AnchorGroup4X", anchors.dx[3], -ANCHOR_MAX_DX, ANCHOR_MAX_DX),
	KEY("AnchorGroup4Y", anchors.dy[3], -ANCHOR_MAX_DY, ANCHOR_MAX_DY),
	KEY("AnchorGroup1Range", anchors.vrange[0], 0, ANCHOR_RANGES-1),
	KEY("AnchorGroup2Range", anchors.vrange[1], 0, ANCHOR_RANGES-1),
	KEY("AnchorGroup3Range", anchors.vrange[2], 0, ANCHOR_RANGES-1),
	KEY("AnchorGroup4Range", anchors.vrange[3], 0, ANCHOR_RANGES-1),
	KEY("AnchorPriority0Group", anchors.layerGroup[0], 0, ANCHOR_GROUPS),
	KEY("AnchorPriority1Group", anchors.layerGroup[1], 0, ANCHOR_GROUPS),
	KEY("AnchorPriority2Group", anchors.layerGroup[2], 0, ANCHOR_GROUPS),
	KEY("AnchorPriority3Group", anchors.layerGroup[3], 0, ANCHOR_GROUPS),
	KEY("CamFollow", cam.follow, 0, 1),
	KEY("CamHasSprite", cam.hasSprite, 0, 1),
	KEY("CamSlot", cam.slot, 0, 127),
	KEY("CamTile", cam.tile, 0, 511),
	KEY("CamPalette", cam.palette, 0, 7),
	KEY("CamSize", cam.size, 8, 64),
	KEY("LayersConf", layersConf, 0, 10),
	KEY("Layer1Priority", layerPr[0], 0, 4),
	KEY("Layer2Priority", layerPr[1], 0, 4),
	KEY("Layer3Priority", layerPr[2], 0, 4),
	KEY("Layer4Priority", layerPr[3], 0, 4),
	KEY("LayersEnabled", layersOn, 0, 31),
	KEY("Sound", sound, 0, 1),
	KEY("Speed", speed, 0, 2),
	KEY("WaitSkip", waitSkip, 0, 2),
	KEY("SpeedLimit", speedLimit, 0, 1),
	KEY("TilePriorityBG", tilePriorityBG, -1, 3),
	KEY("BlankTile", blankTile, 0, 999),
	KEY("SpritePriority1", spritePr[0], 0, 3),
	KEY("SpritePriority2", spritePr[1], 0, 3),
	KEY("SpritePriority3", spritePr[2], 0, 3),
	KEY("SpritePriority4", spritePr[3], 0, 3),
};
#define NB_KEYS	((int)(sizeof(gameKeys)/sizeof(gameKeys[0])))

#define VALUE(s, k)	(*(int *)((char *)(s) + gameKeys[k].offset))

static char gameCfgBuf[GAMECFG_MAX_SIZE+32];

//The first keys of the table are not reset when a game is loaded. Remember what they were before 
//a game got its own values, to not carry them over to the next game
static int previous[KEY_BG3PRIO+1];
static unsigned int overridden = 0;

#define SESSION_KEYS	((1u << (KEY_BG3PRIO+1)) - 1)

void GameCfg_collect(t_gameSettings *s)
{
	int i;
	memset(s, 0, sizeof(*s));
	s->hud = CFG.BG3Squish;
	s->hudLayers = CFG.HUDLayers;
	s->yscroll = CFG.YScroll; //the menu value, GFX.YScroll may belong to the sprite camera
	s->scaled = CFG.Scaled;
	s->camLostReturn = CFG.CamLostReturn;
	s->camInstant = CFG.CamInstant;
	s->anchors = Anchors;
	SpriteCam_getState(&s->cam);
	s->layersConf = CFG.LayersConf;
	for (i = 0; i < 4; i++)
	{
		s->layerPr[i] = CFG.LayerPr[i];
		s->spritePr[i] = CFG.SpritePr[i];
	}
	s->layersOn = CFG.BG_Layer & 0x1F;
	s->sound = CFG.Sound_output ? 1 : 0;
	s->speed = CFG.WaitVBlank;
	s->waitSkip = CFG.WaitSkip;
	s->speedLimit = CFG.SpeedLimit;
	s->sramSaving = CFG.EnableSRAM ? 1 : 0;
	s->gbaMacroMode = GUI.GBAMacroMode ? 1 : 0;
	s->tilePriorityBG = CFG.TilePriorityBG;
	s->bg3TilePriority = CFG.BG3TilePriority ? 1 : 0;
	s->blankTile = CFG.Debug2;
}

void GameCfg_apply(const t_gameSettings *s)
{
	int i;
	CFG.BG3Squish = s->hud;
	CFG.HUDLayers = s->hudLayers;
	CFG.YScroll = s->yscroll;
	GFX.YScroll = _offsetY_tab[CFG.YScroll];
	CFG.Scaled = s->scaled;
	CFG.CamLostReturn = s->camLostReturn;
	CFG.CamInstant = s->camInstant;
	Anchors = s->anchors;
	SpriteCam_setState(&s->cam);
	
	if (s->layersConf < 10)
		PPU_ChangeLayerConf(s->layersConf); //also sets LayerPr[]
	else
	{
		CFG.LayersConf = s->layersConf;
		for (i = 0; i < 4; i++)
			CFG.LayerPr[i] = s->layerPr[i];
	}
	CFG.BG_Layer = (CFG.BG_Layer & ~0x1F) | s->layersOn;
	
	if ((CFG.Sound_output ? 1 : 0) != s->sound)
	{
		//same steps than the Sound check button
		APU_pause();
		CFG.Sound_output = s->sound;
		if (!CFG.Sound_output)
			APU_clear();
		APU_pause();
	}
	CFG.WaitVBlank = s->speed;
	CFG.WaitSkip = s->waitSkip;
	CFG.SpeedLimit = s->speedLimit;
	IdleLoop_setMode(CFG.WaitSkip);
	CFG.EnableSRAM = s->sramSaving;
	GUI.GBAMacroMode = s->gbaMacroMode;
	
	CFG.TilePriorityBG = s->tilePriorityBG;
	CFG.BG3TilePriority = s->bg3TilePriority;
	CFG.Debug2 = s->blankTile;
	for (i = 0; i < 4; i++)
		CFG.SpritePr[i] = s->spritePr[i];
	GFX.Sprites_table_dirty = 1;
}

//File name for the current game. Returns 0 if there is no game
static int GameCfg_path(char *path)
{
	char *dot, *slash;
	if (CFG.ROMFile[0] == '\0')
		return 0;
	strcpy(path, CFG.ROMFile);
	dot = strrchr(path, '.');
	slash = strrchr(path, '/');
	if (dot != NULL && (slash == NULL || dot > slash))
		*dot = '\0';
	strcat(path, ".ini");
	return 1;
}

//Reads the file into gameCfgBuf, returns its size or -1
static int GameCfg_readFile(char *path)
{
	int size = FS_getFileSizeFatFS(path);
	if (size <= 0 || size >= GAMECFG_MAX_SIZE)
		return -1;
	if (FS_loadFileFatFS(path, gameCfgBuf, size) < 0)
		return -1;
	gameCfgBuf[size] = '\0';
	return size;
}

int GameCfg_save()
{
	static char text[GAMECFG_MAX_SIZE];
	char path[MAX_TGDSFILENAME_LENGTH+8];
	t_gameSettings s;
	int i, len;
	
	if (!GameCfg_path(path))
		return 0;
	GameCfg_collect(&s);
	
	len = sprintf(text, "# SNEmulDS game settings\n");
	for (i = 0; i < NB_KEYS && len < GAMECFG_MAX_SIZE-40; i++)
		len += sprintf(text+len, "%s=%d\n", gameKeys[i].name, VALUE(&s, i));
	for (i = 0; i < s.anchors.count && len < GAMECFG_MAX_SIZE-40; i++)
	{
		const t_anchor *a = &s.anchors.list[i]; //group,x,y,size,palette
		len += sprintf(text+len, "Anchor=%d,%d,%d,%d,%d\n", a->group, a->x, a->y, a->size, a->palette);
	}
	for (i = 0; i < s.anchors.excludedCount && len < GAMECFG_MAX_SIZE-40; i++)
	{
		const t_exclusion *e = &s.anchors.excluded[i]; //type,x,y,tile,size,palette
		len += sprintf(text+len, "Exclude=%d,%d,%d,%d,%d,%d\n", e->type, e->x, e->y, e->tile, e->size, e->palette);
	}
	
	FS_saveFileFatFS(path, text, len, false);
	
	//read it back: only report success if the card really has it
	memset(gameCfgBuf, 0, sizeof(gameCfgBuf));
	if (GameCfg_readFile(path) != len || memcmp(gameCfgBuf, text, len) != 0)
		return 0;
	overridden = SESSION_KEYS; //the values in use belong to this game now
	return 1;
}

void GameCfg_startupModeEnabled()
{
	//GBA macro mode chosen at boot stays for the whole session
	previous[KEY_SRAM] = 1;
	previous[KEY_MACRO] = 1;
}

//Reads "count" comma separated numbers within their limits, returns 0 if the text is not valid
static int GameCfg_parseList(const char *text, int *v, const int *min, const int *max, int count)
{
	int i;
	for (i = 0; i < count; i++)
	{
		char *numberEnd;
		long n = strtol(text, &numberEnd, 10);
		if (numberEnd == text || n < min[i] || n > max[i] || (i < count-1 && *numberEnd != ','))
			return 0;
		v[i] = n;
		text = numberEnd+1;
	}
	return 1;
}

//Adds an anchored sprite from "group,x,y,size,palette", ignoring invalid ones
static void GameCfg_parseAnchor(const char *text, t_anchorSettings *anchors)
{
	static const int min[5] = { 0, -64, -64, 8, 0 };
	static const int max[5] = { ANCHOR_GROUPS-1, 255, 255, 64, 7 };
	int v[5];
	t_anchor *a;
	
	if (!GameCfg_parseList(text, v, min, max, 5))
		return;
	if (anchors->count >= ANCHOR_MAX)
		return;
	a = &anchors->list[anchors->count++];
	a->group = v[0];
	a->x = v[1];
	a->y = v[2];
	a->size = v[3];
	a->palette = v[4];
	a->unused = 0;
}

//Adds an exclusion rule from "type,x,y,tile,size,palette", ignoring invalid ones
static void GameCfg_parseExclusion(const char *text, t_anchorSettings *anchors)
{
	static const int min[6] = { 0, -64, -64, 0, 8, 0 };
	static const int max[6] = { EXCLUDE_TYPES-1, 255, 255, 511, 64, 7 };
	int v[6];
	t_exclusion *e;
	
	if (!GameCfg_parseList(text, v, min, max, 6) || anchors->excludedCount >= EXCLUDE_MAX)
		return;
	e = &anchors->excluded[anchors->excludedCount++];
	e->type = v[0];
	e->x = v[1];
	e->y = v[2];
	e->tile = v[3];
	e->size = v[4];
	e->palette = v[5];
	e->unused = 0;
}

//Overrides in s the settings found in the text. Returns a bit mask of the first 32 keys found
static unsigned int GameCfg_parse(char *text, t_gameSettings *s)
{
	unsigned int found = 0;
	char *line = text;
	s->anchors.count = 0;
	memset(s->anchors.list, 0, sizeof(s->anchors.list));
	s->anchors.excludedCount = 0;
	memset(s->anchors.excluded, 0, sizeof(s->anchors.excluded));
	while (*line)
	{
		char *end = line + strcspn(line, "\r\n");
		char *equal = memchr(line, '=', end-line);
		if (strncmp(line, "Anchor=", 7) == 0)
			GameCfg_parseAnchor(line+7, &s->anchors);
		else if (strncmp(line, "Exclude=", 8) == 0)
			GameCfg_parseExclusion(line+8, &s->anchors);
		else if (equal != NULL && line[0] != '#')
		{
			int i;
			for (i = 0; i < NB_KEYS; i++)
			{
				if ((int)strlen(gameKeys[i].name) == equal-line && 
					strncmp(line, gameKeys[i].name, equal-line) == 0)
				{
					char *numberEnd;
					long v = strtol(equal+1, &numberEnd, 10);
					if (numberEnd != equal+1 && v >= gameKeys[i].min && v <= gameKeys[i].max)
					{
						VALUE(s, i) = v;
						if (i < 32)
							found |= 1u << i;
					}
					break;
				}
			}
		}
		line = end + strspn(end, "\r\n");
	}
	return found;
}

int GameCfg_load()
{
	char path[MAX_TGDSFILENAME_LENGTH+8];
	t_gameSettings s;
	unsigned int found, restore = overridden;
	int i;
	
	GameCfg_collect(&s);
	for (i = 0; i <= KEY_BG3PRIO; i++)
	{
		if (restore & (1u << i))
			VALUE(&s, i) = previous[i];
		previous[i] = VALUE(&s, i);
	}
	overridden = 0;
	
	if (!GameCfg_path(path) || GameCfg_readFile(path) < 0)
	{
		if (restore)
			GameCfg_apply(&s);
		return 0;
	}
	
	found = GameCfg_parse(gameCfgBuf, &s);
	overridden = found & SESSION_KEYS;
	GameCfg_apply(&s);
	return 1;
}
