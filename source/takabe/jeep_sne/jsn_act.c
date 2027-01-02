#include "jeep_sne.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "chara/snake/sna_init.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

static SVECTOR WeaponPos = {0, 1435, -925};
static SVECTOR WeaponRot = {180, -932, -340};

static int jeep_sne_counter = 0;

/*---------------------------------------------------------------------------*/

static void CheckPlayer( Work *work )
{
    SVECTOR gun_pos;
    MATRIX rotm;
    SVECTOR vec;
    SVECTOR ofs;
    MATRIX world;
    SVECTOR rot;
    SVECTOR sv;
    VECTOR sq;
    int dx, dy;
    int status;
    int first;
    int limit;
    int rel;
    int ang;
    int flag;
    MATRIX *mtx;
    int yaw, pitch;
    int ang2;
    DG_OBJS *objs;

    dx = 0;
    dy = 0;
    work->press = 0;

    if ( work->dead == 0 )
    {
        status = GV_PadData[ 0 ].status;

        if ( GV_PadData[ 0 ].analog == 2 )
        {
            dy = GV_PadData[ 0 ].left_dy;
            dx = GV_PadData[ 0 ].left_dx;

            if ( dx >= 128 )
            {
                dx -= 192;
                if ( dx < 0 ) dx = 0;
            }
            else
            {
                dx -= 64;
                if ( dx > 0 ) dx = 0;
            }

            if ( dy >= 128 )
            {
                dy -= 192;
                if ( dy < 0 ) dy = 0;
            }
            else
            {
                dy -= 64;
                if ( dy > 0 ) dy = 0;
            }

            dx *= 2;
            dy *= 2;
        }

        if ( dx == 0 && dy == 0 )
        {
            if ( status & PAD_LEFT )dx = -128;
            if ( status & PAD_RIGHT ) dx = 127;
            if ( status & PAD_UP ) dy = -128;
            if ( status & PAD_DOWN ) dy = 127;
        }

        if ( GM_PlayerStatus & PLAYER_WATCH )
        {
            GM_CheckShukanReverse( (u_short *)&status );
            dy += 128;
            GM_CheckShukanReverseAnalog( (u_char *)&dy );
            dy -= 128;
        }
    }
    else
    {
        status = 0;
        dy = 0;
    }

    first = GM_Camera.first_person;
    if ( first == 0 )
    {
        if ( jeep_sne_counter > 0 ) jeep_sne_counter--;
        limit = 18;
    }
    else
    {
        if ( jeep_sne_counter < 15 ) jeep_sne_counter++;
        limit = 13;
    }

    if ( jeep_sne_counter < limit )
    {
        work->hidden = 0;
    }
    else
    {
        work->hidden = 1;
    }

    if ( Takabe_JeepSystem.flags & 0xFFFF0000 )
    {
        if ( Takabe_JeepSystem.flags & 0x10000 )
        {
            work->weapon_rot.vy = 0;
        }
        else if ( Takabe_JeepSystem.flags & 0x20000 )
        {
            work->weapon_rot.vy = 2048;
            work->aim_x = 2048;
        }
        else if ( Takabe_JeepSystem.flags & 0x40000 )
        {
            rel = work->weapon_rot.vy;
            rel = ( rel - 1024 ) & 4095;

            if ( rel > 100 && rel < 2048 )
            {
                dx = -128;
                status |= PAD_LEFT;
            }
            else if ( rel >= 2048 && rel < 4000 )
            {
                dx = 128;
                status |= PAD_RIGHT;
            }

            status |= PAD_SQUARE;
        }
    }

    gun_pos = WeaponPos;
    work->rot.vy = ( work->weapon_rot.vy + work->root_ctrl->rot.vy ) & 4095;
    DG_SetPos2( &gun_pos, &work->weapon_rot );
    RotMatrixZYX( &work->weapon_rot, &rotm );
    rotm.t[ 0 ] = gun_pos.vx;
    rotm.t[ 1 ] = gun_pos.vy;
    rotm.t[ 2 ] = gun_pos.vz;
    CompMatrix( work->root_mat, &rotm, &work->weapon_mat );
    GM_ActObject2( &work->weapon );
    work->weapon.objs->world = work->weapon_mat;

    flag = status;
    if ( work->hit && !work->dead )
    {
        flag &= ~PAD_UDLR;
        dx = 0;
        dy = 0;

        if ( GM_Camera.first_person )
        {
            flag |= PAD_TRIANGLE;
        }
        else
        {
            flag &= ~PAD_TRIANGLE;
        }
    }

    work->aim_x -= dx / 4;

    if ( dx < 0 )
    {
        work->press |= 0x2;
    }
    else if ( dx > 0 )
    {
        work->press |= 0x4;
    }

    work->weapon_rot.vy = GV_NearExp4P( work->weapon_rot.vy, work->aim_x );

    if ( first == 1 )
    {
        work->aim_y = GV_NearExp4P( work->aim_y, dy * 300 / 128 );
    }
    else
    {
        work->aim_y = GV_NearExp4P( work->aim_y, 0 );
    }

    if ( work->shot_time != 0 )
    {
        work->shot_time--;
    }

    if ( (status & PAD_SQUARE) && work->shot_time == 0 )
    {
        work->shot_time = 3;
        work->press |= 0x1;
    }

    if ( flag & PAD_TRIANGLE )
    {
        GM_Camera.first_person = 1;
        GM_PlayerStatus |= PLAYER_WATCH;
    }
    else
    {
        GM_Camera.first_person = 0;
        GM_PlayerStatus &= ~PLAYER_WATCH;
    }

    ofs = WeaponPos;

    if ( first == 0 )
    {
        GM_PlayerControl->rot = work->rot;
        GM_SnakeCamera.subject_rotate.vy = work->rot.vy;
    }
    else
    {
        GM_PlayerControl->rot.vy = work->rot.vy;

        mtx = &GM_PlayerBody->objs->objs[ 6 ].world;
        sv.vx = mtx->m[ 0 ][ 2 ];
        sv.vy = 0;
        sv.vz = mtx->m[ 2 ][ 2 ];
        ang = mtx->m[ 1 ][ 2 ];
        GM_SnakeCamera.subject_rotate.vx = work->aim_y - ratan2( ang, GV_VecLen3( &sv ) );
        GM_SnakeCamera.subject_rotate.vy = work->rot.vy;
    }

    rot = GM_PlayerControl->rot;
    rot.vy -= work->root_ctrl->rot.vy;
    DG_SetPos2( &DG_ZeroVector, &rot );
    GV_AddVec3( &WeaponRot, &work->pos, &vec );
    DG_RotVector( &vec, &vec, 1 );
    GV_AddVec3( &vec, &ofs, &vec );
    DG_SetPos2( &vec, &rot );
    ReadRotMatrix( &world );
    CompMatrix( work->root_mat, &world, &GM_PlayerBody->objs->world );

    GM_PlayerControl->mov.vx = work->body.objs->world.t[ 0 ];
    GM_PlayerControl->mov.vy = work->body.objs->world.t[ 1 ];
    GM_PlayerControl->mov.vz = work->body.objs->world.t[ 2 ];

    GM_GetHomingTarget2( &work->weapon.objs->world, work->rot.vy, &yaw, &pitch, GM_CurrentMap, 6000, 128 );

    objs = GM_PlayerBody->objs;
    sq.vx = objs->world.m[ 0 ][ 2 ];
    sq.vy = 0;
    sq.vz = objs->world.m[ 2 ][ 2 ];
    Square0( &sq, &sq );
    ang2 = -ratan2( objs->world.m[ 1 ][ 2 ], SquareRoot0( sq.vx + sq.vz ) );

    if ( yaw == -1 )
    {
        work->weapon_rot.vx = GV_NearExp4( work->weapon_rot.vx, 0 );
        Takabe_JeepSystem.has_homing_target = 0;
    }
    else
    {
        work->weapon_rot.vx = GV_NearExp4( work->weapon_rot.vx, pitch - ang2 );
        Takabe_JeepSystem.has_homing_target = 1;
    }

    if ( Takabe_JeepSystem.flags & 0x2 )
    {
        work->press |= 0x8;
    }
}

/*---------------------------------------------------------------------------*/

void JeepSnakeActionMain( Work *work )
{
    CheckPlayer( work );
    Takabe_JeepSystem.flags &= 0xFFFF0000;
    JSN_Action( work );
}
