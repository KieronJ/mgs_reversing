#ifndef __MGS_TAKABE_JEEP_MRL_H__
#define __MGS_TAKABE_JEEP_MRL_H__

#include "game.h"

typedef struct _Work Work;

typedef void ( *ACTION )( Work *work, int );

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
    int            name;
    int            turn;
    TARGET        *target;
    ACTION         action;
    ACTION         action2;
    int            time;
    int            time2;
    int            motion;
    int            press;
    char           pad1[20];
    short          sounds[4];
};

/*---------------------------------------------------------------------------*/

static inline void SetAction( Work *work, int action, int interp )
{
    work->motion = action;
    GM_ConfigObjectAction( &work->body, action, 0, interp );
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
void JML_Action( Work *work );

/* jml_act.c */
void JeepMerylActionMain( Work *work );

#endif // __MGS_TAKABE_JEEP_MRL_H__
