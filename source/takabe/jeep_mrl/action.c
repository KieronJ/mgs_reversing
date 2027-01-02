#include "jeep_mrl.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

static void s19b_jeep_mrl_800D424C( Work *work, int time );
static void s19b_jeep_mrl_800D4290( Work *work, int time );
static void s19b_jeep_mrl_800D43AC( Work *work, int time );
static void s19b_jeep_mrl_800D4414( Work *work, int time );
static void s19b_jeep_mrl_800D4488( Work *work, int time );
static void s19b_jeep_mrl_800D4500( Work *work, int time );
static void s19b_jeep_mrl_800D4574( Work *work, int time );
static void s19b_jeep_mrl_800D45E8( Work *work, int time );
static void s19b_jeep_mrl_800D4660( Work *work, int time );
static void s19b_jeep_mrl_800D46D4( Work *work, int time );

/*---------------------------------------------------------------------------*/

static int CheckPad( Work *work )
{
    if ( work->press & 0x2 )
    {
        SetMode( work, s19b_jeep_mrl_800D46D4 );
        return 1;
    }

    if ( work->press & 0x1 )
    {
        SetMode( work, s19b_jeep_mrl_800D424C );
        return 1;
    }

    if ( work->press & 0x20 )
    {
        SetMode( work, s19b_jeep_mrl_800D4414 );
        return 1;
    }

    if ( work->press & 0x200 )
    {
        SetMode( work, s19b_jeep_mrl_800D4574 );
        return 1;
    }

    if ( work->press & 0x1000 )
    {
        SetMode( work, s19b_jeep_mrl_800D43AC );
        return 1;
    }

    if ( !(work->press & 0x10000) )
    {
        SetMode( work, s19b_jeep_mrl_800D4290 );
        return 1;
    }

    return 0;
}

static void s19b_jeep_mrl_800D424C( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 0, 4 );
    }

    CheckPad( work );
}

static void s19b_jeep_mrl_800D4290( Work *work, int time )
{
    SVECTOR diff;
    int turn;

    if ( time == 0 )
    {
        SetAction( work, 0, 4 );
    }

    if ( (Takabe_JeepSystem.flags & 0x1) && GV_RandU( 256 ) < 20 )
    {
        GM_SeSet(&work->control.mov, work->sounds[2]);
    }

    GV_SubVec3( &GM_PlayerPosition, &work->control.mov, &diff );
    turn = ( GM_PlayerControl->rot.vy - work->control.rot.vy ) - work->root_ctrl->rot.vy;
    turn &= 4095;

    if ( turn & 2048 )
    {
        turn -= 4096;
    }

    if ( turn < -1024 ) turn = -1024;
    if ( turn > 1024 ) turn = 1024;
    work->turn = turn;

    if ( work->press & 0x10000 )
    {
        work->turn = 0;

        if ( !CheckPad( work ) )
        {
            SetMode( work, s19b_jeep_mrl_800D424C );
        }
    }
}

static void s19b_jeep_mrl_800D43AC( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 7, 4 );
    }

    if ( work->press & 0x10000 )
    {
        SetMode( work, s19b_jeep_mrl_800D424C );
    }
}

static void s19b_jeep_mrl_800D4414( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 7, 4 );
    }

    if ( CheckPad( work ) ) return;

    if ( work->body.is_end )
    {
        SetMode( work, s19b_jeep_mrl_800D4488 );
    }
}

static void s19b_jeep_mrl_800D4488( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 8, 0 );
    }

    if ( CheckPad( work ) ) return;

    if ( !(work->press & 0x20000) ) 
    {
        SetMode( work, s19b_jeep_mrl_800D4500 );
    }
}

static void s19b_jeep_mrl_800D4500( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 9, 4 );
    }

    if ( CheckPad( work ) ) return;

    if ( work->body.is_end )
    {
        SetMode( work, s19b_jeep_mrl_800D424C );
    }
}

static void s19b_jeep_mrl_800D4574( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 1, 4 );
    }

    if ( CheckPad( work ) ) return;

    if ( work->body.is_end )
    {
        SetMode( work, s19b_jeep_mrl_800D45E8 );
    }
}

static void s19b_jeep_mrl_800D45E8( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 2, 0 );
    }

    if ( CheckPad( work ) ) return;

    if ( !(work->press & 0x20000) )
    {
        SetMode( work, s19b_jeep_mrl_800D4660 );
    }
}

static void s19b_jeep_mrl_800D4660( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 3, 4 );
    }

    if ( CheckPad( work ) ) return;

    if ( work->body.is_end )
    {
        SetMode( work, s19b_jeep_mrl_800D424C );
    }
}

static void s19b_jeep_mrl_800D46D4( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 13, 4 );
        GM_SeSet( &work->control.mov, work->sounds[ 0 ] );
    }

    if ( work->body.is_end )
    {
        SetMode( work, s19b_jeep_mrl_800D424C );
    }
}

/*---------------------------------------------------------------------------*/

void JML_Action( Work *work )
{
    ACTION action;
    int time;

    action = work->action;
    time = work->time++;

    if ( action == NULL )
    {
        action = s19b_jeep_mrl_800D424C;
        work->action = action;
        SetAction( work, 0, 4 );
    }

    action( work, time );
}
