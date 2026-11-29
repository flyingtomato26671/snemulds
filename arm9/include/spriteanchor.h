//Anchored sprites: sprites chosen by the user that ignore the vertical scroll (YScroll and the
//sprite camera) and can be moved around the DS screen. Several can be anchored, in groups that
//each have their own offset. Only the drawing changes, the game doesn't know.
//
//Whole sprite priorities (the SNES "sub layers", 0-3) can be anchored too, leaving out some sprites.
//A sprite anchored on its own wins over the exclusions, which only apply to the priorities.
#ifndef __spriteanchor_h__
#define __spriteanchor_h__

#define ANCHOR_MAX		32
#define ANCHOR_GROUPS	4
#define ANCHOR_BASE_Y	16	//SNES line shown at the top of the DS screen for anchored sprites with no offset
#define ANCHOR_MAX_DX	256
#define ANCHOR_MAX_DY	240
#define ANCHOR_LAYERS	4	//SNES sprite priorities
#define EXCLUDE_MAX		24
#define ANCHOR_RANGES	5	//how far up or down from where it was anchored a sprite is still recognised

//An anchored sprite is recognised by its position in the game, size and palette. Its tile number 
//and OAM slot are ignored, as counters change digits and games reorder their sprites.
//Each group may also accept sprites at other heights, for the HUDs the game moves up and down
typedef struct {
	short x, y;
	unsigned char size, palette, group, unused;
} t_anchor;

//What an exclusion rule looks at
#define EXCLUDE_PALETTE		0	//every sprite with this palette: whole characters, moving or animated
#define EXCLUDE_GRAPHIC		1	//same tile, size and palette, anywhere
#define EXCLUDE_POSITION	2	//same position, size and palette: still things which change graphic
#define EXCLUDE_TYPES		3

typedef struct {
	short x, y, tile;
	unsigned char size, palette, type, unused;
} t_exclusion;

typedef struct {
	int enabled;
	int dx[ANCHOR_GROUPS], dy[ANCHOR_GROUPS];
	int vrange[ANCHOR_GROUPS];	//0..ANCHOR_RANGES-1, see SpriteAnchor_rangePixels()
	int count;
	t_anchor list[ANCHOR_MAX];
	int layerGroup[ANCHOR_LAYERS];	//0 = priority not anchored, otherwise its group + 1
	int excludedCount;
	t_exclusion excluded[EXCLUDE_MAX];
} t_anchorSettings;

#ifdef __cplusplus
extern "C" {
#endif

extern t_anchorSettings	Anchors;

extern void	SpriteAnchor_reset();
extern void	SpriteAnchor_clear();							//releases every sprite and sets the offsets to 0
extern int	SpriteAnchor_getGroup(int slot);				//group of the sprite in this OAM slot, or -1
//Anchors the sprite to the group (moving it if it was in another one), or releases it if it was
//already in that group. Returns 0 if the list is full
extern int	SpriteAnchor_toggle(int slot, int group);
extern int	SpriteAnchor_countGroup(int group);
extern void	SpriteAnchor_moveGroup(int group, int dx, int dy);	//adds to the group's offset
//Height tolerance of the group in pixels: 0 = same height only, -1 = any height
extern int	SpriteAnchor_rangePixels(int group);
extern void	SpriteAnchor_nextRange(int group);
//If the sprite is anchored, returns 1 and its position on the DS screen. *visible = 0 if outside it
extern int	SpriteAnchor_place(int slot, int *screenX, int *screenY, int *visible);
//Sprite priority (0-3) of the sprite in this OAM slot
extern int	SpriteAnchor_priority(int slot);
//Priority "layer": none -> group 1 -> ... -> group 4 -> none
extern void	SpriteAnchor_nextLayerGroup(int layer);
extern int	SpriteAnchor_hasLayers();
extern int	SpriteAnchor_isExcluded(int slot);
//Excludes the sprite with a rule of this type or, if it was already excluded, removes every rule 
//excluding it. Returns 0 if the list is full
extern int	SpriteAnchor_toggleExclusion(int slot, int type);
//Fills affected[] (128 entries) with the sprites of the priority which toggleExclusion() would change
extern int	SpriteAnchor_listAffected(int slot, int type, int layer, int *affected);
//Like SpriteAnchor_listAll(), only the sprites of one priority
extern int	SpriteAnchor_listLayer(int layer, int *slots);
//Fills slots[] (128 entries) with every sprite of the SNES picture, ordered left to right
extern int	SpriteAnchor_listAll(int *slots);

#ifdef __cplusplus
}
#endif

#endif
