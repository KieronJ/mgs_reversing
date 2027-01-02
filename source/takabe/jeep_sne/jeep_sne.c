#include "jeep_sne.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "chara/snake/sna_init.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

#define MOTION_DATA GV_StrCode( "sne_19b" )
#define BODY_DATA   GV_StrCode( "snake" )
#define WEAPON_DATA GV_StrCode( "jeep_gun" )

#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND)
#define WEAPON_FLAG (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

/*---------------------------------------------------------------------------*/

static VECTOR BodySize = {2048, 2048, 2048};
static SVECTOR TargetSize = {150, 750, 150};

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    SVECTOR rot;
    SVECTOR diff;
    OBJECT *body;
    CONTROL *ctrl;
    TARGET *trg;
    int vital;

    body = &work->body;
    rot = work->control.rot;
    work->control.rot = DG_ZeroVector;
    ctrl = &work->control;

    GM_ActMotion( body );
    work->control.rot = rot;

    work->pos.vx += work->control.step.vx;
    work->pos.vz += work->control.step.vz;
    work->pos.vy = work->body.height - 503;

    GM_ActControl( ctrl );
    GM_ActObject( body );
    ScaleMatrix( &work->body.objs->world, &BodySize );
    DG_GetLightMatrix( &ctrl->mov, work->light );

    JeepSnakeActionMain( work );
    sna_act_helper2_helper2_80033054( SNAKE_NAME, &work->adjust[ 6 ] );

    GM_PlayerPosition = work->control.mov;
    DG_COPY_VEC( &Takabe_JeepSystem.camera_pos, (VECTOR *)work->body.objs->objs[ 6 ].world.t );
    GV_SubVec3( &Takabe_JeepSystem.control->mov, &work->jeep_pos, &diff );
    work->jeep_pos = Takabe_JeepSystem.control->mov;
    GV_AddVec3( &Takabe_JeepSystem.camera_pos, &diff, &Takabe_JeepSystem.camera_pos );

    GM_SnakeCamera.position = Takabe_JeepSystem.camera_pos;
    GM_SnakeCamera.target = GM_SnakeCamera.position;

    if ( GM_GameOverTimer == 0 )
    {
        if ( GM_GameStatus & (STATE_PAUSE_ONLY|STATE_PADRELEASE) )
        {
            work->target->vital = GM_Vitality;
        }

        trg = work->target;
        vital = trg->vital;
        vital += GM_Vitality - work->vital;
        if ( vital > GM_VitalityMax ) vital = GM_VitalityMax;
        GM_Vitality = work->vital = trg->vital = vital;

        if ( GM_Vitality <= 0 )
        {
            if ( GM_Item == IT_Ration && GM_Items[ IT_Ration ] != 0 )
            {
                if ( --GM_Items[ IT_Ration ] == 0 )
                {
                    GM_Item = IT_None;
                }

                GM_Vitality = work->vital = work->target->vital = ( GM_GameLevel <= GM_LEVEL_EASY ) ? 384 : 256;
                if ( GM_GameLevel < GM_LEVEL_EASY )
                {
                    GM_Vitality = work->vital = work->target->vital = GM_VitalityMax;
                }

                GM_SeSet2( 0, 63, SE_RECOVER_LIFE );
                GM_RationUseCount++;
            }
            else if ( !(GM_GameStatus & STATE_PADDEMO) )
            {
                GM_Vitality = 0;
                GM_GameOver();
                GM_GameOverTimer = -1;
                work->dead = 1;
                GM_SeSet( NULL, SE_PLAYEROUT );
                GM_GameStatus |= STATE_PADRELEASE;
            }
            else
            {
                GM_Vitality = 1;
            }
        }
    }

    GM_MoveTarget( work->target, &work->control.mov );

    if ( work->blink == 0 )
    {
        work->target->class = (TARGET_POWER|TARGET_SEEK);
        DG_VisibleObjs( work->body.objs );
    }
    else
    {
        work->target->class = TARGET_AVAIL;

        if ( ( work->blink & 3 ) == 1 )
        {
            DG_InvisibleObjs( work->body.objs );
        }
        else
        {
            DG_VisibleObjs( work->body.objs );
        }

        work->blink--;
    }

    if ( work->hidden )
    {
        DG_InvisibleObjs( work->body.objs );
    }
    else if ( GM_GameStatus & STATE_PADDEMO )
    {
        DG_VisibleObjs( work->body.objs );
    }
}

static void InitTarget( Work *work )
{
    TARGET *trg;
    int vital;

    trg = work->target;
    vital = GM_Vitality;
    GM_SetTarget( trg, TARGET_POWER|TARGET_SEEK, PLAYER_SIDE, &TargetSize );
    GM_SetPowerTarget( trg, POWER_DECREASE, -1, vital, 0, &DG_ZeroVector );
    trg->map = work->root_ctrl->map->index;
}

static int GetResources( Work *work, int name )
{
    CONTROL *ctrl;
    OBJECT *body, *weapon;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, work->root_ctrl->map->index ) < 0 ) return -1;

    work->control.mov = work->root_ctrl->mov;
    work->control.rot = work->root_ctrl->rot;

    GM_ConfigControlInterp( ctrl, 4 );
    GM_ConfigControlHazard( ctrl, 750, 450, 450 );
    GM_ConfigControlAttribute( ctrl, RADAR_VISIBLE );

    GM_PlayerStatus = 0;

    body = &work->body;
    weapon = &work->weapon;

    GM_InitObject( body, BODY_DATA, BODY_FLAG, MOTION_DATA );
    GM_ConfigMotionControl( body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, ctrl, work->rots );
    GM_ConfigObjectLight( body, work->light );
    GM_ConfigObjectAction( body, 0, 0, 0 );
    GM_ConfigMotionAdjust(body, work->adjust );

    GM_InitObject( weapon, WEAPON_DATA, WEAPON_FLAG, 0 );
    GM_ConfigObjectLight( weapon, work->light );

    work->target = GM_AllocTarget();
    InitTarget( work );

    ctrl->r_sphere = -2;

    GM_PlayerBody = body;
    GM_PlayerControl = ctrl;

    work->vital = GM_Vitality;

    Takabe_JeepSystem.snake_body = body;
    work->jeep_pos = Takabe_JeepSystem.control->mov;
    return 0;
}

static void Die( Work *work )
{
    GM_FreeTarget( work->target );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->weapon );
    GM_FreeObject( &work->body );
    GM_PlayerControl = NULL;
    GM_PlayerBody = NULL;
}

/*---------------------------------------------------------------------------*/

void *NewJeepSnake( CONTROL *root_ctrl, MATRIX *root_mat )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_sne.c" );
        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;
        if ( GetResources( work, GV_StrCode( "スネーク" ) ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
