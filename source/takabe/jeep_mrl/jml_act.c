#include "jeep_mrl.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

void JeepMerylActionMain( Work *work )
{
    work->press = Takabe_JeepSystem.mrl_flags;
    Takabe_JeepSystem.mrl_flags &= 0xFFFF0000;
    JML_Action( work );
}
