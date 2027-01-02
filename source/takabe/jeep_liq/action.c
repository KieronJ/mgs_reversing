#include "jeep_liq.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

extern void *NewJeepBlood( MATRIX *, int, MATRIX * );
extern void *NewJeepBullet( MATRIX *, int, int, int );
extern void *s19b_jblood_800C7FB8( MATRIX * );

void s19b_spark2_m_800D8BC8( Work *work, int time );
void s19b_spark2_m_800D8CEC( Work *work, int time );
void s19b_spark2_m_800D8E10( Work *work, int time );
void s19b_spark2_m_800D8F34( Work *work, int time );
void s19b_spark2_m_800D8FB0( Work *work, int time );
void s19b_spark2_m_800D902C( Work *work, int time );
void s19b_spark2_m_800D90A8( Work *work, int time );
void s19b_spark2_m_800D9148( Work *work, int time );
void s19b_spark2_m_800D91DC( Work *work, int time );
void s19b_spark2_m_800D92C8( Work *work, int time );
void s19b_spark2_m_800D932C( Work *work, int time );
void s19b_spark2_m_800D9390( Work *work, int time );
void s19b_spark2_m_800D9434( Work *work, int time );
void s19b_spark2_m_800D94C8( Work *work, int time );

static SVECTOR BloodPos = {0, 0, 100};
static SVECTOR BloodRot = {-1024, 0, 0};

static SVECTOR TargetSize = {175, 500, 175};
static SVECTOR TargetForce = {0, 0, 0};

static SVECTOR BulletPos = {5, -500, 80};

/*---------------------------------------------------------------------------*/
/* action.c */

void PutBlood(Work *work, int arg1, int arg2)
{
    MATRIX  m;
    DG_OBJ *obj = &work->body.objs->objs[arg1];

    DG_SetPos(&obj->world);
    DG_MovePos(&BloodPos);
    DG_RotatePos(&BloodRot);
    ReadRotMatrix(&m);
    NewJeepBlood(&m, arg2, &obj->world);
}

int CheckPower(Work *work)
{
    TARGET *target = work->target;
    int     level;
    int     vital;

    if (target->damaged & TARGET_POWER)
    {
        target->force = DG_ZeroVector;
        GM_SeSet(&work->control.mov, 0x81);

        /* both arms spell out the same tail: cross-jumping merges it back */
        if (!(Takabe_JeepSystem.liq_flags & 0x20000))
        {
            work->action = s19b_spark2_m_800D9390;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }
        else
        {
            work->action = s19b_spark2_m_800D9434;
            work->time = 0;
            work->control.turn.vz = 0;
            work->control.turn.vx = 0;
        }

        target->damage  = 0;
        target->damaged = 0;

        if (target->vital <= 0)
        {
            Takabe_JeepSystem.field_44++;
            vital = target->vital + 0xBF;
            level = GM_GameLevel;
            if (level > 0)
            {
                vital += level << 6;
            }
            target->vital = vital;
        }
        return 1;
    }

    if (work->press & 0x2000000)
    {
        work->action = s19b_spark2_m_800D94C8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }

    return 0;
}

int CheckDamage(Work *work)
{
    if (CheckPower(work) != 0)
    {
        work->target->class = TARGET_AVAIL;
        return 1;
    }
    return 0;
}

void InitTarget(Work *work)
{
    TARGET *target = work->target;
    int     level  = GM_GameLevel;
    int     vital;

    if (level > 0)
    {
        vital = (level << 6) + 0xBF;
    }
    else
    {
        vital = 0xBF;
    }

    GM_SetTarget(target, (TARGET_POWER | TARGET_SEEK), ENEMY_SIDE, &TargetSize);
    GM_SetPowerTarget(target, 1, -1, vital, 7, &TargetForce);
}


int CheckPad(Work *work)
{
    int v = work->press;

    if (v & 0x1)
    {
        work->action = s19b_spark2_m_800D8BC8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x2)
    {
        work->action = s19b_spark2_m_800D8CEC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x4)
    {
        work->action = s19b_spark2_m_800D8E10;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x10)
    {
        work->action = s19b_spark2_m_800D90A8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    if (v & 0x04000000)
    {
        work->action = s19b_spark2_m_800D92C8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return 1;
    }
    return 0;
}

void s19b_spark2_m_800D8A48(Work *work)
{
    GV_NearExp4PV(&work->adjust[2], &work->adjust2_target, 3);
    GV_NearExp4PV(&work->adjust[6], &work->adjust6_target, 3);
}

void s19b_spark2_m_800D8A88(Work *work)
{
    int v = work->sn_dir - work->root_ctrl->rot.vy;
    work->adjust2_target.vy = v;
    work->adjust6_target.vy = v;
}

void s19b_spark2_m_800D8AAC(Work *work)
{
    int base = work->sn_dir + 0xCC0;
    int v    = base - work->root_ctrl->rot.vy;
    work->adjust2_target.vy = v;
    work->adjust6_target.vy = v;
}

void s19b_spark2_m_800D8ACC(Work *work)
{
    int base = work->sn_dir + 0x340;
    int v    = base - work->root_ctrl->rot.vy;
    work->adjust2_target.vy = v;
    work->adjust6_target.vy = v;
}

void PutBullet(Work *work)
{
    MATRIX m;

    DG_SetPos(&work->body.objs->objs[4].world);
    DG_MovePos(&BulletPos);
    ReadRotMatrix(&m);
    NewJeepBullet(&m, 2, 1, 0);
    GM_SeSet(&work->control.mov, SE_GUNCAM_SHOT);
    s19b_jblood_800C7FB8(&m);
}

void ActStandStill(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 0;
        GM_ConfigObjectAction(&work->body, 0, 0, 4);
    }
    if (CheckDamage(work) == 0)
    {
        if (CheckPad(work) == 0)
        {
            work->target->class |= TARGET_POWER | TARGET_SEEK;
        }
    }
}

void s19b_spark2_m_800D8BC8(Work *work, int time)
{
    int f900 = work->press;

    if (time == 0)
    {
        work->motion = 1;
        GM_ConfigObjectAction(&work->body, 1, 0, 4);
    }
    s19b_spark2_m_800D8A88(work);

    if (!(f900 & 1))
    {
        work->action = ActStandStill;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->adjust2_target = DG_ZeroVector;
        work->adjust6_target = DG_ZeroVector;
        return;
    }

    if (f900 & 8)
    {
        work->action = s19b_spark2_m_800D8F34;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (CheckDamage(work) != 0) return;
    if (CheckPad(work) != 0) return;
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D8CEC(Work *work, int time)
{
    int f900 = work->press;

    if (time == 0)
    {
        work->motion = 3;
        GM_ConfigObjectAction(&work->body, 3, 0, 4);
    }
    s19b_spark2_m_800D8AAC(work);

    if (!(f900 & 2))
    {
        work->action = ActStandStill;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->adjust2_target = DG_ZeroVector;
        work->adjust6_target = DG_ZeroVector;
        return;
    }

    if (f900 & 8)
    {
        work->action = s19b_spark2_m_800D8FB0;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (CheckDamage(work) != 0) return;
    if (CheckPad(work) != 0) return;
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D8E10(Work *work, int time)
{
    int f900 = work->press;

    if (time == 0)
    {
        work->motion = 2;
        GM_ConfigObjectAction(&work->body, 2, 0, 4);
    }
    s19b_spark2_m_800D8ACC(work);

    if (!(f900 & 4))
    {
        work->action = ActStandStill;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->adjust2_target = DG_ZeroVector;
        work->adjust6_target = DG_ZeroVector;
        return;
    }

    if (f900 & 8)
    {
        work->action = s19b_spark2_m_800D902C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (CheckDamage(work) != 0) return;
    if (CheckPad(work) != 0) return;
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D8F34(Work *work, int time)
{
    if (time == 0)
    {
        PutBullet(work);
    }
    if (CheckDamage(work) != 0)
    {
        return;
    }
    if (time == 1)
    {
        work->action = s19b_spark2_m_800D8BC8;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D8FB0(Work *work, int time)
{
    if (time == 0)
    {
        PutBullet(work);
    }
    if (CheckDamage(work) != 0)
    {
        return;
    }
    if (time == 1)
    {
        work->action = s19b_spark2_m_800D8CEC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D902C(Work *work, int time)
{
    if (time == 0)
    {
        PutBullet(work);
    }
    if (CheckDamage(work) != 0)
    {
        return;
    }
    if (time == 1)
    {
        work->action = s19b_spark2_m_800D8E10;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
    work->target->class |= TARGET_POWER | TARGET_SEEK;
}

void s19b_spark2_m_800D90A8(Work *work, int time)
{
    if (time < 8)
    {
        work->target->class |= TARGET_POWER | TARGET_SEEK;
    }
    if (CheckDamage(work) != 0)
    {
        return;
    }
    if (time == 0)
    {
        work->motion = 0x10;
        GM_ConfigObjectAction(&work->body, 0x10, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D9148;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D9148(Work *work, int time)
{
    int f900 = work->press;

    if (!(f900 & 0x10))
    {
        work->action = s19b_spark2_m_800D91DC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }
    if (CheckDamage(work) != 0) return;
    if (time == 0)
    {
        work->motion = 0x11;
        GM_ConfigObjectAction(&work->body, 0x11, 0, 4);
    }
    if (time >= 0x5B)
    {
        work->action = s19b_spark2_m_800D91DC;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D91DC(Work *work, int time)
{
    if (time < 8 && (work->press & 0x10))
    {
        work->action = s19b_spark2_m_800D9148;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        return;
    }

    if (time >= 8)
    {
        work->target->class |= TARGET_POWER | TARGET_SEEK;
    }

    if (CheckDamage(work) != 0)
    {
        return;
    }

    if (work->field_93C != 0 && time >= 0xB)
    {
        work->action = ActStandStill;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_93C = 0;
    }

    if (time == 0)
    {
        work->motion = 0x12;
        GM_ConfigObjectAction(&work->body, 0x12, 0, 4);
    }

    if (work->body.is_end == 0)
    {
        return;
    }

    work->action = ActStandStill;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_spark2_m_800D92C8(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 10;
        GM_ConfigObjectAction(&work->body, 10, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D932C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D932C(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 10;
        GM_ConfigObjectAction(&work->body, 10, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = s19b_spark2_m_800D932C;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

void s19b_spark2_m_800D9390(Work *work, int time)
{
    if (time == 0)
    {
        work->motion = 20;
        GM_ConfigObjectAction(&work->body, 20, 0, 4);
        GM_SeSet(&work->control.mov, 0x81);
        PutBlood(work, 5, 1);
        *work->hit |= 1;
    }
    if (work->body.is_end != 0)
    {
        work->action = ActStandStill;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
        work->field_940 = 45;
        work->field_93C = 0;
    }
}

void s19b_spark2_m_800D9434(Work *work, int time)
{
    if (CheckPad(work) != 0)
    {
        return;
    }
    if (time == 0)
    {
        GM_SeSet(&work->control.mov, 0x81);
        PutBlood(work, 5, 1);
        *work->hit |= 1;
    }
    if (time < 0x11)
    {
        return;
    }
    work->action = ActStandStill;
    work->time = 0;
    work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

void s19b_spark2_m_800D94C8(Work *work, int time)
{
    work->target->class |= TARGET_POWER | TARGET_SEEK;
    if (CheckDamage(work) != 0)
    {
        return;
    }
    if (time == 0)
    {
        work->motion = 0x13;
        GM_ConfigObjectAction(&work->body, 0x13, 0, 4);
    }
    if (work->body.is_end != 0)
    {
        work->action = ActStandStill;
        work->time = 0;
        work->control.turn.vz = 0;
        work->control.turn.vx = 0;
    }
}

/*---------------------------------------------------------------------------*/

void JLQ_Action( Work *work )
{
    ACTION action;
    int time;

    work->target->class = TARGET_AVAIL;

    action = work->action;
    time = work->time++;

    if ( action == NULL )
    {
        InitTarget( work );
        action = ActStandStill;
        work->action = action;
    }

    action( work, time );

    s19b_spark2_m_800D8A48( work );

    if ( work->field_940 != 0 )
    {
        work->target->class = TARGET_AVAIL;
        work->field_940 -= 1;
    }
}
