/*****************************************************************************
 * MJWMUTPR.C - Mutants! v4.00: player routines                              *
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
#include "mjwriph.h"
#include "layer.h"
#include "mjwmutx.h"
#include "mjwmuth.h"
#include "mjwmutp.h"

void
dun_dirh(void)
{
    int dir,dir2;
    if (dunwho->dunaptr.mutflags&ENCUMD) {
        dun_msg(dusrnum,ENCUMB2);
        return;
    }
    dir=dun_getdir(dmargv[0]);
    dir2=1;
    if (dir == 1 || dir == 3) {
        dir2=-1;
    }
    
    /* is there a wall? */
    if (proomptr.prmdir[dir] == 0) {
        if (dunwho->dunaptr.mutflags&WALK) {
            if (dunwho->dunxc+genx[dir] > 98 || dunwho->dunxc+genx[dir] <-98 ||
            dunwho->dunyc+geny[dir] > 98 || dunwho->dunyc+geny[dir] <-98) {
                prf("You get thrown back!\r");
                dun_outply(dusrnum);
                return;
            }
            dun_crm(dunwho->dunxc+genx[dir],dunwho->dunyc+geny[dir],dunwho->dunzc+genz[dir]);
            dunwho->dunxc+= (SHORT)genx[dir];
            dunwho->dunyc+= (SHORT)geny[dir];
            dun_load(PLYROOM);
        }
        else {
            dun_msg(dusrnum,BLOCK);
        }
        return;
    }
    
    /* is there an exit or open gate (10) ? */
    if (proomptr.prmdir[dir] == 1 || proomptr.prmdir[dir] == 10) {
        if (dun_dark(0) == 0 && !(dunwho->dunaptr.mutflags&INVIS)) {
            prf_msg(SOLEFT,dunwho->dunname,gendir[dir]);
            dun_outdun(PLYROOM,dusrnum,-1,0);
        }
        dunwho->dunxc= dunwho->dunxc+ (SHORT)genx[dir];
        dunwho->dunyc= dunwho->dunyc+ (SHORT)geny[dir];
        dunwho->dunzc= dunwho->dunzc+ (SHORT)genz[dir];
        
        /* reach limits of map? */
        if (dunwho->dunxc <-98 || dunwho->dunxc > 98 || dunwho->dunyc <-98 || dunwho->dunyc > 98) {
            prf("You get thrown back!\r");
            dun_outply(dusrnum);
            dunwho->dunxc= dunwho->dunxc- (SHORT)genx[dir];
            dunwho->dunyc= dunwho->dunyc- (SHORT)geny[dir];
            dunwho->dunzc= dunwho->dunzc- (SHORT)genz[dir];
            return;
        }
        
        /* we create a room if none exists; this could be due to flaws in
           the maps */

        if (dun_load(PLYROOM) == 0) {
            dunwho->dunxc= dunwho->dunxc- (SHORT)genx[dir];
            dunwho->dunyc= dunwho->dunyc- (SHORT)geny[dir];
            dunwho->dunzc= dunwho->dunzc- (SHORT)genz[dir];
            if (dusrnum < nterms && dusrnum > -1) {
                prf("***\rA magical force strikes you and throws you back!\r");
                prf("***\rYou get the feeling you should leave.\r");
                outprf(usrnum);
            }
            return;
        }
        if (dun_dark(0) == 0) {
            dun_chknlig();
        }
        dun_mapit(genx[dir],geny[dir]);
        if ((!(dunwho->dunaptr.mutflags&WALK)) && !sameas(proomptr.bared,"")) {
            if (!sameas(dunwho->dunname,proomptr.bared)) {
                dun_msg(dusrnum,STRUCK);
                dunwho->dunxc= dunwho->dunxc- (SHORT)genx[dir];
                dunwho->dunyc= dunwho->dunyc- (SHORT)geny[dir];
                dunwho->dunzc= dunwho->dunzc- (SHORT)genz[dir];
                dun_mapit(-genx[dir],-geny[dir]);
                prf_msg(STRUCK2,dunwho->dunname,gendir[dir+dir2]);
                dun_outdun(PLYROOM,dusrnum,-1,0);
                return;
            }
        }
        if (dun_dark(0) == 0 && !(dunwho->dunaptr.mutflags&INVIS)) {
            prf_msg(ARRIVE,dunwho->dunname,gendir[dir+dir2]);
            dun_outdun(PLYROOM,dusrnum,-1,3);
        }
        else {
            prf_msg(FOOTCL);
            dun_outdun(PLYROOM,dusrnum,-1,0);
        }
        if (dusrnum < monstart) {
            dun_look();
        }
    }
    else if (proomptr.prmdir[dir] == 2) {
        dun_msg(dusrnum,CANWI);
    }
    else if (proomptr.prmdir[dir] > 10 && proomptr.prmdir[dir] < 20) {
        dun_msg(dusrnum,CANDO);
    }
    else if (proomptr.prmdir[dir] > 19) {
        dun_msg(dusrnum,CANFO);
    }
}


void
dun_mapw(void)  /* display map */
{
    int x,y;
    if (dusrnum < monstart) {
        prf("\r       NORTH\r");
        for (y=0; y < 9; y++) {
            for (x=0; x < 9; x++) {
                if (y == 4 && x == 4) {
                    prf("Y ");
                }
                else prf("%c ",mutmap[dusrnum].play_map[x][y]);
            }
            prf("\r");
        }
        prf("\rm-maintenance shop\rt-trading center\r#-roadway\r");
        dun_outply(dusrnum);
    }
}

void
dun_gbye(void)      /* see ya user! */
{
    int ctr;
    char what[255];
    dusrnum=usrnum;
    merr=39;
    dunwho=getply(dusrnum);
    if (dunwho->dunaptr.combat > 0) {
        dun_msg(dusrnum,CNTINCOM);
        return;
    }
    if (usrnum == gpoll) {
        stop_polling(usrnum);
        gpoll=-1;
        merr=40;
        for (ctr=0; ctr < nterms; ctr++) {
            if (getply(ctr)->dunaptr.stt == PLAYING && ctr != usrnum) {
                gpoll=ctr;
                begin_polling(gpoll,monspoll);
                ctr=nterms;
            }
        }
    }
    btupmt(usrnum,0);
    dun_saveply();
    dunwho->dunaptr.stt=SELCLASS;
    usrptr->substt=SELCLASS;
    mjfmt(what,sizeof(what),"%s %s has just dematerialized from this world.",
    classptr[dunwho->duncla].clanam,dunwho->dunname);
    dun_telm(what);
}

void
dun_look(void)
{
    // look around
    int i,dir,dir2;
    dun_load(PLYROOM);
    if (dun_dark(0) == 1) {
        dun_msg(dusrnum,TOODARK);
    }
    else {
        if (dmargc == 1) {
            dun_desc();
        }
        else {
            if ((i=dun_isply(dmargv[1])) >-1) {
                merr=41;
                prf_msg(ULOOKA,dunwho->dunname,getply(i)->dunname);
                dun_outdun(PLYROOM,i,dusrnum,0);
                dun_msg(i,LOOKU,dunwho->dunname);
                if (i < monstart) {
                    dun_msg(dusrnum,ITSPL,spr("%d",getply(i)->dunlev),
                    classptr[getply(i)->duncla].clanam);
                }
                else {
                    dun_msg(dusrnum,ITSPL,spr("%d",getply(i)->dunlev),
                    pmonsptr[getply(i)->duncla].monnam);
                }
                if (getply(i)->dunhp == getply(i)->maxhp) {
                    dun_msg(dusrnum,GOODHE,getply(i)->dunname);
                }
                else if (getply(i)->dunhp > (getply(i)->maxhp-(getply(i)->maxhp/4))) {
                    dun_msg(dusrnum,HEAL20,getply(i)->dunname);
                }
                else if (getply(i)->dunhp > (getply(i)->maxhp-(getply(i)->maxhp/3))) {
                    dun_msg(dusrnum,HEAL40,getply(i)->dunname);
                }
                else if (getply(i)->dunhp > (getply(i)->maxhp-(getply(i)->maxhp/2))) {
                    dun_msg(dusrnum,HEAL60,getply(i)->dunname);
                }
                else {
                    dun_msg(dusrnum,HEAL80,getply(i)->dunname);
                }
                if (getply(i)->dunite[0] >-1) {
                    dun_msg(dusrnum,PLCAR,getply(i)->dunname,
                    pitemptr[getply(i)->dunite[0]].pitnam);
                }
            }
            else if (dun_ihand(dmargv[1],2) >-1) {
                i=dun_ihand(dmargv[1],2);
                if (pitemptr[dunwho->dunite[i]].pitty == STAFF) {
                    dun_msg(dusrnum,STBL,ITEMSCAN.pitnam,
                    spr("%d",dunwho->dunist[i]));
                }
                else if (pitemptr[dunwho->dunite[i]].pitty == SWORD) {
                    if (dunwho->dunist[i] > 100) {
                        dun_msg(dusrnum,MAGICAL,ITEMSCAN.pitnam,
                        spr("%d",dunwho->dunist[i]-100),
                        ITEMSCAN.pitnam);
                    }
                    else {
                        prf("The %s ",ITEMSCAN.pitnam);
                        if (dunwho->dunist[i] > 90) {
                            prf_msg(VERSH);
                        }
                        else if (dunwho->dunist[i] > 70) {
                            prf_msg(SOMSH);
                        }
                        else if (dunwho->dunist[i] > 50) {
                            prf_msg(SOBAT);
                        }
                        else if (dunwho->dunist[i] > 30) {
                            prf_msg(SOCHI);
                        }
                        else if (dunwho->dunist[i] > 10) {
                            prf_msg(SODUL);
                        }
                        else {
                            prf_msg(SOUSE);
                        }
                        dun_outply(dusrnum);
                    }
                }
                else if (pitemptr[dunwho->dunite[i]].pitty == ARMOR) {
                    if (dunwho->dunist[i] > 100) {
                        dun_msg(dusrnum,MAGICAL,ITEMSCAN.pitnam,
                        spr("%d",dunwho->dunist[i]-100),
                        ITEMSCAN.pitnam);
                    }
                    else {
                        prf_msg(ARMIS);
                        if (dunwho->dunist[i] > 90) {
                            prf_msg(AREXC);
                        }
                        else if (dunwho->dunist[i] > 70) {
                            prf_msg(ARGOO);
                        }
                        else if (dunwho->dunist[i] > 50) {
                            prf_msg(ARBAT);
                        }
                        else if (dunwho->dunist[i] > 30) {
                            prf_msg(ARCHI);
                        }
                        else if (dunwho->dunist[i] > 10) {
                            prf_msg(ARDAM);
                        }
                        else {
                            prf_msg(ARFAL);
                        }
                        dun_outply(dusrnum);
                    }
                }
                else if (pitemptr[dunwho->dunite[i]].pitty == SKULL) {
                    if (dunwho->dunist[i] == 111) {
                        dun_msg(dusrnum,BONES,"a human");
                    }
                    else {
                        mjfmt(BUFFER,sizeof(BUFFER),"%s%s",dun_aoran(pmonsptr[dunwho->dunist[i]].monnam,1),pmonsptr[dunwho->dunist[i]].monnam);
                        dun_msg(dusrnum,BONES,BUFFER);
                    }
                }
                else if (pitemptr[dunwho->dunite[i]].pitty == SCROLL) {
                    dun_msg(dusrnum,SCROLLID,dun_aoran(pspelptr[dunwho->dunist[i]].spenam,1),pspelptr[dunwho->dunist[i]].spenam);
                }
                else {
                    dun_msg(dusrnum,LOOKL,pitemptr[dunwho->dunite[i]].pitnam);
                }
            }
            else {
                dir=dun_getdir(dmargv[1]);
                if (dir >-1) {
                    dir2=1;
                    if (dir == 1 || dir == 3) dir2=-1;
                    if (dun_load(dun_getrm(dunwho->dunxc+genx[dir],dunwho->dunyc+geny[dir],dunwho->dunzc+genz[dir])) == 1) {
                        if (proomptr.prmdir[dir+dir2] == 1 || proomptr.prmdir[dir+dir2] == 10) {
                            dunwho->dunxc= dunwho->dunxc+ (SHORT)genx[dir];
                            dunwho->dunyc= dunwho->dunyc+ (SHORT)geny[dir];
                            dunwho->dunzc= dunwho->dunzc+ (SHORT)genz[dir];
                            gloflag=1;
                            prf("You're looking %s...\r",gendir[dir]);
                            dun_outply(dusrnum);
                            dun_desc();
                            gloflag=0;
                            prf_msg(PEER,dunwho->dunname,gendir[dir+dir2]);
                            dun_outdun(PLYROOM,dusrnum,-1,0);
                            dunwho->dunxc= dunwho->dunxc- (SHORT)genx[dir];
                            dunwho->dunyc= dunwho->dunyc- (SHORT)geny[dir];
                            dunwho->dunzc= dunwho->dunzc- (SHORT)genz[dir];
                            prf_msg(LOOKT,dunwho->dunname,gendir[dir]);
                            dun_outdun(PLYROOM,dusrnum,-1,0);
                        }
                        else dun_msg(dusrnum,CANSEE);
                    }
                    else dun_msg(dusrnum,CANSEE);
                }
                else dun_msg(dusrnum,CANSEEW,dmargv[1]);
            }
        }
    }
}

void
dun_desc(void)
{
    int i;
    mjfmt(BUFFER,sizeof(BUFFER),"%s%s\r",RED,proomptr.sign);
    prf("%s",BUFFER);
    mjfmt(BUFFER,sizeof(BUFFER),"%sCompass: (%dE : %dN)\r",GREEN,dunwho->dunxc,dunwho->dunyc);
    prf("%s",BUFFER);
    for (i=0; i<4; i++) {
        if (proomptr.prmdir[i] == 10) {
            mjfmt(BUFFER,sizeof(BUFFER),"%s%-6s- %sopen gate.\r",YELLOW,gendir[i],CYAN);
        }
        else if (proomptr.prmdir[i] == 2) {
            mjfmt(BUFFER,sizeof(BUFFER),"%s%-6s- %swall of ice.\r",YELLOW,gendir[i],CYAN);
        }
        else if (proomptr.prmdir[i] > 10 && proomptr.prmdir[i] < 20) {
            mjfmt(BUFFER,sizeof(BUFFER),"%s%-6s- %sclosed gate.\r",YELLOW,gendir[i],CYAN);
        }
        else if (proomptr.prmdir[i] > 19) {
            mjfmt(BUFFER,sizeof(BUFFER),"%s%-6s- %sion force field.\r",YELLOW,gendir[i],CYAN);
        }
        else if (proomptr.prmdir[i] == 1) {
            mjfmt(BUFFER,sizeof(BUFFER),"%s%-6s- %sarea continues.\r",YELLOW,gendir[i],CYAN);
        }
        if (proomptr.prmdir[i] > 0) prf("%s",BUFFER);
    }
    dun_outply(dusrnum);
    dun_item();
    dun_who();
}

void
dun_who(void)   /* who's here and around */
{
    int eggs,hatching;
    int i, ctr, ref[100] = { 0 }, ii, flag, alshad[4] = { 0 }, hs;
    char trimmed[15];
    char dshad[100];
    PLAYER *dunoth;
    ctr=0;
    eggs=0;
    hatching=0;
    setmem(dshad,100,0);
    for (i=0; i < 4; i++) {
        alshad[i]=0;
    }
    
    /* modified with hashing for increased speed; v3.00 EGF 01/23/94 */
    
    hs=gethash(dunwho->dunzc)->ctr;

    for (i=0; i < hs; i++) {
        if (ctr > 98) {
            break;
        }
        merr=42;
        dunoth=getply(gethash(dunwho->dunzc)->who[i]);
        if (gethash(dunwho->dunzc)->who[i] != dusrnum && (dunoth->dunaptr.stt == PLAYING || dunoth->dunaptr.stt == EGG || dunoth->dunaptr.stt == HATCH)) {
            if (!(dunoth->dunaptr.mutflags&INVIS)) {
                if (dunwho->dunxc == dunoth->dunxc && dunwho->dunyc == dunoth->dunyc) {
                    if (dunoth->dunaptr.stt == PLAYING) {
                        ref[ctr]=gethash(dunwho->dunzc)->who[i];
                        ctr++;
                    }
                    else if (dunoth->dunaptr.stt == EGG || dunoth->dunaptr.stt == HATCH) {
                        eggs++;
                        if (dunoth->dunaptr.stt == HATCH) {
                           hatching++;
                        }
                    }
                }
                else {
                    // modified 04.13.93
                    for (ii=0; ii < 4; ii++) {
                        if (alshad[ii] == 0 && proomptr.prmdir[ii] > 0 && proomptr.prmdir[ii] < 11) {
                            if (dunwho->dunxc == dunoth->dunxc-genx[ii] && dunwho->dunyc == dunoth->dunyc-geny[ii]) {
                                if (dunoth->dunaptr.stt == PLAYING) {
                                    stlcat(dshad,gendir[ii],sizeof(dshad));
                                    stlcat(dshad,", ",sizeof(dshad));
                                    alshad[ii]=1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (ctr > 0) {
        if (sameas(dmargv[0],"who") && dusrnum < monstart) {
            rip_resetboxes();
        }
        for (i=0; i<ctr; i++) {
            if (ctr < 10 && sameas(dmargv[0],"who") && dusrnum < monstart) {
                merr=43;
                mjcpy(trimmed,sizeof(trimmed),getply(ref[i])->dunname,12);
                trimmed[11]='\0';
                rip_cbutton(trimmed);
            }
            merr=44;
            prf("%s",getply(ref[i])->dunname);
            if (i < (ctr-1)) {
                prf(", ");
            }
            else {
                prf(" ");
            }
            if (i == (ctr-2) && ctr > 1) {
                prf("and ");
            }
        }
        if (ctr > 1) {
            prf("are here with you.\r");
        }
        else {
            prf("is here.\r");
        }
        dun_outply(dusrnum);
    }
    if (sameas(dmargv[0],"who")) {
        rip_clrboxes();
        if (ctr == 0) {
            dun_msg(dusrnum,LOONO);
        }
        prf_msg(LOOW,dunwho->dunname);
        dun_outdun(PLYROOM,dusrnum,-1,0);
    }
    if (dshad[0] != '\0' && gloflag == 0) {
        dshad[strlen(dshad)-2]='\0';
        dun_msg(dusrnum,SHADO," to the ",dshad);
    }
    if (eggs == 1) {
        if (hatching) {
            dun_msg(dusrnum,EGG1H);
        }
        else {
            dun_msg(dusrnum,EGG1);
        }
    }
    else if (eggs > 1) {
        dun_msg(dusrnum,EGGS,spr("%d",eggs),spr("%d",hatching));
    }
    /* monsters hostile v 2.20 */
    if (!(dunwho->dunaptr.mutflags&INVIS)) {
        flag=0;
        if (dmargc == 1 && ctr > 0) {
            for (i=0; i < ctr; i++) {
                if (dun_rand(HOSTILE) == 0) {
                    if ((getply(ref[i])->dunaptr.pcomba ==-1 || getply(ref[i])->dunaptr.pcomba > nterms) && ref[i] > nterms-1) {
                        flag=1;
                        addcomhash(ref[i]);
                        getply(ref[i])->dunaptr.pcomba=dusrnum;
                        if (i > 0) prf("***\r");
                        prf("%s ",  getply(ref[i])->dunname);
                        prf("%ss: ",pmonsptr[getply(ref[i])->duncla].montal);
                        prf("%s, ", pmonsptr[getply(ref[i])->duncla].monbat);
                        prf("%s!\r",dunwho->dunname);
                    }
                }
            }
            if (flag == 1) {
                dun_outdun(PLYROOM,-1,-1,4);
            }
        }
    }
}

void
dun_stat(void)   /* player statistics */
{
    merr=45;
    prf("\r");
    prf("%sName: %s%s / %s\r",CYAN,YELLOW,dunwho->dunname,classptr[dunwho->duncla].clanam);
    prf("%sExhaustion    : %s%-3d%\r",CYAN,YELLOW,dunwho->dunaptr.exhaust);
    prf("%sStr: %s%-3d    %sInt: %s%-3d   %sWis: %s%-3d\r",CYAN,YELLOW,dunwho->dunstr,CYAN,YELLOW,dunwho->dunint,CYAN,YELLOW,dunwho->dunwis);
    prf("%sDex: %s%-3d    %sCon: %s%-3d   %sCha: %s%-3d\r",CYAN,YELLOW,dunwho->dundex,CYAN,YELLOW,dunwho->duncon,CYAN,YELLOW,dunwho->duncha);
    prf("%sHit Points    %s: %-3d / %-3d",CYAN,YELLOW,dunwho->dunhp,dunwho->maxhp);
    if (dunwho->poison > 0) prf(" %sPOISONED!",RED);
    prf("\r");
    prf("%sExp. Points   : %s%-7s %sLevel: %s%-3d\r",CYAN,YELLOW,spr("%ld",dunwho->dunscr),YELLOW,YELLOW,dunwho->dunlev);
    prf("%sRiblets       : %s%-7s\r",CYAN,YELLOW,spr("%ld",dunwho->dungold));
    prf("%sIons          : %s%-7s\r",CYAN,YELLOW,spr("%ld",dunwho->spcomp));
    prf("%sWearing Armor : ",CYAN);
    if (dunwho->dunarm >-1) prf("%s%s ",YELLOW,pitemptr[dunwho->dunarm].pitnam);
    else prf("%sNothing.",YELLOW);
    prf(" %sArmour Class: %s%-3d\r",CYAN,YELLOW,dun_armor(dusrnum));
    if (dunwho->dunaptr.pcomba >-1) {
        if (getply(dunwho->dunaptr.pcomba)->dunaptr.summon == 0) {
            prf("%sReady to Combat: %s%-30s\r",CYAN,YELLOW,getply(dunwho->dunaptr.pcomba)->dunname);
        }
        else {
            prf("%sSUMMONED       : %s%-30s\r",CYAN,YELLOW,getply(dunwho->dunaptr.pcomba)->dunname);
        }
    }
    else {
        prf("%sReady to Combat: %sNO ONE\r",CYAN,YELLOW);
    }
    prf("%sReadied Spell  : %s",CYAN,YELLOW);
    dun_spre();
    prf("%sYear A.D.      : %s%d\r",CYAN,YELLOW,(dunwho->dunzc * 100)+2000);
    prf("\r");
    dun_inv();
}

void
dun_inv(void)    /* player inventory */
{
    static int pstat[1000];
    static char ptemp[255];
    int i,pflag;
    char trimmed[15];
    setmem(ptemp,255,0);
    for (i=0; i < itemsiz; i++) {
        pstat[i]=0;
    }
    prf_msg(INV,YELLOW,spr("%d",dunwho->dunaptr.totwt));
    if (sameas(dmargv[0],"inv") && dusrnum < monstart) {
        rip_resetboxes();
    }
    pflag=0;
    for (i=0; i < 10; i++) {
        if (dunwho->dunite[i] > -1) {
            stlcat(ptemp,ITEMSCAN.pitnam,sizeof(ptemp));
            if (sameas(dmargv[0],"inv") && dusrnum < monstart) {
                stzcpy(trimmed,ITEMSCAN.pitnam,12);
                trimmed[11]='\0';
                rip_cbutton(trimmed);
            }
            if (pstat[dunwho->dunite[i]] > 0) {
                stlcat(ptemp,spr(" (%d)",pstat[dunwho->dunite[i]]),sizeof(ptemp));
            }
            stlcat(ptemp,", ",sizeof(ptemp));
            pstat[dunwho->dunite[i]]++;
            pflag=1;
        }
    }
    if (sameas(dmargv[0],"inv") && dusrnum < monstart) {
        rip_clrboxes();
    }
    if (pflag == 0) {
        stlcat(ptemp,"Nothing.",sizeof(ptemp));
    }
    else {
        i=strlen(ptemp)-2;
        ptemp[i]='.';
        ptemp[i+1]='\0';
    }
    prf("%s%s\r",ptemp,CYAN);
    dun_outply(dusrnum);
    if (sameas(dmargv[0],"inv") && dun_dark(0) == 0 && !(dunwho->dunaptr.mutflags&INVIS)) {
        prf_msg(SUP,dunwho->dunname,SEX);
        dun_outdun(PLYROOM,dusrnum,-1,0);
    }
}

void
dun_item(void)    /* items on the ground */
{
    static int pstat[1000];
    int i,pflag;
    char trimmed[15],temp[30];
    static char ptemp[255];
    setmem(ptemp,255,0);
    pflag=0;
    for (i=0; i < itemsiz; i++) {
        pstat[i]=0;
    }
    if (sameas(dmargv[0],"items") && dusrnum < monstart) {
        rip_resetboxes();
    }
    for (i=0; i < 6; i++) {
        if (proomptr.pitem[i] > -1) {
            mjcpy(temp,sizeof(temp),pitemptr[proomptr.pitem[i]].pitnam,30);
            if (sameas(dmargv[0],"items") && dusrnum < monstart) {
                mjcpy(trimmed,sizeof(trimmed),pitemptr[proomptr.pitem[i]].pitnam,12);
                trimmed[11]='\0';
                rip_cbutton(trimmed);
            }
            if (temp[strlen(temp)-1] != 's') {
                stlcat(ptemp,dun_aoran(temp,0),sizeof(ptemp));
            }
            stlcat(ptemp,temp,sizeof(ptemp));
            if (pstat[proomptr.pitem[i]] > 0) {
                stlcat(ptemp,spr(" (%d)",pstat[proomptr.pitem[i]]),sizeof(ptemp));
            }
            stlcat(ptemp,", ",sizeof(ptemp));
            pstat[proomptr.pitem[i]]++;
            pflag=1;
        }
    }
    if (sameas(dmargv[0],"items") && dusrnum < monstart) {
        rip_clrboxes();
    }
    if (pflag != 0) {
        ptemp[strlen(ptemp)-2]='.';
        dun_msg(dusrnum,GRO,YELLOW,CYAN,ptemp);
    }
    if (sameas(dmargv[0],"items")) {
        if (pflag == 0) dun_msg(dusrnum,LONGR);
        prf_msg(PLLOO,dunwho->dunname);
        dun_outdun(PLYROOM,dusrnum,-1,0);
    }
}

void
dun_drop(void)   /* drop an item */
{
    int flag,flag2,i,tempi,temps;
    if (dmargc < 2) dun_hlp();
    else {
        flag=dun_ihand(dmargv[1],2);
        if (flag >-1) {
            dun_msg(dusrnum,DROPI,pitemptr[dunwho->dunite[flag]].pitnam);
            if (dun_dark(0) == 0 && !(dunwho->dunaptr.mutflags&INVIS)) {
                prf("%s dropped %s %s.\r",dunwho->dunname,SEX,pitemptr[dunwho->dunite[flag]].pitnam);
            }
            else {
                dun_msg(dusrnum,HITGR);
            }
            dun_outdun(PLYROOM,dusrnum,-1,0);
            flag2=-1;
            for (i=0; i<6; i++) {
                if (proomptr.pitem[i] ==-1) {
                    flag2=i;
                    i=6;
                }
            }
            if (flag2 ==-1) {
                flag2=dun_rand(6);
                if (dun_dark(0) == 0) {
                    dun_msg(dusrnum,IMA,dun_aoran(pitemptr[proomptr.pitem[flag2]].pitnam,0),pitemptr[proomptr.pitem[flag2]].pitnam);
                    prf_msg(IDI,pitemptr[proomptr.pitem[flag2]].pitnam);
                    dun_outdun(PLYROOM,dusrnum,-1,0);
                }
                else dun_msg(dusrnum,MENT,pitemptr[dunwho->dunite[flag]].pitnam);
            }
            tempi=proomptr.pitem[flag2];
            temps=proomptr.pitst[flag2];
            proomptr.pitem[flag2]=dunwho->dunite[flag];
            proomptr.pitst[flag2]=dunwho->dunist[flag];
            dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[flag]].wieght;
            updcas();
            dunwho->dunite[flag]= (SHORT)tempi;
            dunwho->dunist[flag]= (SHORT)temps;
            if (tempi >-1) {
                dunwho->dunaptr.totwt+=pitemptr[dunwho->dunite[flag]].wieght;
            }
            if (dunwho->dunaptr.mutflags&ENCUMD && dunwho->dunaptr.totwt < 
            (doptions.mxwgt * dunwho->dunstr)) {
                dunwho->dunaptr.mutflags&=~ENCUMD;
            }
        }
        else dun_msg(dusrnum,NOTCAR,dmargv[1]);
    }
}

void
dun_get(void)   /* get an item */
{
    int i,pflag1,pflag2,ptemp,ptemp2;
    if (dmargc < 2) {
        dun_hlp();
    }
    else {
        if (sameto(dmargv[1],"egg")) {
            if (dusrnum < nterms) {
                prf("Hey! Eggs are poisonous!\r");
                outprf(dusrnum);
            }
            return;
        }
        if (dun_dark(0) == 1) {
            dun_msg(dusrnum,TOODARK);
        }
        else {
            pflag1=-1;
            for (i=0; i<10; i++) {
                if (dunwho->dunite[i] ==-1) {
                    pflag1=i;
                    i=11;
                }
            }
            pflag2=dun_ifloor(dmargv[1],2);
            if (pflag2 >-1) {
                ptemp=-1;
                ptemp2=-1;
                if (pitemptr[proomptr.pitem[pflag2]].wieght > (MAXSTR * 2) && dusrnum < monstart && dunwho->dunstr < 60) {
                    dun_msg(dusrnum,NOSTR);
                }
                else {
                    if (pflag1 ==-1) {
                        pflag1=dun_rand(10);
                        dun_msg(dusrnum,FESAC,pitemptr[dunwho->dunite[pflag1]].pitnam);
                        if (!(dunwho->dunaptr.mutflags&INVIS)) {
                            prf_msg(OFES,dun_aoran(pitemptr[dunwho->dunite[pflag1]].pitnam,0),pitemptr[dunwho->dunite[pflag1]].pitnam,dunwho->dunname);
                        }
                        else {
                            prf_msg(IMAP,dun_aoran(pitemptr[dunwho->dunite[pflag1]].pitnam,0),pitemptr[dunwho->dunite[pflag1]].pitnam);
                        }
                        dun_outdun(PLYROOM,dusrnum,-1,0);
                        ptemp=dunwho->dunite[pflag1];
                        ptemp2=dunwho->dunist[pflag1];
                    }
                    dun_msg(dusrnum,PIC,pitemptr[proomptr.pitem[pflag2]].pitnam);
                    if (!(dunwho->dunaptr.mutflags&INVIS)) {
                        prf_msg(HPIC,dunwho->dunname,pitemptr[proomptr.pitem[pflag2]].pitnam);
                    }
                    else {
                        prf_msg(IDI,pitemptr[proomptr.pitem[pflag2]].pitnam);
                    }
                    dun_outdun(PLYROOM,dusrnum,-1,0);
                    if (proomptr.pitem[pflag2] >-1) {
                        dunwho->dunaptr.totwt+=pitemptr[proomptr.pitem[pflag2]].wieght;
                    }
                    dunwho->dunite[pflag1]=proomptr.pitem[pflag2];
                    dunwho->dunist[pflag1]=proomptr.pitst[pflag2];
                    if (ptemp >-1) {
                        dunwho->dunaptr.totwt-=pitemptr[pflag2].wieght;
                    }
                    proomptr.pitem[pflag2]= (SHORT)ptemp;
                    proomptr.pitst[pflag2]= (SHORT)ptemp2;
                    updcas();
                }
            }
            else dun_msg(dusrnum,NOI,dmargv[1]);
        }
    }
}

void
dun_thro(void)    /* throw something! */
{
    char ptemrm[10];
    int i,pflag,dir,dir2,dira,tstat,titem,itemh;
    if (dmargc < 3) dun_hlp();
    else {
        itemh=dun_ihand(dmargv[2],3);
        if (itemh ==-1) dun_msg(dusrnum,NOTCAR,dmargv[1]);
        else {
            stlcpy(ptemrm,"0\0",sizeof(ptemrm));
            dir=dun_getdir(dmargv[1]);
            if (dir >-1) {
                dun_msg(dusrnum,THRO,pitemptr[dunwho->dunite[itemh]].pitnam,gendir[dir]);
                if (!(dunwho->dunaptr.mutflags&INVIS)  && dun_dark(0) == 0) {
                    prf_msg(HTHRO,dunwho->dunname,SEX,pitemptr[itemh].pitnam,gendir[dir]);
                    dun_outdun(PLYROOM,dusrnum,-1,1);
                }
                dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[itemh]].wieght;
                dir2=1;
                if (dir == 1 || dir == 3) dir2=-1;
                dira=proomptr.prmdir[dir];
                mjcpy(ptemrm,sizeof(ptemrm),dun_getrm(dunwho->dunxc+genx[dir],dunwho->dunyc+geny[dir],dunwho->dunzc+genz[dir]),10);
                if (dira != 1 && dira != 10) mjcpy(ptemrm,sizeof(ptemrm),PLYROOM,10);
                if (!sameas(PLYROOM,ptemrm)) dun_load(ptemrm);
                pflag=-1;
                for (i=0; i<6; i++) {
                    if (proomptr.pitem[i] ==-1) {
                        pflag=i;
                        i=7;
                    }
                }
                titem=-1;
                tstat=-1;
                if (pflag ==-1) {
                    pflag=dun_rand(6);
                    dun_msg(dusrnum,IMA,dun_aoran(pitemptr[proomptr.pitem[pflag]].pitnam,0),pitemptr[proomptr.pitem[pflag]].pitnam);
                    dun_outply(dusrnum);
                    if (dun_dark(0) == 0) {
                        prf_msg(IDI,pitemptr[proomptr.pitem[pflag]].pitnam);
                        dun_outdun(ptemrm,dusrnum,-1,0);
                    }
                    titem=proomptr.pitem[pflag];
                    tstat=proomptr.pitst[pflag];
                    dunwho->dunaptr.totwt+=pitemptr[titem].wieght;
                }
                proomptr.pitem[pflag]=dunwho->dunite[itemh];
                proomptr.pitst[pflag]=dunwho->dunist[itemh];
                updcas();
                if (dira == 1) {
                    if (dun_dark(0) == 0) {
                        prf_msg(LANDD,pitemptr[dunwho->dunite[itemh]].pitnam,gendir[dir+dir2]);
                        dun_outdun(ptemrm,dusrnum,-1,1);
                    }
                }
                else {
                    if (dun_dark(0) == 0) {
                        prf_msg(LANDF,pitemptr[dunwho->dunite[itemh]].pitnam);
                    }
                    else {
                        prf_msg(HITGR);
                    }
                    dun_outdun(PLYROOM,-1,-1,1);
                }
                dunwho->dunite[itemh]= (SHORT)titem;
                dunwho->dunist[itemh]= (SHORT)tstat;
                if (dunwho->dunaptr.totwt <=(doptions.mxwgt * dunwho->dunstr)
                && dunwho->dunaptr.mutflags&ENCUMD) {
                    dunwho->dunaptr.mutflags&=~ENCUMD;
                }
            }
            else dun_hlp();
        }
    }
}

void
dun_comb(void)  /* combat a player */
{
    int flag;
    merr=46;
    if (dmargc < 2) {
        dun_hlp();
    }
    else {
        if (dun_dark(0) == 1) {
            dun_msg(dusrnum,TOODARK);
        }
        else {
            flag=dun_isply(dmargv[1]);
            if (flag ==-1) {
                dun_msg(dusrnum,NOI,dmargv[1]);
            }
            else {
                if (flag == dusrnum) {
                    dun_msg(dusrnum,CANTCOY);
                }
                else {
                    if (flag < monstart && dusrnum < monstart) {
                        if (dunwho->dunlev > (getply(flag)->dunlev+doptions.levkill)) {
                            if (!classptr[dunwho->duncla].killexempt) {
                                dun_msg(dusrnum,PICKLIT);
                                return;
                            }
                        }
                        else if (dunwho->dunlev < (getply(flag)->dunlev-doptions.levkill)) {
                            if (!classptr[dunwho->duncla].killexempt) {
                                dun_msg(dusrnum,PICKBIG);
                                return;
                            }
                        }
                    }
                    dunwho->dunaptr.pcomba=flag;
                    if (dusrnum > nterms-1) {
                        addcomhash(dusrnum);
                        prf("The %s %ss: %s, %s!\r",dunwho->dunname,pmonsptr[dunwho->duncla].montal,pmonsptr[dunwho->duncla].monbat,getply(dunwho->dunaptr.pcomba)->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,4);
                        dun_monconf(dusrnum);
                    }
                    if (dunwho->dunaptr.mutflags&INVIS) {
                        dun_disin();
                    }
                    dun_msg(dusrnum,RCOM1,getply(dunwho->dunaptr.pcomba)->dunname);
                    dun_msg(flag,RCOM2,dunwho->dunname);
                    prf_msg(RCOM3,dunwho->dunname,getply(dunwho->dunaptr.pcomba)->dunname);
                    dun_outdun(PLYROOM,dusrnum,flag,0);
                }
            }
        }
    }
}

void
dun_attk(void)  /* attack a player with hand-hand combat */
{
    int flag;
    char ptemp[NAMSIZ];
    merr=50;
    if (dun_dark(0) == 1) {
        dun_msg(dusrnum,TOODARK);
    }
    else {
        if (dmargc == 1) {
            if (dunwho->dunaptr.pcomba > -1) {
                mjcpy(ptemp,sizeof(ptemp),getply(dunwho->dunaptr.pcomba)->dunname,NAMSIZ);
            }
            else {
                dun_msg(dusrnum,NOTRC);
                return;
            }
        }
        else {
            mjcpy(ptemp,sizeof(ptemp),dmargv[1],NAMSIZ);
        }
        ptemp[19]='\0';
        flag=dun_isply(ptemp);
        if (flag ==-1) {
            if (dmargc == 1) {
                if (dunwho->dunaptr.pcomba > -1) {
                    dun_msg(dusrnum,NOI,getply(dunwho->dunaptr.pcomba)->dunname);
                }
                else {
                    dun_msg(dusrnum,COMWHO);
                }
            }
            else {
                dun_msg(dusrnum,WNH,dmargv[1]);
            }
        }
        else {
            if (sameas(getply(flag)->dunname,dunwho->dunname)) {
                dun_msg(dusrnum,CANTCOY);
            }
            else {
                if (flag < monstart) {
                    if (dunwho->dunlev > (getply(flag)->dunlev+doptions.levkill)) {
                        if (!classptr[dunwho->duncla].killexempt) {
                            dun_msg(dusrnum,PICKLIT);
                            return;
                        }
                    }
                    else if (dunwho->dunlev < (getply(flag)->dunlev-doptions.levkill)) {
                        if (!classptr[dunwho->duncla].killexempt) {
                            dun_msg(dusrnum,PICKBIG);
                            return;
                        }
                    }
                }
                if (dunwho->dunaptr.mutflags&INVIS) {
                    dun_disin();
                }
                if (dun_chkhit(flag,-1) == 1) {
                    dun_msg(dusrnum,MIS2,dun_ing(dmargv[0]),getply(flag)->dunname);
                    dun_msg(flag,MIS3,dunwho->dunname,dun_ing(dmargv[0]));
                    prf_msg(MIS4,dunwho->dunname,dun_ing(dmargv[0]),getply(flag)->dunname);
                    dun_outdun(PLYROOM,dusrnum,flag,5);
                    if (flag > monstart-1) dun_monconf(flag);
                    dun_dam(dusrnum,flag,-1);
                }
                else {
                    dun_msg(dusrnum,UMIS);
                    prf_msg(HMIS,dunwho->dunname,dun_ing(dmargv[0]),getply(flag)->dunname);
                    dun_outdun(PLYROOM,dusrnum,flag,0);
                    dun_msg(flag,YMIS,dunwho->dunname,dun_ing(dmargv[0]));
                }
            }
        }
    }
}

void
dun_give(void)  /* give riblets */
{
    int flag;
    long amount;
    char ptemp[NAMSIZ];
    merr=52;
    if (dmargc < 3) {
        dun_hlp();
        return;
    }
    mjcpy(ptemp,sizeof(ptemp),dmargv[1],NAMSIZ);
    flag=dun_isply(ptemp);
    if (flag ==-1) {
        dun_msg(dusrnum,WNH,dmargv[1]);
        return;
    }
    amount=atol(dmargv[2]);
    if (amount < 0) {
        dun_hlp();
        return;
    }
    if (amount > dunwho->dungold) {
        dun_msg(dusrnum,ONLH,spr("%ld",dunwho->dungold));
        return;
    }
    dunwho->dungold-=amount;
    getply(flag)->dungold+=amount;
    dun_msg(flag,GGIV,dunwho->dunname,spr("%ld",amount));
    dun_msg(dusrnum,UGGIV,getply(flag)->dunname,spr("%ld",amount));
}


void
dun_wiel(void)      /* wield a weopon */
{
    int flag,tex,itemh;
    merr=53;
    if (dmargc < 2) dun_hlp();
    else {
        if (dun_dark(0) == 1) {
            dun_msg(dusrnum,TOODARK);
        }
        else {
            if (dunwho->dunaptr.pcomba >-1) {
                flag=dun_isply(getply(dunwho->dunaptr.pcomba)->dunname);
            }
            else {
                flag=-1;
            }
            if (flag >-1) {
                itemh=dun_ihand(dmargv[1],2);
                if (itemh >-1) {
                    if (pitemptr[dunwho->dunite[itemh]].wieght > MAXSTR && dusrnum < monstart) {
                        dun_msg(dusrnum,NSTRW);
                    }
                    else if (dunwho->dunaptr.mutflags&ENCUMD && dusrnum < monstart) {
                        dun_msg(dusrnum,TOEN);
                    }
                    else if (dunwho->dunaptr.exhaust > 99 && dusrnum < monstart) {
                        dun_msg(dusrnum,TOEX);
                    }
                    else {
                        if (dunwho->dunaptr.mutflags&INVIS) {
                            dun_disin();
                        }
                        if (dun_chkhit(flag,itemh) == 1) {
                            dun_msg(dusrnum,PLHIT,getply(flag)->dunname,pitemptr[dunwho->dunite[itemh]].pitnam);
                            dun_msg(flag,WHHIT,dunwho->dunname,SEX,pitemptr[dunwho->dunite[itemh]].pitnam);
                            prf_msg(ALHIT,dunwho->dunname,getply(flag)->dunname,SEX,pitemptr[dunwho->dunite[itemh]].pitnam);
                            dun_outdun(PLYROOM,dusrnum,flag,5);
                            if (flag > monstart-1) dun_monconf(flag);
                            tex=pitemptr[dunwho->dunite[itemh]].wieght-dunwho->duncon;
                            if (tex > 0) dunwho->dunaptr.exhaust+=tex;
                            if (dunwho->dunaptr.exhaust > 100) dunwho->dunaptr.exhaust=100;
                            dun_dam(dusrnum,flag,itemh);
                        }
                        else {
                            dun_msg(dusrnum,DODGE,getply(flag)->dunname);
                            dun_msg(flag,MISS5,dunwho->dunname,SEX,pitemptr[dunwho->dunite[itemh]].pitnam);
                            prf_msg(MISS6,dunwho->dunname,getply(flag)->dunname,SEX,pitemptr[dunwho->dunite[itemh]].pitnam);
                            dun_outdun(PLYROOM,dusrnum,flag,0);
                        }
                    }
                }
                else {
                    dun_msg(dusrnum,NOTCAR,dmargv[1]);
                }
            }
            else {
                if (dunwho->dunaptr.pcomba >-1) {
                    dun_msg(dusrnum,WHN,getply(dunwho->dunaptr.pcomba)->dunname);
                }
                else {
                    dun_msg(dusrnum,NOTRC);
                }
            }
        }
    }
}

void
dun_lspe(void)  /* list a players spells */
{
    int i,flag,ctr,cost;
    merr=54;
    flag=0;
    ctr=0;
    for (i=0; i<20; i++) {
        if (dunwho->dunspe[i] >-1) {
            if (flag == 0) prf_msg(TRIO);
            cost=pspelptr[dunwho->dunspe[i]].spemem-dunwho->dunint;
            if (cost < 0) cost=0;
            prf("%-20s: %-3d ",pspelptr[dunwho->dunspe[i]].spenam,cost);
            flag=1;
            ctr++;
            if (ctr > 2) {
                prf("\r");
                ctr=0;
            }
        }
    }
    if (flag == 0) prf_msg(TRII);
    else if (flag == 1) prf("\r");
    dun_outply(dusrnum);
}

void
dun_wear(void)     /* wear some armor */
{
    int flag,flag2,flag3;
    merr=55;
    if (dmargc < 2) {
        dun_hlp();
    }
    else {
        flag=dun_ihand(dmargv[1],2);
        if (flag ==-1) {
            dun_msg(dusrnum,NOTCAR,dmargv[1]);
        }
        else {
            flag2=-1;
            flag3=-1;
            if (pitemptr[dunwho->dunite[flag]].pitty != 2) {
                dun_msg(dusrnum,NOTAR);
            }
            else {
                if (pitemptr[dunwho->dunite[flag]].wieght > (MAXSTR * 2) && dusrnum < monstart && dunwho->dunstr < 60) {
                    prf("You don't have the strength to put that on!\r");
                    outprf(dusrnum);
                    return;
                }
                if (dunwho->dunarm > -1) {
                    flag2=dunwho->dunarm;
                    flag3=dunwho->dunast;
                    dunwho->dunaptr.totwt=dunwho->dunaptr.totwt+pitemptr[flag2].wieght;
                    dun_msg(dusrnum,REAR,pitemptr[flag2].pitnam);
                    prf_msg(REARA,dunwho->dunname,SEX,pitemptr[flag2].pitnam);
                    dun_outdun(PLYROOM,dusrnum,-1,0);
                }
                dunwho->dunarm=dunwho->dunite[flag];
                dunwho->dunast=dunwho->dunist[flag];
                if (flag2 == -1) {
                    dunwho->dunite[flag]=-1;
                    dunwho->dunist[flag]=-1;
                }
                else {
                    dunwho->dunite[flag]= (SHORT)flag2;
                    dunwho->dunist[flag]= (SHORT)flag3;
                }
                dunwho->dunaptr.totwt=dunwho->dunaptr.totwt-pitemptr[dunwho->dunarm].wieght;
                dun_msg(dusrnum,PUTAR,pitemptr[dunwho->dunarm].pitnam);
                prf_msg(PUTARA,dunwho->dunname,SEX,pitemptr[dunwho->dunarm].pitnam);
                dun_outdun(PLYROOM,dusrnum,-1,0);
            }
        }
    }
}

void
dun_remo(void)   /* remove armor */
{
    int flag,i;
    merr=56;
    if (dunwho->dunarm >-1) {
        flag=-1;
        for (i=0; i<10; i++) {
            if (dunwho->dunite[i] ==-1) {
                flag=i;
                i=10;
            }
        }
        if (flag >-1) {
            dun_msg(dusrnum,REMAR,pitemptr[dunwho->dunarm].pitnam);
            prf_msg(REMARA,dunwho->dunname,SEX,pitemptr[dunwho->dunarm].pitnam);
            dun_outdun(PLYROOM,dusrnum,-1,0);
            dunwho->dunaptr.totwt=dunwho->dunaptr.totwt+pitemptr[dunwho->dunarm].wieght;
            dunwho->dunite[flag]=dunwho->dunarm;
            dunwho->dunist[flag]=dunwho->dunast;
            dunwho->dunarm=-1;
            dunwho->dunast=-1;
        }
        else dun_msg(dusrnum,TOENT);
    }
    else dun_msg(dusrnum,NOTARM);
}

void
dun_sell(void)
{
    int flag,i,flag2=-1;
    long amount;
    char temp[200];

    merr=57;
    if (dmargc < 2) dun_hlp();
    else {
        if (sameas(dmargv[1],"store")) {
            if (dmargc < 3) dun_hlp();
            else {
                setbtv(psalebb);
                if (qeqbtv(PLYROOM,0)) {
                    gcrbtv(&psaleptr,0);
                    if (sameas(psaleptr.namind,dunwho->dunname)) {
                        if (atol(dmargv[2]) < 0L) {
                            prf("Mutant Players have been known to explode by doing that!\r");
                            dun_outply(dusrnum);
                            return;
                        }
                        else if (strlen(dmargv[2]) > 8) {
                            prf("A little expensive,don't you think?\r");
                            dun_outply(dusrnum);
                            return;
                        }
                        psaleptr.sellval=atol(dmargv[2]);
                        dunwho->dungold=dunwho->dungold+psaleptr.cash;
                        dun_msg(dusrnum,YOUSELL,spr("%ld",psaleptr.cash));
                        psaleptr.cash=0L;
                        updbtv(&psaleptr);
                        setbtv(proombb);
                        setmem(proomptr.sign,50,0);
                        mjfmt(proomptr.sign,sizeof(proomptr.sign),"FOR SALE BY OWNER $ %ld",psaleptr.sellval);
                        proomptr.trade=2;
                        updcas();
                    }
                    else dun_msg(dusrnum,NOTYERS);
                }
                else dun_msg(dusrnum,NOTYERS);
            }
        }
        else {
            if (proomptr.trade != 1) {
                dun_msg(dusrnum,NOTRADE);
            }
            else {
                flag=dun_ihand(dmargv[1],2);
                if (flag >-1) {
                    setbtv(psalebb);
                    if (qeqbtv(PLYROOM,0)) {
                        gcrbtv(&psaleptr,0);
                        //flag2=-1;
                        for (i=0; i<20; i++) {
                            if (psaleptr.itsale[i] ==-1) {
                                flag2=i;
                                i=20;
                            }
                        }
                    }
                    if (flag2 >-1) {
                        amount=dun_worth(dunwho->dunist[flag],dunwho->dunite[flag]);
                        amount=amount+((amount * dun_mark(0))/100);
                        if (amount < 1) dun_msg(dusrnum,DONTWANT);
                        else if (amount > psaleptr.cash) dun_msg(dusrnum,CANTAFF);
                        else {
                            dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[flag]].wieght;
                            dun_msg(dusrnum,SOLD,pitemptr[dunwho->dunite[flag]].pitnam,spr("%ld",amount));
                            dunwho->dungold=dunwho->dungold+amount;
                            psaleptr.itsale[flag2]=dunwho->dunite[flag];
                            psaleptr.itstat[flag2]=dunwho->dunist[flag];
                            if (!sameas(psaleptr.namind,"Village Shop")) {
                                psaleptr.cash=psaleptr.cash-amount;
                            }
                            updbtv(&psaleptr);
                            dunwho->dunite[flag]=-1;
                            dunwho->dunist[flag]=-1;
                            setmem(temp,200,0);
                            mjfmt(temp,sizeof(temp),"%s sold one of your stores a %s for $ %ld!",
                            dunwho->dunname,pitemptr[psaleptr.itsale[flag2]].pitnam,amount);
                            dun_log(psaleptr.namind,temp,-10);
                        }
                    }
                    else dun_msg(dusrnum,OVS);
                }
                else dun_msg(dusrnum,NOTCAR,dmargv[1]);
            }
        }
    }
}

void
dun_appr(void)      /* appraise an item */
{
    int flag;
    long amount;
    merr=58;
    if (dmargc < 2) dun_hlp();
    else {
        if (proomptr.maint == 1) {
            dun_cost();
        }
        else {
            if (proomptr.trade != 1) {
                dun_msg(dusrnum,NOTRADE);
            }
            else {
                flag=dun_ihand(dmargv[1],2);
                if (flag >-1) {
                    amount=dun_worth(dunwho->dunist[flag],dunwho->dunite[flag]);
                    amount=amount+((amount * dun_mark(0))/100);
                    if (amount < 1) {
                        dun_msg(dusrnum,WONOT);
                    }
                    else {
                        dun_msg(dusrnum,APPR,pitemptr[dunwho->dunite[flag]].pitnam,spr("%ld",amount));
                    }
                }
                else dun_msg(dusrnum,NOTCAR,dmargv[1]);
            }
        }
    }
}

void
dun_cost(void)     /* how much will an item cost to fix */
{
    int flag;
    long cost;
    merr=59;
    if (dmargc < 2) dun_hlp();
    else {
        if (proomptr.maint > 0) {
            flag=dun_ihand(margv[1],2);
            if (flag >-1) {
                if (dunwho->dunist[flag] > 0) {
                    cost=(pitemptr[dunwho->dunite[flag]].pdsta-dunwho->dunist[flag]) * pitemptr[dunwho->dunite[flag]].fixval;
                    if (cost < 1) {
                        dun_msg(dusrnum,NOCOST,pitemptr[dunwho->dunite[flag]].pitnam);
                    }
                    else {
                        dun_msg(dusrnum,COSTS,spr("%ld",cost));
                    }
                }
                else dun_msg(dusrnum,CANTFIX);
            }
            else dun_msg(dusrnum,NOTCAR,dmargv[1]);
        }
        else dun_msg(dusrnum,NOTRADE);
    }
}

void
dun_fix(void)    /* fix an item */
{
    int flag;
    long cost;
    merr=60;
    if (dmargc < 2) dun_hlp();
    else {
        if (proomptr.maint > 0) {
            flag=dun_ihand(dmargv[1],2);
            if (flag >-1) {
                if (dunwho->dunist[flag] > 0) {
                    cost=(pitemptr[dunwho->dunite[flag]].pdsta-dunwho->dunist[flag]) * pitemptr[dunwho->dunite[flag]].fixval;
                    if (cost <=dunwho->dungold) {
                        if (cost <=0) dun_msg(dusrnum,NOCOST,pitemptr[dunwho->dunite[flag]].pitnam);
                        else {
                            dun_msg(dusrnum,FIXED,spr("%ld",cost),pitemptr[dunwho->dunite[flag]].pitnam);
                            dunwho->dungold=dunwho->dungold-cost;
                            dunwho->dunist[flag]=pitemptr[dunwho->dunite[flag]].pdsta;
                        }
                    }
                    else {
                        dun_msg(dusrnum,NOGOLD,spr("%ld",cost));
                    }
                }
                else dun_msg(dusrnum,CANTFIX);
            }
            else dun_msg(dusrnum,NOTCAR,dmargv[1]);
        }
        else dun_msg(dusrnum,NOTRADE);
    }
}

void
dun_buy(void)  
{
    int flag,which,hand,flag2,ctr,i;
    char postit[100];
    char temp[200];
    long amount;
    merr=61;
    flag2=0;
    if (dmargc > 1) {
        if (sameas(dmargv[1],"credits")) {
            buycreds();
            flag2=1;
        }
        else if (sameas(dmargv[1],"ions")) {
            buyions();
            flag2=1;
        }
        else if (sameas(dmargv[1],"store")) {
            flag2=1;
            if (proomptr.trade == 2) {
                dun_mark(0);
                if (dunwho->dungold >=psaleptr.sellval) {
                    dunwho->dungold=dunwho->dungold-psaleptr.sellval;
                    if (!sameas(psaleptr.namind,"FOR SALE")) {
                        setmem(temp,200,0);
                        mjfmt(temp,sizeof(temp),"%s has purchased one of your stores!",dunwho->dunname);
                        dun_log(psaleptr.namind,temp,0);
                        mjcpy(postit,sizeof(postit),"POST",100);
                        dun_log(psaleptr.namind,postit,psaleptr.sellval);
                        setbtv(psalebb);
                    }
                    mjcpy(psaleptr.namind,sizeof(psaleptr.namind),dunwho->dunname,NAMSIZ);
                    updbtv(&psaleptr);
                    proomptr.trade=1;
                    setmem(proomptr.sign,50,0);
                    stlcat(proomptr.sign,"STORE OWNED BY ",sizeof(proomptr.sign));
                    stlcat(proomptr.sign,dunwho->dunname,sizeof(proomptr.sign));
                    updcas();
                    dun_msg(dusrnum,BUYSTR);
                }
                else dun_msg(dusrnum,NOGOLD2,spr("%ld",psaleptr.sellval));
            }
            else dun_msg(dusrnum,NOSALE);
        }
    }
    if (flag2 == 0) {
        if (proomptr.trade == 1) {
            setbtv(psalebb);
            qeqbtv(PLYROOM,0);
            gcrbtv(&psaleptr,0);
            if (dmargc > 1) {
                which=atoi(dmargv[1]);
                if (which > 0 && which < 21) {
                    which--;
                    if (psaleptr.itsale[which] >-1) {
                        amount=getamount(psaleptr.itstat[which],psaleptr.itsale[which]);
                        if (dunwho->dungold >=amount) {
                            hand=-1;
                            for (i=0; i<6; i++) {
                                if (dunwho->dunite[i] ==-1) {
                                    hand=i;
                                    i=6;
                                }
                            }
                            if (hand >-1) {
                                dunwho->dunite[hand]=psaleptr.itsale[which];
                                dunwho->dunist[hand]=psaleptr.itstat[which];
                                dunwho->dunaptr.totwt+=pitemptr[dunwho->dunite[hand]].wieght;
                                psaleptr.itsale[which]=-1;
                                psaleptr.itstat[which]=-1;
                                psaleptr.cash=psaleptr.cash+amount;
                                updbtv(&psaleptr);
                                dun_msg(dusrnum,SOLDIT,spr("%ld",amount),pitemptr[dunwho->dunite[hand]].pitnam);
                                dunwho->dungold=dunwho->dungold-amount;
                                setmem(temp,200,0);
                                mjfmt(temp,sizeof(temp),"%s purchased a %s for $ %ld!",dunwho->dunname,pitemptr[dunwho->dunite[hand]].pitnam,amount);
                                dun_log(psaleptr.namind,temp,-10);
                                // mod 05/01/93
                                if (pitemptr[dunwho->dunite[hand]].wieght > (MAXSTR * 2) 
                                && dusrnum < monstart && dunwho->dunstr < 60) {
                                    prf("It's too heavy to carry!\r");
                                    dun_outply(dusrnum);
                                    mjcpy(dmargv[0],sizeof(dmargv[0]),"drop",10);
                                    mjcpy(dmargv[1],sizeof(dmargv[1]),pitemptr[dunwho->dunite[hand]].pitnam,20);
                                    dmargc=2;
                                    dun_drop();
                                }
                            }
                            else {
                                dun_msg(dusrnum,NOROOM);
                            }
                        }
                        else {
                            dun_msg(dusrnum,NOGOLD,spr("%ld",amount));
                        }
                    }
                    else {
                        dun_msg(dusrnum,NOTSELL);
                    }
                }
                else {
                    dun_msg(dusrnum,NOTSELL);
                }
            }
            else {
                flag=0;
                ctr=0;
                for (i=0; i<20; i++) {
                    if (psaleptr.itsale[i] >-1) {
                        amount=getamount(psaleptr.itstat[i],psaleptr.itsale[i]);
                        if (flag == 0) {
                            dun_msg(dusrnum,FORSALE);
                        }
                        prf("%2d. %-20s $ %-10s",i+1,pitemptr[psaleptr.itsale[i]].pitnam,spr("%ld",amount));
                        flag=1;
                        ctr++;
                        if (ctr > 1) {
                            prf("\r");
                            ctr=0;
                        }
                    }
                }
                if (flag == 0) {
                    dun_msg(dusrnum,NOSTOCK);
                }
                else {
                    prf("\r");
                    dun_outply(dusrnum);
                }
            }
        }
        else {
            if (proomptr.trade == 2) {
                dun_hlp();
            }
            else {
                dun_msg(dusrnum,NOTRADE);
            }
        }
    }
}

void
dun_repo(void)   /* report on a store */
{
    int flag,i;
    merr=62;
    setbtv(psalebb);
    flag=0;
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            setmbk(dunmb);
            prfmsg(REPORT,spr("%ld",psaleptr.markup),spr("%ld",psaleptr.markdown),spr("%ld",psaleptr.cash),spr("%ld",psaleptr.taxrate));
            prfmsg(REPORT2,spr("%ld",psaleptr.security),spr("%ld",psaleptr.taxrate * 50));
            dun_outply(dusrnum);
        }
        else flag=1;
    }
    else flag=1;
    if (flag == 1) {
        if (proomptr.trade == 2) {
            setbtv(psalebb);
            if (qeqbtv(PLYROOM,0)) {
                gcrbtv(&psaleptr,0);
                dun_msg(dusrnum,ASSESS,spr("%ld",psaleptr.sellval),spr("%ld",psaleptr.taxrate * 50),spr("%ld",psaleptr.taxrate));
                if (!sameas(psaleptr.namind,"FOR SALE")) prf("Owned By       : %s\r",psaleptr.namind);
                else prf("Owned By       : VILLAGE\r");
                dun_outply(dusrnum);
                flag=0;
                for (i=0; i<20; i++) {
                    if (psaleptr.itsale[i] >-1) {
                        if (flag == 0) prf_msg(WSALE);
                        prf("%d. %s\r",i+1,pitemptr[psaleptr.itsale[i]].pitnam);
                        flag=1;
                    }
                }
                if (flag == 1) dun_outply(dusrnum);
            }
            else dun_msg(dusrnum,NOSALE2);
        }
        else dun_msg(dusrnum,NOSALE2);
    }
}

void
dun_stok(void)   /* stock a store with items */
{
    int flag,i,memb;
    merr=63;
    if (dmargc < 2) dun_hlp();
    else {
        setbtv(psalebb);
        if (qeqbtv(PLYROOM,0)) {
            gcrbtv(&psaleptr,0);
            if (sameas(psaleptr.namind,dunwho->dunname)) {
                flag=dun_ihand(dmargv[1],2);
                if (flag >-1) {
                    memb=-1;
                    for (i=0; i<20; i++) {
                        if (psaleptr.itsale[i] ==-1) {
                            memb=i;
                            i=20;
                        }
                    }
                    if (memb >-1) {
                        psaleptr.itsale[memb]=dunwho->dunite[flag];
                        psaleptr.itstat[memb]=dunwho->dunist[flag];
                        dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[flag]].wieght;
                        dun_msg(dusrnum,INST,pitemptr[dunwho->dunite[flag]].pitnam);
                        updbtv(&psaleptr);
                        dunwho->dunite[flag]=-1;
                        dunwho->dunist[flag]=-1;
                    }
                    else dun_msg(dusrnum,NOMR);
                }
                else dun_msg(dusrnum,NOTCAR,dmargv[1]);
            }
            else dun_msg(dusrnum,NOTYERS);
        }
        else dun_msg(dusrnum,NOTRADE);
    }
}

void
dun_unst(void)  /* unstock an item from the store */
{
    int i,ctr,flag;
    merr=64;
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            if (dmargc < 2) {
                ctr=0;
                flag=0;
                prf("Stock Report\r------------\r");
                for (i=0; i<20; i++) {
                    if (psaleptr.itsale[i] >-1) {
                        prf("%2d. %-20s",i+1,pitemptr[psaleptr.itsale[i]].pitnam);
                        flag=1;
                        ctr++;
                        if (ctr > 2) {
                            prf("\r");
                            ctr=0;
                        }
                    }
                }
                if (flag == 0) prf("No inventory.");
                prf("\r\r");
                dun_hlp();
            }
            else {
                ctr=atoi(dmargv[1]);
                if (ctr > 0 && ctr < 21) {
                    ctr--;
                    if (psaleptr.itsale[ctr] >-1) {
                        flag=-1;
                        for (i=0; i<10; i++) {
                            if (dunwho->dunite[i] ==-1) {
                                flag=i;
                                i=10;
                            }
                        }
                        if (flag >-1) {
                            dunwho->dunite[flag]=psaleptr.itsale[ctr];
                            dunwho->dunist[flag]=psaleptr.itstat[ctr];
                            dunwho->dunaptr.totwt+=pitemptr[dunwho->dunite[flag]].wieght;
                            psaleptr.itsale[ctr]=-1;
                            psaleptr.itstat[ctr]=-1;
                            updbtv(&psaleptr);
                            dun_msg(dusrnum,GRABI,pitemptr[dunwho->dunite[flag]].pitnam);
                        }
                        else dun_msg(dusrnum,TOEN5);
                    }
                    else dun_msg(dusrnum,NOTIS,dmargv[1]);
                }
                else dun_hlp();
            }
        }
        else dun_msg(dusrnum,NOTYERS);
    }
    else dun_msg(dusrnum,NOTRADE);
}

void
dun_mrku(void) /* change markup */
{
    long newval;
    merr=65;
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            if (dmargc < 1) dun_hlp();
            else {
                newval=atol(dmargv[1]);
                if (newval <-3000 || newval > 3000) dun_msg(dusrnum,UNRE);
                else {
                    psaleptr.markup=newval;
                    dun_msg(dusrnum,NMR,spr("%ld",psaleptr.markup));
                    updbtv(&psaleptr);
                }
            }
        }
        else dun_msg(dusrnum,NOTYERS);
    }
    else dun_msg(dusrnum,NOTYERS);
}

void
dun_mrkd(void) /* change markdown */
{
    long newval;
    merr=66;
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            if (dmargc < 1) dun_hlp();
            else {
                newval=atol(dmargv[1]);
                if (newval <-3000 || newval > 3000) dun_msg(dusrnum,UNRE);
                else {
                    psaleptr.markdown=newval;
                    dun_msg(dusrnum,NDR,spr("%ld",psaleptr.markdown));
                    updbtv(&psaleptr);
                }
            }
        }
        else dun_msg(dusrnum,NOTYERS);
    }
    else dun_msg(dusrnum,NOTYERS);
}

void
dun_with(void)  /* withdrawl money from store */
{
    long temp;
    merr=67;
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            if (dmargc < 1) dun_hlp();
            else {
                temp=atol(dmargv[1]);
                if (temp < 0) temp=0;
                if (temp <=psaleptr.cash) {
                    psaleptr.cash=psaleptr.cash-temp;
                    updbtv(&psaleptr);
                    dunwho->dungold=dunwho->dungold+temp;
                    dun_msg(dusrnum,WITHH,spr("%ld",temp));
                }
                else dun_msg(dusrnum,NOTEN);
            }
        }
        else dun_msg(dusrnum,NOTYERS);
    }
    else dun_msg(dusrnum,NOTYERS);
}

void
dun_depo(void)   /* deposit ribblets into store */
{
    long temp;
    merr=68;
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            if (dmargc < 1) dun_hlp();
            else {
                temp=atol(dmargv[1]);
                if (temp < 0) temp=0;
                if (temp <=dunwho->dungold) {
                    dunwho->dungold=dunwho->dungold-temp;
                    psaleptr.cash=psaleptr.cash+temp;
                    updbtv(&psaleptr);
                    dun_msg(dusrnum,DEPH,spr("%ld",temp));
                }
                else dun_msg(dusrnum,TOMUCH);
            }
        }
        else dun_msg(dusrnum,NOTYERS);
    }
    else dun_msg(dusrnum,NOTYERS);
}

void 
dun_bury(void)
{
    int ii;
    char temp[30];
    merr=69;
    if (margc < 2) {
        dun_msg(usrnum,BURYHLP2);
        dun_msg(usrnum,CLASEL);
    }
    else {
        if (atoi(margv[1]) < 1 || atoi(margv[1]) > MAXCLASS) {
            dun_msg(usrnum,RNGCLAS);
            dun_msg(usrnum,CLASEL);
        }
        else {
            ii=0;
            setbtv(pplybb);
            mjcpy(temp,sizeof(temp),uacoff(usrnum)->userid,30);
            if (qeqbtv(temp,0)) {
                do {
                    gcrbtv(&dunglb,0);
                    if (dunglb.duncla == (atoi(margv[1])-1)) ii=1;
                    else if (aqnbtv(&dunglb) == 0) ii=1;
                } while (ii == 0);
            }
            else {
                catastro("PLAYER NOT FOUND-DUN_ERROR: 2402");
            }
            dun_resply(atoi(margv[1])-1);
            updbtv(&dunglb);
            dun_msg(usrnum,BRNC,classptr[atoi(margv[1])-1].clanam);
        }
    }
}


void
dun_talk(void)   /* player talk routine */
{
    int i;
    merr=70;
    if (dmargc > 1) {
        prf("%s %ss: ",dunwho->dunname,dmargv[0]);
        for (i=1; i<dmargc; i++) {
            prf("%s ",dmargv[i]);
        }
        prf("\r");
        dun_outdun(PLYROOM,dusrnum,-1,8);
        prf("Understood!\r");
        dun_outply(dusrnum);
    }
    else dun_hlp();
}

void
dun_ress(void)  
{
    // ressurect a player
    int i,ii,flag,flag2;
    long rescost;
    merr=71;
    if (dusrnum > nterms-1) {
        return;
    }
    flag=0;
    if (dmargc > 1) {
        if (atoi(dmargv[1]) < 1 || atoi(dmargv[1]) > MAXCLASS) {
            flag=1;
        }
    }
    if (dmargc < 2) {
        flag=1;
    }
    if (flag == 1) {
        setbtv(pplybb);
        i=0;
        flag2=0;
        if (qeqbtv(dunwho->dunname,0)) {
            ii=0;
            do {
                i++;
                gcrbtv(&dunglb,0);
                if (sameas(dunwho->dunname,dunglb.dunname)) {
                    if (dunglb.dundead >-1) {
                        prf("%d. %s (READY FOR RESSURECTION)\r",i,classptr[i-1].clanam);
                        flag2=1;
                    }
                }
                else {
                    ii=1;
                }
                if (aqnbtv(&dunglb) == 0) ii=1;
            } while (ii == 0);
            if (flag2 == 0) prf_msg(NCD);
            dun_outply(dusrnum);
        }
        else {
            catastro("PLAYER NOT FOUND-DUN_ERROR: 2334");
        }
    }
    else {
        i=atoi(dmargv[1])-1;
        ii=0;
        setbtv(pplybb);
        if (qeqbtv(dunwho->dunname,0)) {
            do {
                gcrbtv(&dunglb,0);
                if (dunglb.duncla == i) ii=1;
                else if (aqnbtv(&dunglb) == 0) ii=1;
            } while (ii == 0);
        }
        else {
            catastro("PLAYER NOT FOUND-DUN_ERROR: 2348");
        }
        // mod: EGF 04.01.93
        if (dunglb.dundead >-1) {
            rescost=classptr[dunglb.duncla].resscharge;
            rescost=rescost * dunglb.dunlev;
            if (dunwho->dungold < rescost) {
                dun_msg(dusrnum,RESNOCAS,spr("%ld",rescost));
            }
            else {
                dunwho->dungold=dunwho->dungold-rescost;
                dunglb.dundead=-1;
                dunglb.dunhp=dunglb.maxhp;
                dunglb.spcomp=10000;
                updbtv(&dunglb);
                dun_msg(dusrnum,SRE,classptr[i].clanam);
            }
        }
        else dun_msg(dusrnum,CND);
    }
}

void
dun_open(void)  /* open a door */
{
    int dir,dir2;
    merr=72;
    if (dmargc < 2) dun_hlp();
    else {
        dir=dun_getdir(dmargv[1]);
        dir2=1;
        if (dir == 1 || dir == 3) dir2=-1;
        if (dir >-1) {
            if (proomptr.prmdir[dir] == 11) {
                prf_msg(PODR,dunwho->dunname,gendir[dir]);
                dun_outdun(PLYROOM,dusrnum,-1,0);
                dun_msg(dusrnum,PLDO,gendir[dir]);
                proomptr.prmdir[dir]=10;
                updcas();
                dun_load(PLYNDIR);
                prf_msg(PLDO2,gendir[dir+dir2]);
                dun_outdun(PLYNDIR,dusrnum,-1 ,0);
                proomptr.prmdir[dir+dir2]=10;
                updcas();
            }
            else if (proomptr.prmdir[dir] == 10) dun_msg(dusrnum,DOALO);
            else if (proomptr.prmdir[dir] > 11 && proomptr.prmdir[dir] < 20) dun_msg(dusrnum,DOLOC);
            else dun_msg(dusrnum,NODR);
        }
        else dun_hlp();
    }
}

void
dun_clos(void)  /* close a door */
{
    int dir,dir2;
    merr=73;
    if (dmargc < 2) dun_hlp();
    else {
        dir=dun_getdir(dmargv[1]);
        dir2=1;
        if (dir == 1 || dir == 3) dir2=-1;
        if (dir >-1) {
            if (proomptr.prmdir[dir] == 10) {
                prf_msg(CLDR,dunwho->dunname,gendir[dir]);
                dun_outdun(PLYROOM,dusrnum,-1,0);
                dun_msg(dusrnum,YCLDR,gendir[dir]);
                proomptr.prmdir[dir]=11;
                updcas();
                dun_load(PLYNDIR);
                prf_msg(DOORCL,gendir[dir+dir2]);
                dun_outdun(PLYNDIR,dusrnum,-1,0);
                proomptr.prmdir[dir+dir2]=11;
                updcas();
            }
            else if (proomptr.prmdir[dir] > 10) dun_msg(dusrnum,DRAC);
            else dun_msg(dusrnum,NODR);
        }
        else dun_hlp();
    }
}

void
dun_lock(void)   /* lock a door */
{
    int dir,dir2,ihand;
    merr=74;
    if (dmargc < 3) dun_hlp();
    else {
        dir=dun_getdir(dmargv[1]);
        if (dir >-1) {
            dir2=1;
            if (dir == 1 || dir == 3) dir2=-1;
            ihand=dun_ihand(dmargv[2],3);
            if (ihand ==-1) dun_msg(dusrnum,NOTCAR,dmargv[2]);
            else {
                if (pitemptr[dunwho->dunite[ihand]].pitty == KEY) {
                    if (proomptr.prmdir[dir] == 11) {
                        proomptr.prmdir[dir]=1+dunwho->dunist[ihand];
                        dun_msg(dusrnum,YLODR,gendir[dir]);
                        prf_msg(HLODR,dunwho->dunname,gendir[dir]);
                        dun_outdun(PLYROOM,dusrnum,-1,0);
                        updcas();
                        dun_load(PLYNDIR);
                        proomptr.prmdir[dir+dir2]=1+dunwho->dunist[ihand];
                        prf_msg(CLSND,gendir[dir+dir2]);
                        dun_outdun(PLYNDIR,dusrnum,-1,0);
                        updcas();
                    }
                    else {
                        if (proomptr.prmdir[dir] == 10) dun_msg(dusrnum,DCLFS);
                        else if (proomptr.prmdir[dir] > 11) dun_msg(dusrnum,DALK);
                        else dun_msg(dusrnum,NODR);
                    }
                }
                else dun_msg(dusrnum,NOTKEY);
            }
        }
        else dun_hlp();
    }
}

void
dun_unlo(void)  /* unlock a door */
{
    int dir,dir2,ihand;
    merr=75;
    if (dmargc < 3) dun_hlp();
    else {
        dir=dun_getdir(dmargv[1]);
        if (dir >-1) {
            ihand=dun_ihand(dmargv[2],3);
            if (ihand ==-1) dun_msg(dusrnum,NOTCAR,dmargv[2]);
            else {
                dir2=1;
                if (dir == 1 || dir == 3) dir2=-1;
                if (pitemptr[dunwho->dunite[ihand]].pitty == KEY) {
                    if (proomptr.prmdir[dir] > 11 && proomptr.prmdir[dir] < 20) {
                        if (proomptr.prmdir[dir] == dunwho->dunist[ihand]+1) {
                            proomptr.prmdir[dir]=11;
                            dun_msg(dusrnum,YUNDR,gendir[dir]);
                            prf_msg(HUNDR,dunwho->dunname,gendir[dir]);
                            dun_outdun(PLYROOM,dusrnum,-1,0);
                            updcas();
                            dun_load(PLYNDIR);
                            proomptr.prmdir[dir+dir2]=11;
                            prf_msg(CLSND,gendir[dir+dir2]);
                            dun_outdun(PLYNDIR,dusrnum,-1,0);
                            updcas();
                        }
                        else dun_msg(dusrnum,DRWUN);
                    }
                    else {
                        if (proomptr.prmdir[dir] == 10) dun_msg(dusrnum,DOALO);
                        else if (proomptr.prmdir[dir] == 11) dun_msg(dusrnum,DRAUN);
                        else dun_msg(dusrnum,NODR);
                    }
                }
                else dun_msg(dusrnum,NOTKEY);
            }
        }
        else dun_hlp();
    }
}

void
dun_conv(void)   /* convert an item */
{
    int i;
    long cnv;
    merr=76;
    if (dmargc < 2) dun_hlp();
    else {
        i=dun_ihand(dmargv[1],2);
        if (i >-1) {
            cnv=dun_howgood(dunwho->dunite[i],dunwho->dunist[i]) * 100;
            if (pitemptr[dunwho->dunite[i]].pitty == SKULL) {
                if (cnv > 15000L) cnv=15000L;
            }
            if (cnv < 1) cnv=100;
            prf_msg(VANF,pitemptr[dunwho->dunite[i]].pitnam);
            prf_msg(CONVV,pitemptr[dunwho->dunite[i]].pitnam,spr("%ld",cnv));
            dun_outply(dusrnum);
            prf_msg(FLAH,dunwho->dunname);
            dun_outdun(PLYROOM,dusrnum,-1,0);
            dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[i]].wieght;
            dunwho->dunite[i]=-1;
            dunwho->dunist[i]=-1;
            dunwho->spcomp+=cnv;
        }
        else dun_msg(dusrnum,NOTCAR,dmargv[1]);
    }
}

void
dun_sign(void)  /* paint a sign in player store */
{
    int i;
    char temp[200],nsign[50];
    merr=77;
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (sameas(psaleptr.namind,dunwho->dunname)) {
            setmem(temp,200,0);
            stlcpy(temp,"",sizeof(temp));
            for (i=1; i<dmargc; i++) {
                stlcat(temp,dmargv[i],sizeof(temp));
                stlcat(temp," ",sizeof(temp));
            }
            setmem(nsign,50,0);
            stlcat(nsign,temp,sizeof(nsign));
            setmem(proomptr.sign,50,0);
            stlcat(proomptr.sign,nsign,sizeof(proomptr.sign));
            updcas();
            dun_msg(dusrnum,WOAT);
        }
        else dun_msg(dusrnum,NOTYERS);
    }
    else dun_msg(dusrnum,NOTYERS);
}

void
dun_heal(void)  /* heal player */
{
    long cost;
    merr=80;
    if (dusrnum < monstart) {
        cost=((long)classptr[dunwho->duncla].plheal * (long)dunwho->dunlev);
    }
    else {
        cost=(long)(dunwho->dunlev/2) * 350L;
    }
    if (dunwho->spcomp < cost) {
        dun_msg(dusrnum,NITH);
    }
    else {
        if (dunwho->dunhp < dunwho->maxhp && dunwho->dunhp > 0) {
            dun_msg(dusrnum,HEAL,spr("%d",5+dunwho->dunlev));
            dunwho->dunhp+=(5+dunwho->dunlev);
            dunwho->spcomp-=cost;
            if (dunwho->dunhp > dunwho->maxhp) {
                dunwho->dunhp=dunwho->maxhp;
                prf("You're healed to the maximum!\r");
                dun_outply(dusrnum);
            }
            prf("%s's body is glowing!\r",dunwho->dunname);
            dun_outdun(PLYROOM,dusrnum,-1,0);
        }
        else dun_msg(dusrnum,NOTHAP);
    }
}

void
dun_adis(void)   /* dispell your current spell */
{
    if (dunwho->dunaptr.lespe > 0) dun_dispell();
    else dun_msg(dusrnum,NOSC);
}

void
dun_drnk(void)  /* drink a potion */
{
    int flag;
    merr=81;
    if (dmargc < 2) dun_hlp();
    else {
        flag=dun_ihand(dmargv[1],2);
        if (flag >-1) {
            if (pitemptr[dunwho->dunite[flag]].pitty == POTION) {
                dun_msg(dusrnum,DRNK);
                prf_msg(HDRNK,dunwho->dunname);
                dun_outdun(PLYROOM,dusrnum,-1,0);
                if (dunwho->dunist[flag] == 0) dunwho->dunstr++;
                else if (dunwho->dunist[flag] == 1) dunwho->dunint++;
                else if (dunwho->dunist[flag] == 2) dunwho->dunwis++;
                else if (dunwho->dunist[flag] == 3) dunwho->dundex++;
                else if (dunwho->dunist[flag] == 4) dunwho->duncon++;
                else if (dunwho->dunist[flag] == 5) dunwho->duncha++;
                else {
                    dun_msg(dusrnum,DRNKP);
                    prf_msg(HCHK,dunwho->dunname);
                    dun_outdun(PLYROOM,dusrnum,-1,0);
                    dunwho->poison=dunwho->poison+(dunwho->dunlev * 5);
                    if (dunwho->poison > 50) {
                        dunwho->poison=50;
                    }
                }
                dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[flag]].wieght;
                dunwho->dunite[flag]=-1;
                dunwho->dunist[flag]=-1;
            }
            else dun_msg(dusrnum,TODIDR,pitemptr[dunwho->dunite[flag]].pitnam);
        }
        else dun_hlp();
    }
}

void
dun_trav(void)   /* travel through time */
{
    int tm,oldz,scratch,ii;
    long cost;
    if (dmargc < 2) dun_hlp();
    else {
        if (dusrnum > nterms-1) {
            return;
        }
        tm=atoi(dmargv[1]);
        if (tm < 2000 || tm > 9900) {
            dun_msg(dusrnum,CANTTRA,spr("%d",9900));
        }
        else {
            tm=tm-2000;
            tm=(tm / 100);
            oldz=dunwho->dunzc;
            dunwho->dunxc=0;
            dunwho->dunyc=0;
            dunwho->dunzc= (SHORT)tm;
            if (oldz == dunwho->dunzc) {
                dun_msg(dusrnum,ALYR,spr("%d",(((oldz+1) * 100)+2000)/100));
            }
            else {
                if (dunwho->spcomp < 3000L) {
                    dun_msg(dusrnum,NOTENIO);
                    dunwho->dunzc= (SHORT)oldz;
                }
                else {
                    /* mod 3.00 player hashing */
                    
                    dunwho->dunzc= (SHORT)oldz;
                    remhash(dusrnum);
                    dunwho->dunzc= (SHORT)tm;
                    
                    prf_msg(HEWPORT,dunwho->dunname);
                    dun_outdun(dun_getrm(dunwho->dunxc,dunwho->dunyc,oldz),dusrnum,-1,0);
                    if (dun_load(dun_getrm(dunwho->dunxc,dunwho->dunyc,dunwho->dunzc)) == 0) {
                        // create the room if it doesnt exist
                        dun_crm(dunwho->dunxc,dunwho->dunyc,dunwho->dunzc);
                        dun_clrmap();
                    }
                    scratch=abs(oldz-dunwho->dunzc);
                    cost=3000L * (long)scratch;
                    if (cost <=dunwho->spcomp) {
                        dunwho->spcomp=dunwho->spcomp-cost;
                        prf_msg(HECPORT,dunwho->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,0);
                        dun_msg(dusrnum,TRAVY,spr("%d",(dunwho->dunzc * 100)+2000));
                        dun_clrmap();
                    }
                    else {
                        dun_msg(dusrnum,TRAVUH);
                        dunwho->spcomp=0;
                        dunwho->dunzc= (SHORT)dun_rand(12);
                        prf_msg(HECPORT,dunwho->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,0);
                        dun_clrmap();
                    }
                    
                    /* v3.00 player hashing */
                    
                    ii=newhash(dunwho->dunzc);
                    gethash(dunwho->dunzc)->x[ii]=dunwho->dunxc;
                    gethash(dunwho->dunzc)->y[ii]=dunwho->dunyc;
                    gethash(dunwho->dunzc)->who[ii]=dusrnum;
                    
                }
            }
        }
    }
}

void
dun_stea(void)   
{
    char what[100];
    PLAYER *dunoth;
    int i,flag,which,ok,damage,flag2,ctr,ctr2,stflag,donext;
    donext=0;
    ok=0;
    if (dunwho->dunhp < 1 && dusrnum < nterms) {
        prf("Hey! You're dead!\r");
        outprf(dusrnum);
        return;
    }
    if (dunwho->dunzc == 0 && dusrnum < nterms) {
        prf("Hey! This year is a 'safe-ground'. You can't steal here!\r");
        outprf(usrnum);
        return;
    }


    if (classptr[dunwho->duncla].cansteal == -1) {
        prf("This class does not have theiving abilities.\r");
        outprf(dusrnum);
        return;
    }
    if (dunwho->dunlev < classptr[dunwho->duncla].cansteal) {
        dun_msg(dusrnum,CANTSTE,spr("%d",classptr[dunwho->duncla].cansteal));
        ok=1;
        donext=1;
    }


    if (dusrnum > nterms) {
        ok=0;
        donext=0;
    }
    if (dmargc > 1 && ok == 0) {
        flag2=dun_isply(dmargv[1]);
        if (flag2 >-1) {
            donext=1;
            dunoth=getply(flag2);
            stflag=0;
            if (dunwho->dunlev > dunoth->dunlev) {
                for (ctr=0; ctr < 10; ctr++) {
                    if (dunoth->dunite[ctr] >-1) {
                        for (ctr2=0; ctr2 < 10; ctr2++) {
                            if (dunwho->dunite[ctr2] ==-1) {
                                dunwho->dunaptr.totwt+=pitemptr[dunwho->dunite[ctr]].wieght;
                                dunwho->dunite[ctr2]=dunoth->dunite[ctr];
                                dunwho->dunist[ctr2]=dunoth->dunist[ctr];
                                dunoth->dunite[ctr]=-1;
                                dunoth->dunist[ctr]=-1;
                                dunoth->dunaptr.totwt-=pitemptr[dunwho->dunite[ctr2]].wieght;
                                dun_msg(dusrnum,YOUSTEP,spr("%c",dun_aoran(pitemptr[dunwho->dunite[ctr2]].pitnam,0)),pitemptr[dunwho->dunite[ctr2]].pitnam,dunoth->dunname);
                                dun_msg(flag2,YOUMISS);
                                stflag=1;
                                ctr2=11;
                                ctr=11;
                            }
                        }
                    }
                }
            }
            if (stflag == 0) {
                dun_msg(dusrnum,CAUGHTU,dunoth->dunname);
                dun_msg(flag2,CAUGHTH,dunwho->dunname);
            }
        }
    }
    if (donext == 0) {
        if (classptr[dunwho->duncla].cansteal == -1) {
            prf("This class does not have theiving abilities.\r");
            outprf(dusrnum);
            return;
        }

        setbtv(psalebb);
        if (qeqbtv(PLYROOM,0) == 0) {
            dun_msg(dusrnum,NOTRADE);
        }
        else {
            if (sameas(psaleptr.namind,dunwho->dunname)) {
                dun_msg(dusrnum,INSANE);
            }
            else {
                ok=0;
                if (dunwho->dunlev < classptr[dunwho->duncla].cansteal) {
                    dun_msg(dusrnum,CANTSTE,spr("%d",classptr[dunwho->duncla].cansteal));
                    ok=1;
                }
                if (ok == 0) {
                    gcrbtv(&psaleptr,0);
                    if (psaleptr.security > 0) {
                        dun_msg(dusrnum,FAILSTE);
                        prf_msg(FAILSTE2,dunwho->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,0);
                        psaleptr.security=psaleptr.security-(psaleptr.security / 10);
                        if (psaleptr.security < 0) psaleptr.security=0;
                        damage=((int)(psaleptr.security/1000L));
                        if (damage < 0 || damage > 15000) damage=15000;
                        dunwho->dunhp= dunwho->dunhp- (SHORT)damage;
                        dunwho->spcomp=(dunwho->spcomp-psaleptr.security / 100);
                        prf("You suffer %d hit points of damage and ion drainage!\r",damage);
                        if (psaleptr.security < 1000) psaleptr.security=0;
                        dun_outply(dusrnum);
                        if (dunwho->spcomp < 0) dunwho->spcomp=0;
                        if (dunwho->dunhp < 1) dunwho->dunhp=0;
                        if (!sameas(psaleptr.namind,"Village Shop\0")) updbtv(&psaleptr);
                        if (dusrnum > monstart-1) {
                            prf_msg(DISFLA,dunwho->dunname,getply(dunwho->dunaptr.pcomba)->dunname,dunwho->dunname);
                            dun_outdun(PLYROOM,-1,-1,4);
                            mons2egg(dusrnum);
                        }
                    }
                    else {
                        if (dmargc == 1) {
                            if (psaleptr.cash < 1) {
                                dun_msg(dusrnum,NOCASH);
                            }
                            else {
                                dun_msg(dusrnum,YOUSTEA,spr("%ld",psaleptr.cash));
                                dunwho->dungold=dunwho->dungold+psaleptr.cash;
                                psaleptr.cash=0;
                                updbtv(&psaleptr);
                                setmem(what,100,0);
                                stlcpy(what,dunwho->dunname,sizeof(what));
                                stlcat(what," has stolen cash from one of your stores!",sizeof(what));
                                dun_log(psaleptr.namind,what,0);
                            }
                        }
                        else {
                            flag=-1;
                            for (i=0; i<10; i++) {
                                if (dunwho->dunite[i] ==-1) {
                                    flag=i;
                                    i=10;
                                }
                            }
                            if (flag ==-1) dun_msg(dusrnum,TOOMUCH);
                            else {
                                which=atoi(dmargv[1]);
                                if (which > 0 && which < 21) {
                                    which--;
                                    if (psaleptr.itsale[which] ==-1) {
                                        dun_msg(dusrnum,TYPBUY);
                                    }
                                    else {
                                        dun_msg(dusrnum,YOUSTOLE,pitemptr[psaleptr.itsale[which]].pitnam);
                                        dunwho->dunite[flag]=psaleptr.itsale[which];
                                        dunwho->dunist[flag]=psaleptr.itstat[which];
                                        dunwho->dunaptr.totwt+=pitemptr[dunwho->dunite[flag]].wieght;
                                        psaleptr.itsale[which]=-1;
                                        psaleptr.itstat[which]=-1;
                                        updbtv(&psaleptr);
                                        setmem(what,100,0);
                                        stlcpy(what,dunwho->dunname,sizeof(what));
                                        stlcat(what," has stolen an item from one of your stores!",sizeof(what));
                                        dun_log(psaleptr.namind,what,0);
                                    }
                                }
                                else dun_msg(dusrnum,TYPBUY);
                            }
                        }
                    }
                }
            }
        }
    }
}

void
dun_telp(void)                   /* send a telepathic message */
{
    int i;
    char what[255];
    if (dmargc < 2) dun_hlp();
    else {
        if (dunwho->spcomp > 100) {
            dunwho->spcomp-=100;
            setmem(what,255,0);
            stlcpy(what,dunwho->dunname,sizeof(what));
            stlcat(what,": ",sizeof(what));
            for (i=1; i<dmargc; i++) {
                stlcat(what,dmargv[i],sizeof(what));
                stlcat(what," ",sizeof(what));
            }
            dun_telm(what);
            prf("You telepathically send the message.\r");
            dun_outply(dusrnum);
        }
        else dun_msg(dusrnum,NOIG);
    }
}

void
dun_secr(void)    /* transfer ions to security system */
{
    long trans;
    if (dmargc < 2) dun_hlp();
    else {
        trans=atol(dmargv[1]);
        if (trans > dunwho->spcomp) dun_msg(dusrnum,NOTEIO);
        else if (trans < 100000L) {
            dun_msg(dusrnum,MINION);
        }
        else {
            setbtv(psalebb);
            if (qeqbtv(PLYROOM,0)) {
                gcrbtv(&psaleptr,0);
                if (!sameas(psaleptr.namind,uacoff(usrnum)->userid)) {
                    prf("Hey! You don't own this store!\r");
                    outprf(dusrnum);
                    return;
                }
                if (trans >=0) {
                    psaleptr.security+=trans;
                    dunwho->spcomp=dunwho->spcomp-trans;
                    updbtv(&psaleptr);
                    dun_msg(dusrnum,TROK,spr("%ld",trans));
                }
                else {
                    dunwho->spcomp+=trans;
                    if (dunwho->spcomp < 0) dunwho->spcomp=0;
                    dun_msg(dusrnum,CRAZY);
                    dunwho->dunhp-=12;
                    if (dunwho->dunhp < 0) {
                        dunwho->dunhp=0;
                        dun_msg(dusrnum,YOUDEAD);
                        fade2blk(dusrnum);
                    }
                }
            }
            else dun_msg(dusrnum,NOTYET);
        }
    }
}

void
dun_unsec(void)    /* transfer ions to security system */
{
    long trans;
    if (dmargc < 2) dun_hlp();
    else {
        trans=atol(dmargv[1]);
        if (trans < 100000L) {
            dun_msg(dusrnum,MINION);
        }
        else {
            setbtv(psalebb);
            if (qeqbtv(PLYROOM,0)) {
                gcrbtv(&psaleptr,0);
                if (!sameas(psaleptr.namind,uacoff(usrnum)->userid)) {
                    prf("Hey! You don't own this store!\r");
                    outprf(dusrnum);
                    return;
                }
                if (trans >=0) {
                    if (trans < 30000L) {
                        prf("You can't remove less then 30,000 ions!\rStrange things might happen!\r");
                        if (dusrnum < nterms && dusrnum > -1) {
                            outprf(dusrnum);
                            clrprf();
                            return;
                        }
                    }
                    if (trans <=psaleptr.security) {
                        psaleptr.security-=trans;
                        dunwho->spcomp=dunwho->spcomp+trans;
                        dunwho->spcomp-=30000L;
                        updbtv(&psaleptr);
                        dun_msg(dusrnum,TROK2,spr("%ld",trans));
                    }
                    else {
                        dun_msg(dusrnum,ONION,spr("%ld",psaleptr.security));
                    }
                }
                else {
                    dunwho->spcomp+=trans;
                    if (dunwho->spcomp < 0) dunwho->spcomp=0;
                    dun_msg(dusrnum,CRAZY);
                    dunwho->dunhp-=12;
                    if (dunwho->dunhp < 0) {
                        dunwho->dunhp=0;
                        dun_msg(dusrnum,YOUDEAD);
                        fade2blk(dusrnum);
                    }
                }
            }
            else dun_msg(dusrnum,NOTYET);
        }
    }
}


void
dun_strs(void)   /* list a players stores */
{
    int x,y,z,ok,zp;
    setbtv(psalebb);
    if (qeqbtv(dunwho->dunname,1)) {
        prf("Year           Relative             Worth\r\r");
        gcrbtv(&psaleptr,1);
        ok=1;
        do {
            z=atoi(spr("%c%c",psaleptr.rmind[7],psaleptr.rmind[8]));
            z=z * 100;
            z=z+2000;
            x=atoi(spr("%c%c%c",psaleptr.rmind[0],psaleptr.rmind[1],psaleptr.rmind[2]));
            y=atoi(spr("%c%c%c",psaleptr.rmind[3],psaleptr.rmind[4],psaleptr.rmind[5]));
            zp=dunwho->dunzc * 100;
            zp=zp+2000;
            if (zp == z) {
                prf("%d A.D.    east: %-4d north: %-4d  $ %-8s\r",z,x-dunwho->dunxc,y-dunwho->dunyc,spr("%ld",psaleptr.cash));
            }
            else {
                prf("%d A.D.    NOT AVAILABLE           $ %-8s\r",z,spr("%ld",psaleptr.cash));
            }
            if (qnxbtv()) {
                gcrbtv(&psaleptr,1);
                if (!sameto(dunwho->dunname,psaleptr.namind)) ok=0;
            }
            else ok=0;
        } while (ok);
        dun_outply(dusrnum);
    }
    else {
        prf("You don't have any stores established.\r");
        dun_outply(dusrnum);
    }
}

void
dun_high(void)      /* list high scores */
{
    int ctr;
    char color_t[20];
    setbtv(dhghbb);
    if (qhibtv(1)) {
        ctr=0;
        prf("%sPLAYER                          SCORE         NET WORTH\r",CYAN);
        prf("%s=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=\r",YELLOW);
        do {
            gcrbtv(&dhghptr,1);
            // skip the reserved ML entry
            if (!sameas(dhghptr.hghnam,"ML")) {
                if (ctr == 0) stlcpy(color_t,WHITE,sizeof(color_t));
                else stlcpy(color_t,RED,sizeof(color_t));
                prf("%s%-30s   %-10s   $ %-10s\r",color_t,dhghptr.hghnam,spr("%ld",dhghptr.hghscr),spr("%ld",dhghptr.hghwrth));
                ctr++;
            }
        } while (qprbtv() && ctr < 15);
        dun_outply(dusrnum);
    }
    else dun_msg(dusrnum,NOHIGH);
}

void
dun_help(void)    /* display help files */
{
    int i,ctr,flag,ii,aa;
    char spell[30]; // changed to 30 from 20 to avoid overflow - RH
    char *cp;
    struct duncmd *duncptr;
    LEVEL *levptr;
    CLASS *claptr;
    CHAR_BUFFER(BLANKSTRING, 80, "");

    if (dmargc < 2) {
        ctr=0;
        prf("%sKeywords:\r\r",RED);
        for (i=0; i<dunsiz; i++) {
            if (dunarr[i].cmdhlp >-1) {
                prf("%s%-10s  ",YELLOW,dunarr[i].duncom);
                ctr++;
                if (ctr > 4) {
                    prf("\r");
                    ctr=0;
                }
            }
        }
        setmbk(dunmb);
        prf("%s",CYAN);
        prfmsg(ADDHELP);
        prf("%s",WHITE);
        dun_outply(dusrnum);
    }
    else {
        prf("\r");
        if (sameas(dmargv[1],"combat")) dun_msg(dusrnum,HLPCOMBT);
        else if (sameas(dmargv[1],"talking")) dun_msg(dusrnum,HLPTALK);
        else if (sameas(dmargv[1],"items")) dun_msg(dusrnum,HLPITEMS);
        else if (sameas(dmargv[1],"moving")) dun_msg(dusrnum,HLPMOVE);
        else if (sameas(dmargv[1],"strategy")) dun_msg(dusrnum,HLPSTRAT);
        if (sameas(dmargv[1],"class")) {
            if (dmargc < 3) {
                prf("\r");
                for (i=0; i<MAXCLASS; i++) {
                    prf("%d. %s\r",i+1,classptr[i].clanam);
                }
                prf("\r");
                dun_msg(dusrnum,HLPPCLA);
            }
            else {
                i=atoi(dmargv[2]);
                i--;
                if (i >-1 && i < MAXCLASS) {
                    claptr=&classptr[i];
                    levptr=&levelptr[i];
                    prf("\r%sClass Name: %s%s\r\r",YELLOW,RED,claptr->clanam);
                    prf("%sStrength:        %s%d\r",CYAN,RED,claptr->cminstr);
                    prf("%sIntellengence:   %s%d\r",CYAN,RED,claptr->cminint);
                    prf("%sWisdom:          %s%d\r",CYAN,RED,claptr->cminwis);
                    prf("%sDexterity:       %s%d\r",CYAN,RED,claptr->cmindex);
                    prf("%sConstitution:    %s%d\r",CYAN,RED,claptr->cmincon);
                    prf("%sCharisma:        %s%d\r",CYAN,RED,claptr->cmincha);
                    prf("%sIon Consumption: %s%d\r",CYAN,RED,claptr->ioncon);
                    prf("\r");
                    prf("%sLevel     Exp.   Str+ Int+ Wis+ Dex+ Con+ Cha+ HP+ Spell Gained+\r",YELLOW);
                    for (ii=0; ii<10; ii++) {
                        if (levptr->mspell[ii] < 0) {
                            cp=BLANKSTRING; // was ""
                        }
                        else {
                            cp=pspelptr[levptr->mspell[ii]].spenam;
                        }
                        prf("%s %-5d   ",RED,ii+2);
                        prf("%-7s  ",spr("%ld",levptr->reqexp[ii]));
                        prf("%-5d",levptr->strinc[ii]);
                        prf("%-5d",levptr->intinc[ii]);
                        prf("%-5d",levptr->wisinc[ii]);
                        prf("%-5d",levptr->dexinc[ii]);
                        prf("%-5d",levptr->coninc[ii]);
                        prf("%-5d",levptr->chainc[ii]);
                        prf("%-5d",levptr->mhpinc[ii]);
                        prf("%s\r",cp);
                    }
                    dun_outply(dusrnum);
                }
                else dun_msg(dusrnum,NOCLAS);
            }
        }
        else if (sameas(dmargv[1],"spell")) {
            if (dmargc == 2) {
                setmbk(dunmb);
                prf("%s",YELLOW);
                prfmsg(HLPSPELL);
                ctr=0;
                for (i=0; i<sizspell; i++) {
                    prf("%s%-18s ",CYAN,pspelptr[i].spenam);
                    ctr++;
                    if (ctr > 3) {
                        prf("\r");
                        ctr=0;
                    }
                }
                prf("\r");
                dun_outply(dusrnum);
            }
            else if (dmargc == 3) {
                flag=0;
                if (strlen(dmargv[2]) > 2) {
                    setmbk(dunmb);
                    for (i=0; i<sizspell; i++) {
                        setmem(spell,30,0);

                        // replaces the for loop to avoid potential lack of zero termination -RH
                        ii = 0;
                        while (pspelptr[i].spenam[ii] != '\0' && ii < 29) {
                            spell[ii] = (char)tolower(pspelptr[i].spenam[ii]);
                            ii++;
                        }
                        spell[ii] = '\0';

                        /*for (ii = 0; ii<(int)strlen(pspelptr[i].spenam); ii++) {
                            spell[ii]=(char)tolower(pspelptr[i].spenam[ii]);
                        }*/
                        
                        if (strncmp(dmargv[2],spell,strlen(dmargv[2])) == 0) {
                            prfmsg(pspelptr[i].hlpspell);
                            prf("\r%sCasting Cost     : %s%s Ions",CYAN,RED,spr("%ld",pspelptr[i].castcost));
                            prf("\r%sMaintenance Cost : %s%s Ions / Second\r",CYAN,RED,spr("%ld",pspelptr[i].durcost));
                            dun_outply(dusrnum);
                            flag=1;
                            i=sizspell;
                        }
                    }
                }
                if (flag == 0) dun_msg(dusrnum,NOHELP);
            }
        }
        else {
            if ((aa=pasearch(dmargv[1])) > -1) {
                duncptr=&dunarr[aa];
                hlpmsg=duncptr->cmdhlp;
                dun_hlp();
            }
            else dun_msg(dusrnum,NOHELP);
        }
    }
}

void
dun_blurb(void)   /* shut off or on blurbs */
{
    if (dunwho->dunaptr.mutflags&BLURB ? (dunwho->dunaptr.mutflags&=~BLURB) :
    (dunwho->dunaptr.mutflags|=BLURB));
    prf("Incomming Blurbs %s\r",dunwho->dunaptr.mutflags&BLURB ? "ON" : "OFF");
    dun_outply(dusrnum);
}

void
dun_deaf(void)    /* make yourself deaf or not deaf */
{
    if (dunwho->dunaptr.mutflags&DEAF ? (dunwho->dunaptr.mutflags&=~DEAF) :
    (dunwho->dunaptr.mutflags|=DEAF));
    prf("%s deaf!\r",dunwho->dunaptr.mutflags&DEAF ? "You're now " : 
    "You're no longer ");
    dun_outply(dusrnum);
}

void
dun_score(void)    /* list user score */
{
    setbtv(dhghbb);
    if (qeqbtv(dunwho->dunname,0)) {
        gcrbtv(&dhghptr,0);
        dun_msg(dusrnum,URSCR,spr("%ld",dhghptr.hghscr));
    }
    else dun_msg(dusrnum,URSCR,spr("%d",0));
}

int
buycreds(void)
{
    long amount,cost;
    char buffer[100];
    // buy credits at maintenance shops
    if (dusrnum > nterms-1) {
        return(0);
    }
    if (dmargc < 3) {
        dun_msg(dusrnum,HLPCRDS);
    }
    else {
        if (proomptr.maint > 0) {
            if (doptions.crdrte < 1L) {
                dun_msg(dusrnum,NOCREDS);
            }
            else {
                amount=atol(dmargv[2]);
                if (amount < 1L) {
                    dun_msg(dusrnum,TOLO,"Credit");
                }
                else {
                    cost=amount * doptions.crdrte;
                    if (cost < 0L || strlen(dmargv[2]) > 5) {
                        prf("The shop keeper just laughs at you.\r");
                        dun_outply(usrnum);
                        return(0);
                    }
                    if (dunwho->dungold > cost) {
                        dunwho->dungold=dunwho->dungold-cost;
                        uacoff(usrnum)->creds=uacoff(dusrnum)->creds+amount;
                        if (doptions.dspcrd == 1) {
                            mjfmt(buffer,sizeof(buffer),"MUTANTS: %s BOUGHT %ld CREDITS: MUTANTS",uacoff(dusrnum)->userid,amount);
                            shocst(buffer,buffer);
                        }
                        dun_msg(dusrnum,UBGTCR,spr("%ld",amount),"Credits");
                    }
                    else {
                        dun_msg(dusrnum,ULNEED,spr("%ld",cost));
                    }
                }
            } 
        }
        else {
            dun_msg(dusrnum,NOTRADE);
        }
    }
    return(0);
}


int
buyions(void)
{
    long amount,cost;
    // buy ions at maintenance shops
    if (dmargc < 3) {
        dun_msg(dusrnum,HLPIONS);
    }
    else {
        if (proomptr.maint > 0) {
            amount=atol(dmargv[2]);
            if (amount < 1L) {
                dun_msg(dusrnum,TOLO,"Ion");
            }
            else if (strlen(dmargv[2]) > 6) {
                prf("You can't buy that many ions at once! You'd explode!\r");
                dun_outply(dusrnum);
                return(0);
            }
            else {
                cost=amount * doptions.ionrte;
                if (cost < 0L) {
                    prf("Sorry,that would cost you a ridiculous amount!\r");
                    dun_outply(usrnum);
                    return(0);
                }
                if (dunwho->dungold > cost) {
                    dunwho->dungold=dunwho->dungold-cost;
                    dunwho->spcomp=dunwho->spcomp+amount;
                    dun_msg(dusrnum,UBGTCR,spr("%ld",amount),"Ions");
                }
                else {
                    dun_msg(dusrnum,ULNEED,spr("%ld",cost));
                }
            } 
        }
        else {
            dun_msg(dusrnum,NOTRADE);
        }
    }
    return(0);
}

void
dun_cure(void)
{
    long amount;
    // buy ions at maintenance shops
    if (proomptr.maint > 0) {
        amount=dunwho->poison*dunwho->dunlev*100L;
        if (amount == 0) {
            dun_msg(dusrnum,NOTPO);
            return;
        }
        if (dmargc == 1) {
            dun_msg(dusrnum,CURTOT,spr("%ld",amount));
            return;
        }
        else {
            if (amount > dunwho->dungold) {
                dun_msg(dusrnum,CURNE,spr("%ld",amount));
                return;
            }
            dunwho->dungold-=amount;
            dunwho->poison=0;
            dun_msg(dusrnum,CURED);
        }
    }
    else {
        dun_msg(dusrnum,NOTRADE);
    }
}


void
dun_scan(void)
{
    int i,who,z;
    for (z=0; z < 79; z++) {
        who=gethash(z)->ctr;
        for (i=0; i < who; i++) {
            if (gethash(z)->who[i] < 0) {
                prf("%d %d\r",i,gethash(z)->who[i]);
            }
        }
    }
    outprf(usrnum);
}


long
getamount(
int p1,
int p2)
{
    long amount;
    double test;
    amount=dun_worth(p1,p2);
    amount=amount+(((amount*dun_mark(1))/100L)*2L);
    test=(double)dun_worth(p1,p2);
    test=test+(((test*(float)dun_mark(1))/100.0)*2.0);
    if (test > 50000000.0) {
        amount=50000000L;
    }
    if (amount < 0L) {
        amount=0L;
    }
    return(amount);
}
