#include <string.h>

#include "loot.h"
#include "map.h"
#include "game.h"
#include "monster.h"
#include "graphics.h"

// todo: everything but weapons lol
char* loot_rarity_names[] = {"Nothing", "Common Loot", "Rare Loot (Boss!)", "Berserk Loot (Boss!)"};
char* loot_prop_weapon_names[] = {"Nothing", "Fire Rate", "Damage", "Shot Speed", "Shot Size", "Crit Rate", "Crit Damage"};
char* loot_prop_armor_names[] = {"Nothing", "Regeneration", "Move Speed", "Smaller Size", "Max Health"};
char* loot_type_names[] = {"Soul", "Weapon", "Armor"};

void loot_roll_traits(loot_t* loot) {

	u32 rarities[] = {1, 1, 1, 1, 1, 2, 2, 2, 2, 3};
	u32 rarity_roll = GetRandomValue(0, sizeof(rarities)/sizeof(int) - 1);

	loot->rarity = rarities[rarity_roll];

	for(u32 i = 0; i < loot->rarity; i++)
	{
		// tldr all are random within 1% - 25%, should prob vary by which prop?
		loot_prop_t which = GetRandomValue(1, LT_PROP_END-1);
		f32 amount = GetRandomValue(10, 38) + 4 * loot->rarity;
		loot->prop_keys[i] = which;
		loot->prop_vals[i] = roundf(amount * amount * 0.01) * 0.01;
	}
}

void loot_apply_reward(entity_t* pl, loot_t* loot) {
	for(u32 i = 0; i < loot->rarity; i++) {
		loot_prop_t k = loot->prop_keys[i];
		f32 v = loot->prop_vals[i];
		if(k == LT_PROP_FIRERATE) pl->weapon.fire_rate *= 1-v;
		if(k == LT_PROP_DAMAGE) pl->weapon.damage *= 1+v;
		if(k == LT_PROP_SPEED) pl->weapon.speed *= 1+v;
		if(k == LT_PROP_SIZE) continue; // todo?
		if(k == LT_PROP_CRIT_RATE) pl->weapon.crit_rate *= 1+v;
		if(k == LT_PROP_CRIT_DAMAGE) pl->weapon.crit_damage *= 1+v;

	}
}

void loot_make_rewards(level_state_t* level)
{
	for (u32 i = 0; i < 2; i++)
	{
		entity_t floor = entity_init_floorloot();
		floor.pos.x = 40.0 + (i * (SCREEN_WD - 280.0));
		floor.pos.y = 360.0;
		loot_roll_traits(&floor.loot);
		level->active_room->loot[i] = floor.loot;
		map_add_entity(&floor, level->active_room);
	}
}