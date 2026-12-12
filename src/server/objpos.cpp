/*
 * XPilot, a multiplayer gravity war game.  Copyright (C) 1991-2001 by
 *
 *      Bjørn Stabell
 *      Ken Ronny Schouten
 *      Bert Gijsbers
 *      Dick Balaska
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "objpos.h"

// TODO: Remove pixel positions, store only subpixel position (i.e. clicks)
void Object_position_set_clpos(object_t *obj, clpos_t pos)
{
#if 1
    world_t *world = &theWorld;
    if (pos.cx < 0)
    {
        printf("BUG!  Illegal object position (cx < 0): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
    if (pos.cx >= world->cwidth)
    {
        printf("BUG!  Illegal object position (cx > world width): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
    if (pos.cy < 0)
    {
        printf("BUG!  Illegal object position (cy < 0): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
    if (pos.cy >= world->cheight)
    {
        printf("BUG!  Illegal object position (cy > world height): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
#endif
    obj->pos = pos;
}

void Object_position_init_clpos(object_t *obj, clpos_t pos)
{
    Object_position_set_clpos(obj, pos);
    Object_position_remember(obj);
}

void Player_position_restore(Player *pl)
{
    Player_position_set_clicks(pl, pl->prevpos);
}

void Player_position_set_clicks(Player *pl, clpos_t pos)
{
#if 1
    world_t *world = &theWorld;
    if (pos.cx < 0)
    {
        printf("BUG!  Illegal player position (cx < 0): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
    if (pos.cx >= world->cwidth)
    {
        printf("BUG!  Illegal player position (cx > world width): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
    if (pos.cy < 0)
    {
        printf("BUG!  Illegal player position (cy < 0): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
    if (pos.cy >= world->cheight)
    {
        printf("BUG!  Illegal player position (cy > world height): (cx = %d, cy = %d)\n", pos.cx, pos.cy);
        // *(double *)(-1) = 4321.0;
        // abort();
    }
#endif
    pl->pos = pos;
}

void Player_position_init_clpos(Player *pl, clpos_t pos)
{
    Player_position_set_clicks(pl, pos);
    Player_position_remember(pl);
}

void Player_position_limit(Player *pl)
{
    world_t *world = &theWorld;
    clpos_t pos = pl->pos;
    clpos_t opos = pos;

    LIMIT(pos.cx, 0, world->cwidth - 1);
    LIMIT(pos.cy, 0, world->cheight - 1);
    if (pos.cx != opos.cx || pos.cy != opos.cy)
    {
        Player_position_set_clicks(pl, pos);
    }
}

#ifdef DEVELOPMENT
void Player_position_debug(Player *pl, const char *msg)
{
    int i;

    printf("pl %s pos dump: ", pl->name.c_str());
    if (msg)
        printf("(%s)", msg);
    printf("\n");
    printf("\tB %d, %d, P %d, %d, C %d, %d, O %d, %d\n",
           CLICK_TO_BLOCK(pl->pos.cx),
           CLICK_TO_BLOCK(pl->pos.cy),
           CLICK_TO_PIXEL(pl->pos.cx),
           CLICK_TO_PIXEL(pl->pos.cy),
           pl->pos.cx,
           pl->pos.cy,
           pl->prevpos.cx,
           pl->prevpos.cy);
    for (i = 0; i < pl->ship->num_points; i++)
    {
        clpos_t pts = Ship_get_point_clpos(pl->ship, i, pl->dir);
        clpos_t pt;

        pt.cx = pl->pos.cx + pts.cx;
        pt.cy = pl->pos.cy + pts.cy;

        printf("\t%2d\tB %d, %d, P %d, %d, C %d, %d, O %d, %d\n",
               i,
               CLICK_TO_BLOCK(pt.cx),
               CLICK_TO_BLOCK(pt.cy),
               CLICK_TO_PIXEL(pt.cx),
               CLICK_TO_PIXEL(pt.cy),
               pt.cx,
               pt.cy,
               pl->prevpos.cx + pts.cx,
               pl->prevpos.cy + pts.cy);
    }
}
#endif
