//Vertical camera that follows a sprite chosen by the user, by moving GFX.YScroll
//
//Games often move a character to another OAM slot, or change its tile number when animating,
//so the sprite is tracked by slot, tile, palette, size and distance to its last position.

#include "common.h"
#include "cfg.h"
#include "gfx.h"
#include "ppu.h"
#include "spritecam.h"

#define CAM_DEAD_ZONE		8	//px the sprite may move from the screen center without moving the camera
#define CAM_MAX_STEP		2	//max camera speed, px per SNES frame
#define CAM_GRACE_FRAMES	30	//frames a sprite may vanish (ie. damage blinking) before it counts as gone
#define CAM_MAX_JUMP		32	//max distance a sprite moves in a frame
#define CAM_NEAR			8	//max distance to accept a sprite that changed both slot and tile

extern int _offsetY_tab[4];

typedef struct {
	int slot, tile, palette, w, h;
	int x, y;
} t_camSprite;

static t_camSprite	camTarget;		//last known state of the followed sprite
static int			camHasTarget = 0;
static int			camSelectedSlot, camSelectedTile;
static int			camSelectedPalette, camSelectedSize;
static int			camFollow = 0;
static int			camControlling = 0;
static int			camLostFrames = 0;

//Reads an OAM slot, returns 0 if it isn't shown
static int SpriteCam_read(int i, t_camSprite *s)
{
	//small/large sizes for each value of OBSEL (register 0x2101) bits 5..7
	static const unsigned char sizes[8][2] = { {8,16}, {8,32}, {8,64}, {16,32}, {16,64}, {32,64}, {16,32}, {16,32} };
	int large;
	
	if (((uint32 *)GFX.spr_info)[i] == 0)
		return 0;
	//same visibility rule than draw_sprites()
	if (GFX.spr_info[i].pos_y >= 224 && GFX.spr_info[i].pos_y <= 240)
		return 0;
	
	large = (GFX.spr_info_ext[i>>2] & (1 << (((i&3)<<1)+1))) != 0;
	s->slot = i;
	s->tile = GFX.spr_info[i].fst_tile;
	s->palette = GFX.spr_info[i].palette;
	s->w = s->h = sizes[(PPU_PORT[0x01]>>5)&7][large];
	s->x = (int)GFX.spr_info[i].pos_x SPRITE_ADD_X(i);
	s->y = GFX.spr_info[i].pos_y;
	if (s->y > 240)
		s->y -= 256; //partially above the screen
	
	if (s->x + s->w <= 0 || s->x >= 256)
		return 0;
	if (s->y + s->h <= 0)
		return 0;
	return 1;
}

int SpriteCam_listVisible(int *slots)
{
	t_camSprite s;
	int xs[128];
	int i, j, count = 0;
	
	for (i = 0; i < 128; i++)
	{
		int top, key;
		if (!SpriteCam_read(i, &s))
			continue;
		top = s.y + 1 - GFX.YScroll; //DS line, as in draw_sprites()
		if (top + s.h <= 0 || top >= 192)
			continue;
		key = (s.x + 512)*512 + s.y + 256;
		for (j = count; j > 0 && xs[j-1] > key; j--)
		{
			xs[j] = xs[j-1];
			slots[j] = slots[j-1];
		}
		xs[j] = key;
		slots[j] = i;
		count++;
	}
	return count;
}

void SpriteCam_reset()
{
	camHasTarget = 0;
	camFollow = 0;
	camControlling = 0;
	camLostFrames = 0;
}

void SpriteCam_select(int slot)
{
	if (slot < 0 || slot > 127 || !SpriteCam_read(slot, &camTarget))
		return;
	camHasTarget = 1;
	camSelectedSlot = slot;
	camSelectedTile = camTarget.tile;
	camSelectedPalette = camTarget.palette;
	camSelectedSize = camTarget.w;
	camFollow = 1;
	camLostFrames = 0;
}

int SpriteCam_getSelectedSlot()
{
	return camHasTarget ? camSelectedSlot : -1;
}

void SpriteCam_setFollow(int enabled)
{
	//the game kept running while the camera was off: only accept a clear match
	if (enabled && !camFollow)
		camLostFrames = CAM_GRACE_FRAMES;
	camFollow = enabled;
}

void SpriteCam_getState(t_spriteCamState *state)
{
	state->follow = camFollow;
	state->hasSprite = camHasTarget;
	state->slot = camHasTarget ? camSelectedSlot : 0;
	state->tile = camHasTarget ? camSelectedTile : 0;
	state->palette = camHasTarget ? camSelectedPalette : 0;
	state->size = camHasTarget ? camSelectedSize : 8;
}

void SpriteCam_setState(const t_spriteCamState *state)
{
	camFollow = state->follow;
	camHasTarget = state->hasSprite;
	camSelectedSlot = state->slot;
	camSelectedTile = state->tile;
	camSelectedPalette = state->palette;
	camSelectedSize = state->size;
	
	camTarget.slot = state->slot;
	camTarget.tile = state->tile;
	camTarget.palette = state->palette;
	camTarget.w = camTarget.h = state->size;
	camTarget.x = camTarget.y = 0;
	//its position is unknown: only accept a clear match
	camLostFrames = CAM_GRACE_FRAMES;
}

int SpriteCam_getFollow()
{
	return camFollow;
}

int SpriteCam_isControllingScroll()
{
	return camControlling;
}

static int SpriteCam_abs(int v)
{
	return v < 0 ? -v : v;
}

//Looks for the followed sprite. Returns 0 if there is no clear match
static int SpriteCam_find(t_camSprite *found)
{
	t_camSprite s;
	int i;
	
	if (camLostFrames < CAM_GRACE_FRAMES)
	{
		//Look around the last position
		int bestScore = 0x7FFFFFFF;
		int maxDist = CAM_MAX_JUMP + camLostFrames;
		for (i = 0; i < 128; i++)
		{
			int dist, sameTile, sameSlot, score;
			if (!SpriteCam_read(i, &s))
				continue;
			if (s.palette != camTarget.palette || s.w != camTarget.w)
				continue;
			dist = SpriteCam_abs(s.x - camTarget.x) + SpriteCam_abs(s.y - camTarget.y);
			sameTile = (s.tile == camTarget.tile || s.tile == camSelectedTile);
			sameSlot = (s.slot == camTarget.slot);
			if (dist > maxDist || (!sameTile && !sameSlot && dist > CAM_NEAR))
				continue;
			score = dist + (sameTile ? 0 : 24) + (sameSlot ? 0 : 8);
			if (score < bestScore)
			{
				bestScore = score;
				*found = s;
			}
		}
		return bestScore != 0x7FFFFFFF;
	}
	
	//Gone for a while (new room, respawn...): only accept an identical looking sprite, 
	//either in the same slot or the only one of its kind
	{
		int matches = 0;
		for (i = 0; i < 128; i++)
		{
			if (!SpriteCam_read(i, &s))
				continue;
			if (s.palette != camTarget.palette || s.w != camTarget.w ||
				(s.tile != camTarget.tile && s.tile != camSelectedTile))
				continue;
			if (s.slot == camTarget.slot)
			{
				*found = s;
				return 1;
			}
			*found = s;
			matches++;
		}
		return matches == 1;
	}
}

void SpriteCam_update()
{
	int scroll, wanted, maxScroll;
	t_camSprite found;
	
	if (!camFollow || !camHasTarget || CFG.Scaled != 0)
	{
		if (camControlling)
		{
			//give the screen back to the YScroll chosen in the menu
			camControlling = 0;
			GFX.YScroll = _offsetY_tab[CFG.YScroll];
			GFX.Sprites_table_dirty = 1;
		}
		return;
	}
	camControlling = 1;
	
	scroll = wanted = GFX.YScroll;
	if (SpriteCam_find(&found))
	{
		//scroll value that would put the sprite at the center of the DS screen
		int centered = found.y + 1 + found.h/2 - 192/2;
		camTarget = found;
		camLostFrames = 0;
		if (centered > scroll + CAM_DEAD_ZONE)
			wanted = centered - CAM_DEAD_ZONE;
		else if (centered < scroll - CAM_DEAD_ZONE)
			wanted = centered + CAM_DEAD_ZONE;
	}
	else
	{
		if (camLostFrames < CAM_GRACE_FRAMES)
			camLostFrames++;
		else if (CFG.CamLostReturn)
			wanted = _offsetY_tab[CFG.YScroll];
		//else the camera stays frozen
	}
	
	//never show lines outside the SNES picture (224 or 239 lines)
	maxScroll = (GFX.ScreenHeight > 224 ? 239 : 224) - 192;
	if (wanted < 0)
		wanted = 0;
	if (wanted > maxScroll)
		wanted = maxScroll;
	
	if (wanted > scroll + CAM_MAX_STEP)
		wanted = scroll + CAM_MAX_STEP;
	if (wanted < scroll - CAM_MAX_STEP)
		wanted = scroll - CAM_MAX_STEP;
	
	if (wanted != scroll)
	{
		GFX.YScroll = wanted;
		GFX.Sprites_table_dirty = 1; //sprites must move together with the backgrounds
	}
}
