#include "jeep_sne.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "vibrate.h"

#include "anime/animconv/anime.h"
#include "okajima/blood.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

extern void Voicesys_800CE310( void );
extern void Voicesys_800CE5F8( int, int );
extern void Voicesys_800CE734( void );

extern void *NewJeepBlood( MATRIX *, int, MATRIX * );
extern void *NewJeepBullet( MATRIX *, int, int, int );

extern void s19b_jblood_800C8070( MATRIX * );

static void StateNormal( Work *work, int time );
static void StateDamage( Work *work, int time );
static void StateHit( Work *work, int time );
static void StateDead( Work *work, int time );
static void StateDead2( Work *work, int time );

short JeepSnakeActionTable[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8
};

static u_char VibH[] = {127, 4, 0, 0};
static u_char VibL[] = {225, 1, 255, 2, 0, 0};
static u_char DeadVibH[] = {127, 1, 0, 0};
static u_char DeadVibL[] = {155, 3, 0, 0};

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};

static SVECTOR BulletPos = {0, 286, 574};
static SVECTOR BulletRot = {3072, 0, 0};

/*---------------------------------------------------------------------------*/

static void PutBlood( Work *work, int unit, int count )
{
    MATRIX mat;
    DG_OBJ *obj;

    obj = &work->body.objs->objs[ unit ];
    DG_SetPos( &obj->world );
    DG_MovePos( &BloodPos );
    DG_RotatePos( &BloodRot );
    ReadRotMatrix( &mat );

    if ( Takabe_JeepSystem.field_78 == 0 )
    {
        NewBlood( &mat, count );
    }
    else
    {
        NewJeepBlood( &mat, count, &obj->world );
    }
}

static int CheckDamage( Work *work )
{
    TARGET *trg;

    trg = work->target;
    if ( trg->damaged & TARGET_POWER )
    {
        trg->force = DG_ZeroVector;
        SetMode( work, StateDamage );
        trg->damage = 0;
        trg->damaged = 0;
        NewPadVibration( VibH, 1 );
        NewPadVibration( VibL, 2 );
        return 1;
    }

    return 0;
}

static int CheckDamage2( Work *work )
{
    if ( CheckDamage( work ) )
    {
        work->target->class = TARGET_AVAIL;
        work->blink = 4;
        work->aim_x += GV_RandS( 512 );
        return 1;
    }

    if ( work->blink != 0 ) return 0;

    if ( work->press & 0x8 )
    {
        SetMode( work, StateHit );
        NewPadVibration( VibH, 1 );
        NewPadVibration( VibL, 2 );
        work->aim_x += GV_RandS( 256 );
        return 1;
    }

    return 0;
}

static void PutBullet( Work *work )
{
    MATRIX mat;
    SVECTOR pos;
    long flag;

    RotMatrix( &BulletRot, &mat );
    MulMatrix0( &work->weapon_mat, &mat, &mat );
    DG_SetPos( &work->weapon_mat );
    RotTrans( &BulletPos, (VECTOR *)mat.t, &flag );
    NewJeepBullet( &mat, PLAYER_SIDE, 1, 0 );
    DG_COPY_VEC( &pos, (VECTOR *)mat.t );

    if ( Takabe_JeepSystem.field_78 == 0 )
    {
        GM_SeSet( &pos, SE_GUNCAM_SHOT );
        AN_FamasFlash( &mat );
    }
    else
    {
        GM_SeSet( &pos, SE_GUNCAM_SHOT );
        s19b_jblood_800C8070( &mat );
    }
}

static void StateNormal( Work *work, int time )
{
    int press;

    press = work->press;

    if ( CheckDamage2( work ) )
    {
        return;
    }

    if ( press & 0x1 )
    {
        PutBullet( work );
    }

    if ( time == 0 )
    {
        SetAction( work, 0, 4 );
    }

    if ( press & 0x2 )
    {
        SetAction( work, 2, 4 );
    }
    else if ( press & 0x4 )
    {
        SetAction( work, 3, 4 );
    }
    else
    {
        SetAction( work, 0, 4 );
    }
}

static void StateDamage( Work *work, int time )
{
    work->blink = 4;

    if ( time == 0 )
    {
        work->hit = 1;
        SetAction( work, 1, 4 );
        PutBlood( work, 5, 0 );
        Takabe_JeepSystem.flags |= 0x1;

        if ( GM_Vitality > 0 )
        {
            GM_SeSet( &work->control.mov, 136 );
        }
    }

    if ( work->body.is_end )
    {
        if ( work->dead == 0 )
        {
            SetMode( work, StateNormal );
            SetAction( work, 0, 4 );
            work->hit = 0;
            work->blink = 45;
        }
        else
        {
            SetMode( work, StateDead );
        }
    }
}

static void StateHit( Work *work, int time )
{
    if ( CheckDamage( work ) )
    {
        work->target->class = TARGET_AVAIL;
        work->blink = 4;
        work->aim_x += GV_RandS( 512 );
        return;
    }

    if ( time == 0 )
    {
        SetAction( work, 8, 4 );
        GM_SeSet( &work->control.mov, 136 );
    }

    if ( time > 20 )
    {
        SetMode( work, StateNormal );
        SetAction( work, 0, 4 );
    }
}

static void StateDead( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 4, 4 );
        Voicesys_800CE310();
        Voicesys_800CE5F8( 15, 1 );
        Voicesys_800CE734();
    }

    if ( time == 61 )
    {
        NewPadVibration( DeadVibH, 1 );
        NewPadVibration( DeadVibL, 2 );
        GM_SeSetMode( &work->control.mov, SE_HIT_FLOOR, GM_SEMODE_BOMB );
    }

    if ( work->body.is_end )
    {
        GM_GameOverTimer = 1;
        SetMode( work, StateDead2 );
    }
}

static void StateDead2( Work *work, int time )
{
    if ( time == 0 )
    {
        SetAction( work, 5, 4 );
    }
}

/*---------------------------------------------------------------------------*/

void JSN_Action( Work *work )
{
    ACTION action;
    int time;

    work->target->class = TARGET_AVAIL;

    action = work->action;
    time = work->time++;

    if ( action == NULL )
    {
        action = StateNormal;
        work->action = action;
        SetAction( work, 0, 4 );
    }

    action( work, time );

    if ( GM_GameStatus & STATE_PADDEMO )
    {
        work->target->class = TARGET_AVAIL;
    }
}
