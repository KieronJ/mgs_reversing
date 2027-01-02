#include "jeep_mrl.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "chara/snake/sna_init.h"
#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

static SVECTOR MerylPos = {345, 915, -440};

/*---------------------------------------------------------------------------*/

static void Act( Work *work )
{
    CONTROL *ctl = &work->control;
    OBJECT  *body;
    DG_OBJS *objs;
    SVECTOR *jpos = &Takabe_JeepSystem.meryl_head;

    JeepMerylActionMain(work);
    body = &work->body;
    GM_ActMotion(body);
    sna_act_helper2_helper2_80033054(work->name, &work->adjust[6]);
    work->adjust[6].vy = GV_NearSpeed(work->adjust[6].vy, work->turn, 200);
    ctl->rot = ctl->turn = DG_ZeroVector;
    ctl->mov = MerylPos;
    GM_ActControl(ctl);
    GM_ActObject(body);
    objs = body->objs;
    CompMatrix(work->root_mat, &objs->world, &objs->world);
    ctl->mov.vx = objs->world.t[0];
    ctl->mov.vy = objs->world.t[1];
    ctl->mov.vz = objs->world.t[2];
    DG_GetLightMatrix(&ctl->mov, &work->light[0]);
    jpos->vx = body->objs->objs[6].world.t[0];
    jpos->vy = body->objs->objs[6].world.t[1];
    jpos->vz = body->objs->objs[6].world.t[2];
    GM_MoveTarget(work->target, &ctl->mov);
}

static int GetResources( Work *work, int name, int otacon )
{
    CONTROL *ctl = &work->control;
    OBJECT  *body;

    if (GM_InitControl(ctl, name, GM_CurrentMap) < 0)
    {
        return -1;
    }
    ctl->mov = work->root_ctrl->mov;
    ctl->rot = work->root_ctrl->rot;
    GM_ConfigControlInterp(ctl, 4);

    body = &work->body;
    if (otacon == 0)
    {
        GM_InitObject(body, GV_StrCode("meryl"), 0x2D, GV_StrCode("mel_19b"));
        work->name = GV_StrCode("メリル");
        work->sounds[0] = 0x82;
        work->sounds[1] = 0x83;
        work->sounds[2] = 0x84;
        work->sounds[3] = 0x82;
    }
    else
    {
        GM_InitObject(body, GV_StrCode("otacom"), 0x2D, GV_StrCode("mel_19b"));
        work->name = GV_StrCode("オタコン");
        work->sounds[0] = 0x85;
        work->sounds[1] = 0x86;
        work->sounds[2] = 0x87;
        work->sounds[3] = 0x85;
    }
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, GV_StrCode("mel_19b"), work->m_segs1, work->m_segs2,
                           ctl, work->rots);
    GM_ConfigObjectLight(body, &work->light[0]);
    GM_ConfigObjectAction(body, 0, 0, 0);
    GM_ActMotion(&work->body);
    GM_ConfigMotionAdjust(body, work->adjust);
    work->target = GM_AllocTarget();
    Takabe_JeepSystem.meryl_body = body;
    ctl->r_sphere = -2;
    return 0;
}

static void Die( Work *work )
{
    GM_FreeTarget( work->target );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
}

/*---------------------------------------------------------------------------*/

void *NewJeepMeryl( CONTROL *root_ctrl, MATRIX *root_mat, int otacon )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_AFTER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_mrl.c" );
        work->root_ctrl = root_ctrl;
        work->root_mat = root_mat;
        if ( GetResources( work, GV_StrCode( "meryl" ), otacon ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}
