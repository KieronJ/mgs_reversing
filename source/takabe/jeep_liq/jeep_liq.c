#include "jeep_liq.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "chara/snake/sna_init.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

#define CHARA_NAME  0x7BF2 // GV_StrCode( "リキッド" )

#define BODY_DATA   GV_StrCode( "liquid" )
#define MOTION_DATA GV_StrCode( "lqd_19b" )
#define WEAPON_DATA GV_StrCode( "famas" )

#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND)
#define WEAPON_FLAG (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    SVECTOR pos = { 350, 975, -350 };
    OBJECT *body;
    CONTROL *ctrl;
    SVECTOR *jpos = &Takabe_JeepSystem.liq_pos;

    DG_OBJS *objs;

    body = &work->body;
    ctrl = &work->control;

    GM_ActMotion( body );
    ctrl->rot = ctrl->turn = DG_ZeroVector;
    ctrl->mov = pos;
    GM_ActControl( ctrl );
    GM_ActObject( body );
    objs = body->objs;
    CompMatrix( work->root_mat, &objs->world, &objs->world );
    DG_GetLightMatrix( &ctrl->mov, work->light );

    DG_COPY_VEC( &ctrl->mov, (VECTOR *)objs->world.t );
    DG_COPY_VEC( jpos, (VECTOR *)body->objs->objs[ 6 ].world.t );

    GM_MoveTarget( work->target, &ctrl->mov );
    JeepLiquidActionMain( work );

    sna_act_helper2_helper2_80033054( CHARA_NAME, &work->head_adjust );
    work->adjust[ 6 ].vx = work->head_adjust.vx;

    if ( ( work->field_940 & 3 ) == 1 )
    {
        DG_InvisibleObjs( body->objs );
    }
    else
    {
        DG_VisibleObjs( body->objs );
    }
}

static int GetResources( Work *work, int name )
{
    CONTROL *ctrl;
    OBJECT *body, *weapon;

    ctrl = &work->control;
    if ( GM_InitControl( ctrl, name, GM_CurrentMap ) < 0 ) return -1;
    ctrl->mov = work->root_ctrl->mov;
    ctrl->rot = work->root_ctrl->rot;
    GM_ConfigControlAttribute( ctrl, RADAR_VISIBLE|RADAR_SIGHT );
    GM_ConfigControlInterp( ctrl, 4 );

    body = &work->body;
    weapon = &work->weapon;
    GM_InitObject( body, BODY_DATA, BODY_FLAG, MOTION_DATA );
    GM_ConfigObjectJoint( body );
    GM_ConfigMotionControl( body, &work->m_ctrl, MOTION_DATA, work->m_segs1, work->m_segs2, ctrl, work->rots );
    GM_ConfigObjectLight( body, work->light );
    GM_ConfigObjectAction( body, 0, 0, 0 );
    GM_ConfigMotionAdjust( body, work->adjust );

    GM_InitObject( weapon, WEAPON_DATA, WEAPON_FLAG, 0 );
    GM_ConfigObjectLight( weapon, work->light );
    GM_ConfigObjectRoot( weapon, body, 4 );

    work->target = GM_AllocTarget();
    work->homing = GM_SetHomingTarget( &work->body.objs->objs[ 5 ].world, ctrl );
    if ( work->homing != NULL )
    {
        work->homing->flag = 1;
    }

    Takabe_JeepSystem.liq_body = body;
    ctrl->r_sphere = -2;
    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;
    return 0;
}

static void Die( Work *work )
{
    GM_FreeTarget( work->target );
    GM_ResetHomingTarget( work->homing );
    GM_FreeObject( &work->weapon );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
}

/*---------------------------------------------------------------------------*/

void *NewJeepLiquid( CONTROL *root_ctrl, MATRIX *root_mat, int *hit )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_liq.c" );
        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;
        work->hit = hit;
        if ( GetResources( work, GV_StrCode( "liqiud" ) ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
