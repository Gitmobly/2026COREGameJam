#include "map.h"
#include "entity.h"
#include "monster.h"
#include "graphics.h"
#include "game.h"
#include <string.h>
#include <raymath.h>

entity_t *map_add_entity(entity_t* entity, map_room_t* room)
{
	for (u32 i = 0; i < room->entity_count; i++)
	{
		entity_t* slot = &room->entities[i];

		if (slot->type == E_PROJECTILE && slot->hp <= 0)
		{
			*slot = *entity;
			return slot;
		}
	}

	if (room->entity_count >= MAP_ENTITY_MAX)
	{
		return NULL;
	}

    entity_t *slot = &room->entities[room->entity_count++];
	*slot = *entity;
	return slot;
}

entity_t *map_generate_room(map_room_t* room, entity_t* player, game_state_t* game, u32 depth)
{
	memset(room, 0, sizeof(*room));

	
    entity_t *spawned_player = map_add_entity(player, room);

	room->exit_side = GetRandomValue(1, 4);
	u32 monster_count = depth < 12 ? depth : 12;
	for (u32 i = 0; i < monster_count; i++)
	{
		entity_t monster = entity_init_monster();

        if (depth == 1 || depth == 2) {
            monster.fixedConsequence = CSQ_TURRET;
        }

        if (depth == 3) {
            monster.fixedConsequence = CSQ_BERSERK;
        }



        if (depth == 5 && i == 0) {
            monster = entity_init_sniper();
        }

        if (depth > 5) {
            if (GetRandomValue(0, 100) < 20) {
                monster = entity_init_sniper();
            }
        }

		if(game->loot_picked.rarity > 1 && i == 1) {
			monster = entity_init_boss();
		}


		for (u32 attempt = 0; attempt < 64; attempt++)
		{
			monster.pos = (Vector2){
				(f32)GetRandomValue(220, SCREEN_WD - BOUNDARY_WIDTH * 2 - 50),
				(f32)GetRandomValue(60,  SCREEN_HT - BOUNDARY_WIDTH * 2 - 60),
			};

			b32 overlap = 0;
			for (u32 j = 0; j < room->entity_count; j++)
			{
				entity_t* other = &room->entities[j];
                if (Vector2DistanceSqr(other->pos, monster.pos) < (48 * 48))
				{
					overlap = 1;
					break;
				}
			}

			if (!overlap)
			{
				map_add_entity(&monster, room);
				break;
			}
		}
	}

    return spawned_player;
}
