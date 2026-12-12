/*
 * XPilot, a multiplayer gravity war game.  Copyright (C) 1991-2001 by
 *
 *      Bjørn Stabell
 *      Ken Ronny Schouten
 *      Bert Gijsbers
 *      Dick Balaska
 *
 * Copyright (C) 2000-2004 by
 *
 *      Uoti Urpala
 *      Kristian Söderblom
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

#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <cmath>
#include <climits>

#include "click.h"
#include "xperror.h"

#include "cannon.h"
#include "frame.h"
#include "server.h"
#include "tag.h"

#include "version.h"
#include "xpconfig.h"
#include "serverconst.h"

#include "score.h"
#include "netserver.h"
#include "player.h"
#include "rank.h"
#include "saudio.h"

void Score(Player *pl, double points, clpos_t pos, std::string msg)
{
    // points are assumed to be whole numbers
    int intPoints = (int)points;

    Rank_add_score(pl, intPoints);

    // xpinfo("Player %s score changed by %f and is now %d", pl->name.c_str(), points, pl->score);

    if (pl->conn != nullptr)
        Send_score_object(pl->conn, intPoints, pos, msg.c_str());

    updateScores = true;
}

int Rate(int winner, int loser)
{
    int t;

    t = ((RATE_SIZE / 2) * RATE_RANGE) / (ABS(loser - winner) +
                                          RATE_RANGE);
    if (loser > winner)
        t = RATE_SIZE - t;

    // xpinfo("Rate: winner = %d, loser = %d, t = %d", winner, loser, t);

    return t;
}

/*
 * Cause 'winner' to get 'winner_score' points added with message
 * 'winner_msg', and similarly with the 'loser' and equivalent
 * variables.
 *
 * In general the winner_score should be positive, and the loser_score
 * negative, but this need not be true.
 *
 * If the winner and loser players are on the same team, the scores are
 * made negative, since you shouldn't gain points by killing team members,
 * or being killed by a team member (it is both players faults).
 *
 * KK 28-4-98: Same for killing your own tank.
 * KK 7-11-1: And for killing a member of your alliance
 */
void Score_players(Player *winner_pl, double winner_score,
                   std::string winner_msg, Player *loser_pl,
                   double loser_score, std::string loser_msg)
{
    if (Players_are_teammates(winner_pl, loser_pl) ||
        Players_are_allies(winner_pl, loser_pl) ||
        (Player_is_tank(loser_pl) && loser_pl->lock.pl_id == winner_pl->id))
    {
        if (winner_score > 0)
            winner_score = -winner_score;
        if (loser_score > 0)
            loser_score = -loser_score;
    }
    Score(winner_pl, winner_score, loser_pl->pos, winner_msg);
    Score(loser_pl, loser_score, loser_pl->pos, loser_msg);
}

// xpilot-cpp uses int scoring
double Get_Score(Player *pl)
{
    return pl->score;
}

void Set_Score(Player *pl, double score)
{
    pl->score = score;
}

void Add_Score(Player *pl, double score)
{
    pl->score += score;
}

void Handle_Scoring(scoretype_t st, Player *killer, Player *victim,
                    void *extra, const char *somemsg)
{
    world_t *world = &theWorld;
    double sc = 0.0, sc2 = 0.0, factor = 0.0;
    int i_tank_owner = 0, j = 0;
    Player *true_killer;

    if (!(killer || victim))
    {
        warn("Attempted to score with neither victim nor killer");
        return;
    }

    switch (st)
    {
    case SCORE_CANNON_KILL:
        break;
    case SCORE_WALL_DEATH:
        break;
    case SCORE_COLLISION:
        break;
    case SCORE_ROADKILL:
        break;
    case SCORE_BALL_KILL:
        break;
    case SCORE_HIT_MINE:
        break;
    case SCORE_EXPLOSION:
        break;
    case SCORE_ASTEROID_KILL:
        break;
    case SCORE_ASTEROID_DEATH:
        break;
    case SCORE_SHOT_DEATH:
        break;
    case SCORE_LASER:
        break;
    case SCORE_TARGET:
        break;
    case SCORE_TREASURE:
        break;
    case SCORE_SELF_DESTRUCT:
        break;
    case SCORE_SHOVE_KILL:
        break;
    case SCORE_SHOVE_DEATH:
    default:
        error("unknown scoring type!");
        break;
    }
}
