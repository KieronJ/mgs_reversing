#ifndef __MGS_TAKABE_JEEP_SNE_H__
#define __MGS_TAKABE_JEEP_SNE_H__

#include "game.h"

typedef struct _Work Work;

typedef void ( *ACTION )( Work *, int );

struct _Work {
    GV_ACT         actor;
    CONTROL       *root_ctrl;
    MATRIX        *root_mat;
    CONTROL        control;
    OBJECT         body;
    MOTION_CONTROL m_ctrl;
    MOTION_SEGMENT m_segs1[17];
    MOTION_SEGMENT m_segs2[17];
    SVECTOR        rots[16];
    SVECTOR        adjust[16];
    MATRIX         light[2];
    SVECTOR        pos;
    OBJECT         weapon;
    SVECTOR        rot;
    SVECTOR        weapon_rot;
    char           pad1[8];
    MATRIX         weapon_mat;
    int            shot_time;
    int            aim_x;
    int            aim_y;
    TARGET        *target;
    char           pad2[4];
    ACTION         action;
    ACTION         action2;
    int            time;
    int            time2;
    int            motion;
    int            press;
    char           pad3[12];
    int            vital;
    int            hit;
    int            blink;
    int            hidden;
    char           pad4[4];
    int            dead;
    char           pad5[4];
    SVECTOR        jeep_pos;
};

/*---------------------------------------------------------------------------*/

static inline void SetAction( Work *work, int action, int interp )
{
    extern short JeepSnakeActionTable[];

    if ( work->motion != action )
    {
        work->motion = action;
        GM_ConfigObjectAction( &work->body, JeepSnakeActionTable[ action ], 0, interp );
        work->pos = DG_ZeroVector;
    }
}

static inline void SetMode( Work *work, ACTION action )
{
    work->action = action;
    work->time = 0;
    work->control.turn.vx = work->control.turn.vz = 0;
    work->control.turn.vx = 0;
}

/*---------------------------------------------------------------------------*/

/* action.c */
void JSN_Action( Work *work );

/* jsn_act.c */
void JeepSnakeActionMain( Work *work );

#endif // __MGS_TAKABE_JEEP_SNE_H__
