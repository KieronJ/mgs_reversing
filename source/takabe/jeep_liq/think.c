#include "jeep_liq.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "overlays/s19b/takabe/jeep.h"

/*---------------------------------------------------------------------------*/

extern int s19b_dword_800DE650;

static short s19b_dword_800C3AC8[] = {
    20, 20, 16, 12, 5
};

/*---------------------------------------------------------------------------*/

int s19b_spark2_m_800D9680(Work *work)
{
    int js = Takabe_JeepSystem.liq_flags;

    if (js & 0x1000)
    {
        work->think3 = 4;
        work->count3 = 0;
        work->press |= 0x10;
        return 1;
    }
    if (js & 0x2)
    {
        work->press |= 0x02000000;
    }
    else if (js & 0x8000)
    {
        work->press = 0x04000000;
        return 1;
    }
    else if (work->motion == 0x14)
    {
        work->think3 = 4;
        work->count3 = 0;
        work->press |= 0x10;
        return 1;
    }
    return 0;
}

void s19b_spark2_m_800D9704(Work *work)
{
    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->sn_dis < 0xFA0 || work->field_93C != 0)
    {
        int f930 = work->sn_dir;
        int new_f914;

        if ((unsigned)(f930 - 0x601) < 0x3FF)
        {
            new_f914 = 1;
        }
        else if ((unsigned)(f930 - 0x201) < 0x3FF)
        {
            new_f914 = 3;
        }
        else if ((unsigned)(f930 - 0xA01) < 0x3FF)
        {
            new_f914 = 2;
        }
        else
        {
            work->count3 += 1;
            return;
        }

        work->think3 = new_f914;
        work->count3 = 0;
        return;
    }

    work->count3 += 1;
}

void s19b_spark2_m_800D97A8(Work *work)
{
    int v;

    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->motion != 1)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 0x4C)
    {
        work->think3 = 0;
        work->count3 = 0;
        return;
    }

    v = s19b_dword_800DE650;
    if (work->count3 == v + 6 || work->count3 == v + 9 || work->count3 == v + 0xC)
    {
        work->press |= 8;
    }
    work->press |= 1;
    work->dir = work->sn_dir;
    work->count3 += 1;
}

void s19b_spark2_m_800D985C(Work *work)
{
    int v;

    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->motion != 3)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 0x4C)
    {
        work->think3 = 0;
        work->count3 = 0;
        return;
    }

    v = s19b_dword_800DE650;
    if (work->count3 == v + 6 || work->count3 == v + 9 || work->count3 == v + 0xC)
    {
        work->press |= 8;
    }
    work->press |= 2;
    work->dir = work->sn_dir;
    work->count3 += 1;
}

void s19b_spark2_m_800D9910(Work *work)
{
    int v;

    if (s19b_spark2_m_800D9680(work) != 0)
    {
        return;
    }

    if (work->motion != 2)
    {
        work->count3 = 0;
    }

    if (work->count3 >= 0x4C)
    {
        work->think3 = 0;
        work->count3 = 0;
        return;
    }

    v = s19b_dword_800DE650;
    if (work->count3 == v + 6 || work->count3 == v + 9 || work->count3 == v + 0xC)
    {
        work->press |= 8;
    }
    work->press |= 4;
    work->dir = work->sn_dir;
    work->count3 += 1;
}

void s19b_spark2_m_800D99C4(Work *work)
{
    int js = Takabe_JeepSystem.liq_flags;
    work->press |= 0x10;
    if (work->count3 >= 61 || (js & 0x2000))
    {
        work->field_93C = 1;
        work->think3 = 0;
    }
    if (js & 0x2)
    {
        work->think3 = 1;
        work->press |= 0x02000000;
    }
    work->count3 += 1;
}

void s19b_spark2_m_800D9A30(Work *work)
{
    if (Takabe_JeepSystem.liq_flags & 0x1000)
    {
        work->think3 = 4;
        work->count3 = 0;
        work->press |= 0x10;
    }
    else
    {
        work->count3 += 1;
    }
}

void s19b_spark2_m_800D9A74(Work *work)
{
    int new_f900 = work->press | 0x10;
    int js = Takabe_JeepSystem.liq_flags;
    work->press = new_f900;
    if (js & 0x2000)
    {
        work->think3 = 0;
    }
    work->count3 += 1;
}

void s19b_spark2_m_800D9AA8( Work *work )
{
    switch ( work->think3 )
    {
    case 0:
        s19b_spark2_m_800D9704( work );
        break;
    case 1:
        s19b_spark2_m_800D97A8( work );
        break;
    case 2:
        s19b_spark2_m_800D985C( work );
        break;
    case 3:
        s19b_spark2_m_800D9910( work );
        break;
    case 4:
        s19b_spark2_m_800D99C4( work );
        break;
    }
}

void s19b_spark2_m_800D9B38( Work *work )
{
    switch ( work->think3 )
    {
    case 0:
        s19b_spark2_m_800D9A30( work );
        break;
    case 4:
        s19b_spark2_m_800D9A74( work );
        break;
    }
}

void s19b_spark2_m_800D9B88( Work *work )
{
    switch ( work->think2 )
    {
    case 0:
        s19b_spark2_m_800D9AA8( work );
        break;
    case 1:
        s19b_spark2_m_800D9B38( work );
        break;
    }

    if ( Takabe_JeepSystem.liq_flags & 0x10000000 )
    {
        work->think2 = 1;
    }
    else
    {
        work->think2 = 0;
    }
}

/*---------------------------------------------------------------------------*/

void JeepLiquidThink( Work *work )
{
    short *table;
    int level;

    table = s19b_dword_800C3AC8;

    work->dir = -1;
    work->press = 0;

    level = GM_GameLevel + 1;
    s19b_dword_800DE650 = table[ level ];

    switch ( work->think1 )
    {
    case 0:
        s19b_spark2_m_800D9B88( work );
        break;
    }

    Takabe_JeepSystem.liq_flags &= 0xFFFF0000;
    work->field_920 += 1;
}
