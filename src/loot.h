#ifndef LOOT_H
#define LOOT_H

#include "utils.h"

struct entity_t;
struct level_state_t;

typedef enum
{
	LT_PROP_NONE,
	LT_PROP_FIRERATE,
	LT_PROP_DAMAGE,
	LT_PROP_SPEED,
	LT_PROP_SIZE,
	LT_PROP_CRIT_RATE,
	LT_PROP_CRIT_DAMAGE,
	LT_PROP_END
} loot_prop_t;

extern char* loot_prop_weapon_names[LT_PROP_END];
extern char* loot_rarity_names[4];

typedef struct
{
	loot_prop_t prop_keys[6];
	f32			prop_vals[6];
	u32			rarity;
} loot_t;

void loot_make_rewards(struct level_state_t* level);
void loot_apply_reward(struct entity_t* player, loot_t* loot);

#endif
