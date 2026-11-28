//Per game settings, stored next to the ROM: "game.smc" -> "game.ini" (like "game.SRM")
#ifndef __gamecfg_h__
#define __gamecfg_h__

#include "spritecam.h"
#include "spriteanchor.h"

//Every setting the user can change from the menus
typedef struct {
	//Screen menu
	int hud, hudLayers, yscroll, scaled;
	//Sprite camera menu
	int camLostReturn, camInstant;
	t_spriteCamState cam;
	//Anchored sprites menu
	t_anchorSettings anchors;
	//Layers menu
	int layersConf, layerPr[4], layersOn;
	//Options menu
	int sound, speed, waitSkip, speedLimit, sramSaving, gbaMacroMode;
	//GFX config menu
	int tilePriorityBG, bg3TilePriority, blankTile, spritePr[4];
} t_gameSettings;

#ifdef __cplusplus
extern "C" {
#endif

extern void	GameCfg_collect(t_gameSettings *s);		//reads the settings in use
extern void	GameCfg_apply(const t_gameSettings *s);	//makes them the settings in use
extern int	GameCfg_save();							//saves for the current game, returns 1 if it worked
extern int	GameCfg_load();							//applies the current game's file, returns 0 if there is none
extern void	GameCfg_startupModeEnabled();			//call if GBA macro mode is chosen at boot

#ifdef __cplusplus
}
#endif

#endif
