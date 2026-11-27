//Vertical camera that follows a sprite chosen by the user, by moving GFX.YScroll
#ifndef __spritecam_h__
#define __spritecam_h__

#ifdef __cplusplus
extern "C" {
#endif

//A sprite of the SNES picture
typedef struct {
	int slot, tile, palette, w, h;
	int x, y;
} t_camSprite;

//Reads an OAM slot, returns 0 if it isn't shown
extern int	SpriteCam_read(int i, t_camSprite *s);

//What is needed to find the selected sprite again, to save it with the game settings
typedef struct {
	int follow, hasSprite;
	int slot, tile, palette, size;
} t_spriteCamState;

extern void	SpriteCam_getState(t_spriteCamState *state);
extern void	SpriteCam_setState(const t_spriteCamState *state);

extern void	SpriteCam_reset();						//forgets the selected sprite
extern void	SpriteCam_select(int slot);				//follows the sprite in this OAM slot (0..127)
extern int	SpriteCam_getSelectedSlot();			//slot chosen by the user, or -1
extern void	SpriteCam_setFollow(int enabled);
extern int	SpriteCam_getFollow();
extern int	SpriteCam_isControllingScroll();		//GFX.YScroll currently belongs to the camera
extern void	SpriteCam_update();						//call once per SNES frame, between frames
//Fills slots[] (128 entries) with the sprites currently visible on the DS screen, ordered left to right
extern int	SpriteCam_listVisible(int *slots);

#ifdef __cplusplus
}
#endif

#endif
