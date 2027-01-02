#include "jeep_liq.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

static void CheckPlayer( Work *work )
{
    SVECTOR diff;

    GV_SubVec3( &GM_PlayerPosition, &work->control.mov, &diff );
    diff.vy = 0;
    work->sn_dir = GV_VecDir2( &diff );
    work->sn_dis = GV_VecLen3( &diff );
}

/*---------------------------------------------------------------------------*/

void JeepLiquidActionMain( Work *work )
{
    CheckPlayer( work );
    JeepLiquidThink( work );
    JLQ_Action( work );
}
