//Anchored sprites, see spriteanchor.h

#include <string.h>

#include "common.h"
#include "gfx.h"
#include "spritecam.h"
#include "spriteanchor.h"

t_anchorSettings Anchors = { 1 };

void SpriteAnchor_clear()
{
	int enabled = Anchors.enabled;
	memset(&Anchors, 0, sizeof(Anchors));
	Anchors.enabled = enabled;
	GFX.Sprites_table_dirty = 1;
}

void SpriteAnchor_reset()
{
	SpriteAnchor_clear();
	Anchors.enabled = 1;
}

int SpriteAnchor_rangePixels(int group)
{
	static const int pixels[ANCHOR_RANGES] = { 0, 16, 32, 64, -1 };
	return pixels[Anchors.vrange[group]];
}

void SpriteAnchor_nextRange(int group)
{
	Anchors.vrange[group] = (Anchors.vrange[group]+1) % ANCHOR_RANGES;
	GFX.Sprites_table_dirty = 1;
}

//Does this anchor recognise the sprite? Returns the height difference, or -1 if it doesn't
static int SpriteAnchor_distance(const t_anchor *a, const t_camSprite *s)
{
	int range, distance;
	if (a->x != s->x || a->size != s->w || a->palette != s->palette)
		return -1;
	distance = s->y > a->y ? s->y - a->y : a->y - s->y;
	range = SpriteAnchor_rangePixels(a->group);
	if (range >= 0 && distance > range)
		return -1;
	return distance;
}

//The closest anchor recognising the sprite, so one made at its exact place wins
static int SpriteAnchor_find(const t_camSprite *s)
{
	int i, best = -1, bestDistance = 0;
	for (i = 0; i < Anchors.count; i++)
	{
		int distance = SpriteAnchor_distance(&Anchors.list[i], s);
		if (distance >= 0 && (best < 0 || distance < bestDistance))
		{
			best = i;
			bestDistance = distance;
		}
	}
	return best;
}

int SpriteAnchor_getGroup(int slot)
{
	t_camSprite s;
	int i;
	if (!SpriteCam_read(slot, &s))
		return -1;
	i = SpriteAnchor_find(&s);
	return i < 0 ? -1 : Anchors.list[i].group;
}

int SpriteAnchor_toggle(int slot, int group)
{
	t_camSprite s;
	int i;
	if (!SpriteCam_read(slot, &s))
		return 1;
	i = SpriteAnchor_find(&s);
	if (i >= 0 && Anchors.list[i].group == group)
	{
		//release it: every anchor of the group recognising it has to go
		for (i = Anchors.count-1; i >= 0; i--)
		{
			if (Anchors.list[i].group == group && SpriteAnchor_distance(&Anchors.list[i], &s) >= 0)
			{
				Anchors.count--;
				memmove(&Anchors.list[i], &Anchors.list[i+1], (Anchors.count-i)*sizeof(t_anchor));
			}
		}
	}
	else if (i >= 0 && Anchors.list[i].y == s.y)
		Anchors.list[i].group = group;
	else
	{
		t_anchor *a;
		if (Anchors.count >= ANCHOR_MAX)
			return 0;
		a = &Anchors.list[Anchors.count++];
		a->x = s.x;
		a->y = s.y;
		a->size = s.w;
		a->palette = s.palette;
		a->group = group;
		a->unused = 0;
	}
	GFX.Sprites_table_dirty = 1;
	return 1;
}

int SpriteAnchor_countGroup(int group)
{
	int i, n = 0;
	for (i = 0; i < Anchors.count; i++)
	{
		if (Anchors.list[i].group == group)
			n++;
	}
	return n;
}

static int SpriteAnchor_clamp(int v, int max)
{
	if (v > max)
		return max;
	if (v < -max)
		return -max;
	return v;
}

void SpriteAnchor_moveGroup(int group, int dx, int dy)
{
	Anchors.dx[group] = SpriteAnchor_clamp(Anchors.dx[group]+dx, ANCHOR_MAX_DX);
	Anchors.dy[group] = SpriteAnchor_clamp(Anchors.dy[group]+dy, ANCHOR_MAX_DY);
	GFX.Sprites_table_dirty = 1;
}

int SpriteAnchor_priority(int slot)
{
	return GFX.spr_info[slot].pf_priority;
}

void SpriteAnchor_nextLayerGroup(int layer)
{
	Anchors.layerGroup[layer] = (Anchors.layerGroup[layer]+1) % (ANCHOR_GROUPS+1);
	GFX.Sprites_table_dirty = 1;
}

int SpriteAnchor_hasLayers()
{
	int i;
	for (i = 0; i < ANCHOR_LAYERS; i++)
	{
		if (Anchors.layerGroup[i])
			return 1;
	}
	return 0;
}

static int SpriteAnchor_ruleMatches(const t_exclusion *e, const t_camSprite *s)
{
	if (e->palette != s->palette)
		return 0;
	if (e->type == EXCLUDE_PALETTE)
		return 1;
	if (e->size != s->w)
		return 0;
	if (e->type == EXCLUDE_GRAPHIC)
		return e->tile == s->tile;
	return e->x == s->x && e->y == s->y;
}

static int SpriteAnchor_excludes(const t_camSprite *s)
{
	int i;
	for (i = 0; i < Anchors.excludedCount; i++)
	{
		if (SpriteAnchor_ruleMatches(&Anchors.excluded[i], s))
			return 1;
	}
	return 0;
}

int SpriteAnchor_isExcluded(int slot)
{
	t_camSprite s;
	return SpriteCam_read(slot, &s) && SpriteAnchor_excludes(&s);
}

static void SpriteAnchor_makeRule(t_exclusion *e, const t_camSprite *s, int type)
{
	e->x = s->x;
	e->y = s->y;
	e->tile = s->tile;
	e->size = s->w;
	e->palette = s->palette;
	e->type = type;
	e->unused = 0;
}

int SpriteAnchor_toggleExclusion(int slot, int type)
{
	t_camSprite s;
	int i;
	if (!SpriteCam_read(slot, &s))
		return 1;
	if (SpriteAnchor_excludes(&s))
	{
		for (i = Anchors.excludedCount-1; i >= 0; i--)
		{
			if (SpriteAnchor_ruleMatches(&Anchors.excluded[i], &s))
			{
				Anchors.excludedCount--;
				memmove(&Anchors.excluded[i], &Anchors.excluded[i+1], (Anchors.excludedCount-i)*sizeof(t_exclusion));
				memset(&Anchors.excluded[Anchors.excludedCount], 0, sizeof(t_exclusion));
			}
		}
	}
	else
	{
		if (Anchors.excludedCount >= EXCLUDE_MAX)
			return 0;
		SpriteAnchor_makeRule(&Anchors.excluded[Anchors.excludedCount++], &s, type);
	}
	GFX.Sprites_table_dirty = 1;
	return 1;
}

int SpriteAnchor_listAffected(int slot, int type, int layer, int *affected)
{
	t_camSprite s, other;
	t_exclusion rule;
	int i, j, excluded, count = 0;
	
	if (!SpriteCam_read(slot, &s))
		return 0;
	excluded = SpriteAnchor_excludes(&s);
	SpriteAnchor_makeRule(&rule, &s, type);
	
	for (i = 0; i < 128; i++)
	{
		int changes = 0;
		if (!SpriteCam_read(i, &other) || SpriteAnchor_priority(i) != layer)
			continue;
		if (!excluded)
			changes = SpriteAnchor_ruleMatches(&rule, &other) && !SpriteAnchor_excludes(&other);
		else
		{
			//those sharing one of the rules which would be removed
			for (j = 0; j < Anchors.excludedCount && !changes; j++)
			{
				changes = SpriteAnchor_ruleMatches(&Anchors.excluded[j], &s) &&
						  SpriteAnchor_ruleMatches(&Anchors.excluded[j], &other);
			}
		}
		if (changes)
			affected[count++] = i;
	}
	return count;
}

//Group of the sprite, from its own anchor or from its priority. -1 if it is not anchored
static int SpriteAnchor_effectiveGroup(int slot, const t_camSprite *s)
{
	int i = SpriteAnchor_find(s);
	int layerGroup;
	if (i >= 0)
		return Anchors.list[i].group;
	layerGroup = Anchors.layerGroup[SpriteAnchor_priority(slot)];
	if (layerGroup == 0 || SpriteAnchor_excludes(s))
		return -1;
	return layerGroup-1;
}

int SpriteAnchor_place(int slot, int *screenX, int *screenY, int *visible)
{
	t_camSprite s;
	int group, x, y;
	
	if (!Anchors.enabled || (Anchors.count == 0 && !SpriteAnchor_hasLayers()) || !SpriteCam_read(slot, &s))
		return 0;
	group = SpriteAnchor_effectiveGroup(slot, &s);
	if (group < 0)
		return 0;
	x = s.x + Anchors.dx[group];
	y = s.y - ANCHOR_BASE_Y + 1 + Anchors.dy[group]; //+1 as in draw_sprites()
	*screenX = x;
	*screenY = y;
	//DS sprite coordinates wrap around, so those outside the screen must be hidden
	*visible = (x + s.w > 0 && x < 256 && y + s.h > 0 && y < 192);
	return 1;
}

int SpriteAnchor_listLayer(int layer, int *slots)
{
	int all[128];
	int i, total, count = 0;
	total = SpriteAnchor_listAll(all);
	for (i = 0; i < total; i++)
	{
		if (SpriteAnchor_priority(all[i]) == layer)
			slots[count++] = all[i];
	}
	return count;
}

int SpriteAnchor_listAll(int *slots)
{
	t_camSprite s;
	int keys[128];
	int i, j, count = 0;
	
	for (i = 0; i < 128; i++)
	{
		int key;
		if (!SpriteCam_read(i, &s))
			continue;
		key = (s.x + 512)*512 + s.y + 256;
		for (j = count; j > 0 && keys[j-1] > key; j--)
		{
			keys[j] = keys[j-1];
			slots[j] = slots[j-1];
		}
		keys[j] = key;
		slots[j] = i;
		count++;
	}
	return count;
}
