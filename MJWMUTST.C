/*****************************************************************************
 * MJWMUTST.C - Mutants! v4.00: staves                                       *
 *                                                                           *
 * Originally by Eric Furrer and MajorWare Inc.                              *
 * WG3.2 and Major BBS V10 Port: Rick Hadsall 2026                           *
 *                                                                           *
 * Copyright (c) 2026 Rick Hadsall                                           *
 *                                                                           *
 * This program is free software: you can redistribute it and/or modify      *
 * it under the terms of the GNU Affero General Public License as published  *
 * by the Free Software Foundation, either version 3 of the License, or      *
 * (at your option) any later version.                                       *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              *
 * GNU Affero General Public License for more details.                       *
 *                                                                           *
 * You should have received a copy of the GNU Affero General Public License  *
 * along with this program. If not, see <https://www.gnu.org/licenses/>.     *
 *                                                                           *
 *****************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "layer.h"
#include "mjwmutx.h"
#include "mjwmuth.h"
#include "mjwmutp.h"

void
dun_staf(void)   /* staves action handler */
{
    int member,dir,rout;
    if (dmargc < 3) dun_hlp();
    else {
        member=dun_ihand(dmargv[2],3);
        if (member >-1) {
            if (pitemptr[dunwho->dunite[member]].pitty != STAFF) {
                dun_msg(dusrnum,STUNS,pitemptr[dunwho->dunite[member]].pitnam);
            }
            else {
                dir=dun_getdir(dmargv[1]);
                if (dir ==-1) dun_hlp();
                else {
                    if (dunwho->dunist[member] <=0) dun_msg(dusrnum,STHU,pitemptr[dunwho->dunite[member]].pitnam);
                    else {
                        prf_msg(HEPST,dunwho->dunname,SEX,pitemptr[dunwho->dunite[member]].pitnam,gendir[dir]);
                        dun_outdun(PLYROOM,-1,dusrnum,0);
                        rout=pitemptr[dunwho->dunite[member]].pdspe;
                        if (rout == 0) {
                            dun_msg(dusrnum,OKSTAF,pitemptr[dunwho->dunite[member]].pitnam);
                        }
                        else if (rout == 1)  dun_lich();
                        else if (rout == 2)  dun_stcre(dir);
                        else if (rout == 3)  dun_pois();
                        else dun_msg(dusrnum,OKSTAF,pitemptr[dunwho->dunite[member]].pitnam);
                        dunwho->dunist[member]--;
                    }
                }
            }
        }
        else dun_hlp();
    }
}

/**************************************************************************
*                          STAVES ACTION ROUTINES                        *
**************************************************************************/

void
dun_stcre(int dir)     /*  staff of creation! */
{
    int member;
    member=dun_ihand(dmargv[2],3);
    if (dun_load(dun_getrm(dunwho->dunxc+genx[dir],dunwho->dunyc+geny[dir],dunwho->dunzc+genz[dir])) == 0) {
        dun_crm(dunwho->dunxc+genx[dir],dunwho->dunyc+geny[dir],dunwho->dunzc+genz[dir]);
    }
    else {
        dunwho->dunist[member]++;
        dun_msg(dusrnum,NOTHAP);
    }
}
