/*****************************************************************************
 * MJWMUTSP.C - Mutants! v4.00: spells                                       *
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
dun_memo(void)    /* memorize a spell */
{
    int pflag,cost;
    if (dmargc < 2) dun_hlp();
    else {
        pflag=dun_ispel(dmargv[1]);
        if (pflag ==-1) {
            dun_msg(dusrnum,NOSPE);
        }
        else {
            if (dunwho->dunspe[pflag] != dunwho->dunaptr.dunrsp) {
                dun_dispell();
                dunwho->dunaptr.dunrsp=dunwho->dunspe[pflag];
                cost=pspelptr[dunwho->dunspe[pflag]].spemem-dunwho->dunint;
                if (cost < 0) cost=0;
                dunwho->dunaptr.dunmsp=cost;
                if (dunwho->dunaptr.dunmsp == 0) {
                    prf_msg(FINMEM,pspelptr[dunwho->dunaptr.dunrsp].spenam);
                }
                else {
                    prf_msg(BEGMEM,pspelptr[dunwho->dunaptr.dunrsp].spenam);
                }
            }
            else {
                prf_msg(ALRMEM);
            }
            dun_outply(dusrnum);
        }
    }
}

void
dun_cast(void)  /* main casting routine */
{
    int ctr,flag;
    struct pspelrec *dspell;
    dspell=&pspelptr[dunwho->dunaptr.dunrsp];
    if (dmargc < dspell->hwords) {
        dun_hlp();
    }
    else if (dunwho->dunaptr.dunrsp ==-1) {
        dun_msg(dusrnum,NOTMEM);
    }
    else if (dunwho->dunaptr.dunmsp > 0) {
        dun_msg(dusrnum,STIMEM);
    }
    else {
        dun_load(PLYROOM);
        if (dun_dark(0) == 0) {
            prf_msg(WAVES,dunwho->dunname,SEX);
            dun_outdun(PLYROOM,dusrnum,-1,0);
        }
        else {
            prf_msg(HRMUM);
            dun_outdun(PLYROOM,dusrnum,-1,0);
        }
        if (dunwho->spcomp > 0) {
            dunwho->spcomp=dunwho->spcomp-dspell->castcost;
            if (dunwho->spcomp < 1) {
                dunwho->spcomp=dunwho->spcomp+dspell->castcost;
                dun_msg(dusrnum,SPEOUT);
            }
            else {
                if (dspell->speitem ==-1) {
                    if (dunwho->dunaptr.lespe > 0) {
                        dun_dispell();
                    }
                    if (dspell->durcost > 0) {
                        dunwho->dunaptr.lespe=(dunwho->dunint+dunwho->dunwis);
                    }
                    (*(dspell->spout))();
                }
                else {
                    flag=0;
                    for (ctr=0; ctr < 10; ctr++) {
                        if (dunwho->dunite[ctr] == dspell->speitem) {
                            dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[ctr]].wieght;
                            dun_msg(dusrnum,ITEMDIS,pitemptr[dunwho->dunite[ctr]].pitnam);
                            prf_msg(ITEMDISP,pitemptr[dunwho->dunite[ctr]].pitnam,dunwho->dunname);
                            dun_outdun(PLYROOM,dusrnum,-1,0);
                            dunwho->dunite[ctr]=-1;
                            dunwho->dunist[ctr]=-1;
                            flag=1;
                            ctr=11;
                        }
                    }
                    if (flag == 1) {
                        if (dunwho->dunaptr.lespe > 0) {
                            dun_dispell();
                        }
                        if (dspell->durcost > 0) {
                            dunwho->dunaptr.lespe=(dunwho->dunint+dunwho->dunwis);
                        }
                        (*(dspell->spout))();
                    }
                    else dun_msg(dusrnum,UNEEDIT,spr("%c",dun_aoran(pitemptr[dspell->speitem].pitnam,0)),pitemptr[dspell->speitem].pitnam);
                }
            }
        }
        else dun_msg(dusrnum,NOINS);
    }
}

/**************************************************************************
*                          SPELLS ACTION ROUTINES                        *
**************************************************************************/

void
dun_ench(void)       /* enchantment spell */
{
    int flag1;
    long cost;
    flag1=dun_ihand(dmargv[1],2);
    if (flag1 > -1) {
        if (dunwho->dunist[flag1] > 99) {
            if (dunwho->dunist[flag1] < 200) {  /* max enchant.+100 */
                if (pitemptr[dunwho->dunite[flag1]].pitty == SWORD || pitemptr[dunwho->dunite[flag1]].pitty == ARMOR) {
                    cost=(long)(dunwho->dunist[flag1]-99) * (dun_howgood(dunwho->dunite[flag1],dunwho->dunist[flag1]) * 10);
                    cost=cost * 4;
                    if (dunwho->spcomp >=cost) {
                        dun_msg(dusrnum,ENCHANT,pitemptr[dunwho->dunite[flag1]].pitnam);
                        dunwho->dunist[flag1]++;
                        dunwho->spcomp-=cost;
                    }
                    else dun_msg(dusrnum,ECHF,spr("%ld",cost),pitemptr[dunwho->dunite[flag1]].pitnam);
                }
                else dun_msg(dusrnum,NOTHAP);
            }
            else dun_msg(dusrnum,NOTHAP);
        }
        else dun_msg(dusrnum,PURE1);
    }
    else dun_msg(dusrnum,NOTCAR,dmargv[1]);
}

void
dun_ligs(void)   /* light spell */
{
    dun_load(PLYROOM);
    if (dun_dark(0) == 1) {
        prf_msg(ORA);
        dun_outdun(PLYROOM,-1,-1,0);
    }
    else {
        dun_msg(dusrnum,CASTED);
    }
    dunwho->dunaptr.mutflags|=LIGHT;
}

void
dun_dismag(void)    /* spell of dispell magic */
{
    int i,temp,lev,ii,who;
    struct pspelrec *dspell;
    temp=dusrnum;
    lev=dunwho->dunzc;
    ii=gethash(lev)->ctr;
    for (i=0; i < ii; i++) {
        who=gethash(lev)->who[i];
        if (getply(who)->dunaptr.stt == PLAYING && who != temp) {
            dunwho=getply(who);
            if (dunwho->dunaptr.lespe > 0) {
                dunwho->dunaptr.lespe = 0;
                dusrnum = who;
                dspell=&pspelptr[dunwho->dunaptr.dunrsp];
                (*(dspell->dispel))();
            }
        }
    }
    dusrnum = temp;
    dunwho=getply(dusrnum);
    dun_load(PLYROOM);
    if (proomptr.dark > 1) {
        proomptr.dark = proomptr.dark - dunwho->dunlev;
        if (proomptr.dark < 2) {
            proomptr.dark = 0;
        }
        if (proomptr.dark == 0) {
            prf_msg(DARKLI);
            dun_outdun(PLYROOM, -1, -1, 0);
        }
        updcas();
    }
    dun_msg(dusrnum,CASTED);
}

void
dun_darks(void)   /* spell of darkness */
{
    dun_load(PLYROOM);
    if (proomptr.dark == 0) {
        proomptr.dark=(1+dunwho->dunlev);
        updcas();
        prf_msg(DARKOV);
        dun_outdun(PLYROOM,-1,-1, 0);
    }
    else dun_msg(dusrnum,NOTHAP);
}

void
dun_invi(void)  /* invisibility spell */
{
    if (!(dunwho->dunaptr.mutflags&INVIS)) {
        dunwho->dunaptr.mutflags|=INVIS;
        dun_msg(dusrnum,UFADE);
        prf_msg(HFADE,dunwho->dunname);
        dun_outdun(PLYROOM,-1,dusrnum,0);
    }
    else dun_msg(dusrnum,ALINV);
}

void
dun_ices(void)   /* spell of ice */
{
    int flag,dir2;
    flag=dun_getdir(dmargv[1]);
    if (flag >-1 && flag < 4) {
        if (proomptr.prmdir[flag] == 1) {
            if (dun_areaok(0) == 1) {
                proomptr.prmdir[flag]=2;
                updcas();
                prf_msg(WOICE,gendir[flag]);
                dun_outdun(PLYROOM,-1,-1,0);
                if (dun_load(dun_getrm(dunwho->dunxc+genx[flag],dunwho->dunyc+geny[flag],dunwho->dunzc+genz[flag])) == 1) {
                    dir2=1;
                    if (flag == 1 || flag == 3) dir2 = -1; // || flag == 5) dir2 = -1;
                    proomptr.prmdir[flag+dir2]=2;
                    updcas();
                    prf_msg(WOICE,gendir[flag+dir2]);
                    dun_outdun(dun_getrm(dunwho->dunxc+genx[flag],dunwho->dunyc+geny[flag],dunwho->dunzc+genz[flag]),-1,-1,0);
                }
            }
            else {
                dun_msg(dusrnum,CANTHER);
            }
        }
        else {
            dun_msg(dusrnum,NOTHAP);
        }
    }
    else {
        dun_msg(dusrnum,NOTHAP);
    }
}

void
dun_forc(void)   /* spell of force */
{
    int flag,dir2;
    flag=dun_getdir(dmargv[1]);
    if (flag >-1 && flag < 4) {
        if (proomptr.prmdir[flag] == 1 && dunwho->dunzc != satyr) {
            if (dun_areaok(0) == 1) {
                proomptr.prmdir[flag]=19+dunwho->dunlev;
                updcas();
                prf_msg(WALLR,gendir[flag]);
                dun_outdun(PLYROOM,-1,-1,0);
                if (dun_load(dun_getrm(dunwho->dunxc+genx[flag],dunwho->dunyc+geny[flag],dunwho->dunzc+genz[flag])) == 1) {
                    dir2=1;
                    if (flag == 1 || flag == 3) dir2 = -1; //  || flag == 5) dir2 = -1;
                    proomptr.prmdir[flag+dir2]=19+dunwho->dunlev;
                    updcas();
                    prf_msg(WALLR,gendir[flag+dir2]);
                    dun_outdun(dun_getrm(dunwho->dunxc+genx[flag],dunwho->dunyc+geny[flag],dunwho->dunzc+genz[flag]),-1,-1,0);
                }
            }
            else dun_msg(dusrnum,CANTHER);
        }
        else dun_msg(dusrnum,NOTHAP);
    }
    else dun_msg(dusrnum,NOTHAP);
}

void
dun_write(void)   /* create a scroll */
{
    int i,flag,flag1;
    flag=-1;
    for (i=0; i<MAXSPELL; i++) {
        if (dunwho->dunspe[i] >-1) {
            if (sameto(dmargv[1],pspelptr[dunwho->dunspe[i]].spenam)) {
                flag=i;
                i=MAXSPELL;
            }
        }
    }
    if (flag >-1) {
        flag1=0;
        for (i=0; i<10; i++) {
            if (dunwho->dunite[i] ==-1) {
                dunwho->dunite[i]=3;
                dunwho->dunist[i]=dunwho->dunspe[flag];
                dun_msg(dusrnum,SCRMA);
                i=11;
                flag1=1;
            }
        }
        if (flag1 == 0) dun_msg(dusrnum,PROCFL);
    }
    else dun_msg(dusrnum,NSIB);
}

void
dun_clone(void)       /* clone an item */
{
    int i,ii,flag,flag2;
    long cost;
    i=dun_ihand(dmargv[1],2);
    flag=-1;
    if (i >-1) {
        for (ii=0; ii<10; ii++) {
            if (dunwho->dunite[ii] ==-1) {
                flag=ii;
                ii=10;
            }
        }
        if (flag >-1) {
            cost=(dun_howgood(dunwho->dunite[i],dunwho->dunist[i]) * 100) * 2;
            if (dunwho->spcomp >=cost) {
                dunwho->spcomp-=cost;
                flag2=0;
                if (pitemptr[dunwho->dunite[i]].pitty == POTION) {
                    if (dun_rand(3) == 0) {
                        prf_msg(POTEXP,pitemptr[dunwho->dunite[i]].pitnam);
                        prf_msg(DAMAGE,spr("%d",9));
                        dun_outply(dusrnum);
                        prf_msg(POTITEX,pitemptr[dunwho->dunite[i]].pitnam,dunwho->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,9);
                        dunwho->dunite[i]=-1;
                        dunwho->dunist[i]=-1;
                        dunwho->poison+=10;
                        dunwho->dunhp-=9;
                        if (dunwho->dunhp < 1) {
                            dun_msg(dusrnum,YOUDEAD);
                            fade2blk(dusrnum);
                        }
                        flag2=1;
                    }
                }
                if (dunwho->dunite[i] == SATSWD ||
                dunwho->dunite[i] == SATARM) flag2=1;
                if (flag2 == 0) {
                    dunwho->dunite[flag]=dunwho->dunite[i];
                    dunwho->dunist[flag]=dunwho->dunist[i];
                    dun_msg(dusrnum,IMA,dun_aoran(pitemptr[dunwho->dunite[flag]].pitnam,0),pitemptr[dunwho->dunite[flag]].pitnam);
                    prf_msg(ISHA,dun_aoran(pitemptr[dunwho->dunite[flag]].pitnam,0),pitemptr[dunwho->dunite[flag]].pitnam,dunwho->dunname);
                    dun_outdun(PLYROOM,-1,dusrnum,0);
                }
                else dun_msg(dusrnum,PROCFL);
            }
            else dun_msg(dusrnum,COSCLO,spr("%ld",cost),pitemptr[dunwho->dunite[i]].pitnam);
        }
        else dun_msg(dusrnum,PROCFL);
    }
    else dun_msg(dusrnum,NOTCAR,dmargv[1]);
}

void
dun_summ(void)   /* summon monster */
{
    int i,flag;
    flag=-1;
    if (dmargc < 2) dun_hlp();
    else {
        for (i=monstart; i < maxcreat; i++) {
            if (sameto(dmargv[1],getply(i)->dunname)) {
                flag=i;
                i=maxcreat;
            }
        }
        if (flag == monstart && getply(monstart)->dunaptr.stt != PLAYING) {
            dun_msg(dusrnum,PROCFL);
            return;
        }
        for (i=monstart; i < maxcreat; i++) {
            if (getply(i)->dunaptr.stt == PLAYING) {
                if (getply(i)->dunaptr.summon == 1) {
                    if (getply(i)->dunaptr.pcomba == dusrnum) {
                        dun_monconf(i);
                    }
                }
            }
        }
        if (flag >-1) {
            if (dunwho->duncha > getply(flag)->duncha) {
                getply(flag)->dunaptr.summon=1;
            }
            else {
                getply(flag)->dunaptr.summon=0;
            }
            getply(flag)->dunaptr.pcomba=dusrnum;
            dunwho->dunaptr.pcomba=flag;
            dun_msg(dusrnum,USUMM,getply(flag)->dunname);
        }
        else dun_msg(dusrnum,PROCFL);
    }
}

void
dun_comm(void)    /* command a creature */
{
    int tuser,i,flag,aa;
    struct duncmd *duncptr;
    flag=dunwho->dunaptr.pcomba;
    if (flag >-1) {
        if (getply(flag)->dunaptr.summon != 1) {
            flag=-1;
        }
    }
    if (flag >-1) {
        tuser=dmargc;
        if (tuser > 20) tuser=20;
        for (i=0; i<tuser; i++) {
            mjcpy(dmargv[i],sizeof(dmargv[i]),dmargv[i+1],18);
        }
        dmargc=tuser-1;
        if ((aa=pasearch(dmargv[0])) > -1) {
            duncptr=&dunarr[aa];
            hlpmsg=duncptr->cmdhlp;
            if (duncptr->sysonly == 0) {
                tuser=dusrnum;
                dunwho=getply(flag);
                dusrnum=flag;
                (*(duncptr->dunout))();
                dusrnum=tuser;
                dunwho=getply(tuser);
                prf_msg(CASTED);
            }
            else prf_msg(PROCFL);
        }
        else prf_msg(PROCFL);
    }
    else prf_msg(PROCFL);
    dun_outply(dusrnum);
}

void
dun_clai(void)    /* lock an area to user specific */
{
    dun_load(PLYROOM);
    if (dun_areaok(0) != 0) {
        if (proomptr.trade == 1 && dunwho->dunzc !=  satyr) {
            setbtv(psalebb);
            if (qeqbtv(proomptr.prmin,0)) {
                gcrbtv(&psaleptr,0);
                if (sameas(psaleptr.namind,dunwho->dunname)) {
                    mjcpy(proomptr.bared,sizeof(proomptr.bared),dunwho->dunname,NAMSIZ);
                    updcas();
                    prf_msg(AIYS);
                }
                else prf_msg(PROCFL);
            }
            else prf_msg(PROCFL);
        }
        else prf_msg(PROCFL);
    }
    else prf_msg(PROCFL);
    dun_outply(dusrnum);
}

void
dun_mdex(void)   /* magical dexterity */
{
    dun_msg(dusrnum,UVDEX);
    dunwho->dundex+=500;
}

void
dun_hstr(void)  /* hercules strength */
{
    dun_msg(dusrnum,UVSTG);
    dunwho->dunstr+=500;
}

void
dun_lich(void)   /* lightning bolt */
{
    char *cp;
    int dir,xc,yc,zc,flag,flag2,dir2,temp;
    PLAYER *dunoth;

    flag=dunwho->dunaptr.pcomba;
    dir=dun_getdir(dmargv[1]);
    dir2=1;
    if (dir == 1 || dir == 3) dir2 = -1; // || dir == 5) dir2 = -1;
    if (dir >-1) {
        //if (flag >-1) dunoth=getply(flag);
        xc=dunwho->dunxc;
        yc=dunwho->dunyc;
        zc=dunwho->dunzc;
        dun_msg(dusrnum,URLIT,gendir[dir]);
        flag2=0;
        do {
            prf_msg(RMLU);
            dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
            if (flag > -1) {
                dunoth = getply(flag);
                if (xc == dunoth->dunxc && yc == dunoth->dunyc && zc == dunoth->dunzc) {
                    prf_msg(SHBB,dunoth->dunname);
                    temp=dusrnum;
                    dusrnum=flag;
                    dun_outdun(OTHROOM,-1,dusrnum,0);
                    dusrnum=temp;
                    dun_msg(flag,YHBB);
                    if (dunwho->dunxc != xc || dunwho->dunyc != yc || dunwho->dunzc != zc) {
                        dun_msg(dusrnum,YHBP,dunoth->dunname);
                    }
                    if (sameto("cas",dmargv[0])) {
                        dun_dam2(dusrnum,flag,(dunwho->dunlev*8),10);
                    }
                    else {
                        cp=dmargv[2];
                        *cp=(char)toupper(*cp);
                        dun_dam2(dusrnum,flag,(dunwho->dunlev*3),*cp-64);
                    }
                    break;
                }
            }
            if (dun_load(dun_getrm(xc,yc,zc)) == 0) break;
            else {
                if (proomptr.prmdir[dir] == 2) {
                    proomptr.prmdir[dir]=1;
                    updcas();
                    prf_msg(WOISH,gendir[dir]);
                    dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
                    dun_load(dun_getrm(xc+genx[dir],yc+geny[dir],zc+genz[dir]));
                    proomptr.prmdir[dir+dir2]=1;
                    updcas();
                    prf_msg(WOISH,gendir[dir+dir2]);
                    dun_outdun(dun_getrm(xc+genx[dir+dir2],yc+geny[dir+dir2],zc+genz[dir+dir2]),-1,-1,9);
                    break;
                }
                else if (proomptr.prmdir[dir] > 10 && proomptr.prmdir[dir] < 20) {
                    prf_msg(DOSH,gendir[dir]);
                    dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
                    break;
                }
                else if (proomptr.prmdir[dir] != 1 && proomptr.prmdir[dir] != 10) {
                    break;
                }
            }
            xc=xc+genx[dir];
            yc=yc+geny[dir];
            zc=zc+genz[dir];
            flag2++;
        } while (flag2 < 5);
    }
    else dun_hlp();
}

void
dun_mesw(void)   /* meteor swarm */
{
    long ionplus;
    int i,ii,lev,who,ok;
    PLAYER *dunoth;
    prf_msg(SWMET,dunwho->dunname);
    dun_outdun(PLYROOM,-1,dusrnum,9);
    dun_msg(dusrnum,SWREL);
    lev=dunwho->dunzc;
    ii=gethash(lev)->ctr;
    ionplus=0L;
    if (dmargc > 1) {
        ionplus=atol(dmargv[1]);
    }
    if (ionplus > 50000L && dunwho->spcomp > 50000L) {
        if (ionplus > dunwho->spcomp) {
            ionplus=dunwho->spcomp;
        }
        dunwho->spcomp-=ionplus;
        ionplus=ionplus/50000L;
    }
    else {
        ionplus=0L;
    }
    for (i=0; i < ii; i++) {
        who=gethash(lev)->who[i];
        if (getply(who)->dunaptr.stt == PLAYING && who != dusrnum) {
            dunoth=getply(who);
            if (dunoth->dunxc == dunwho->dunxc &&
            dunoth->dunyc == dunwho->dunyc &&
            dunoth->dunzc == dunwho->dunzc) {
                ok=1;
                if (who < nterms && dusrnum < nterms) {
                    if (dunwho->dunlev > (getply(who)->dunlev+doptions.levkill)) {
                        if (!classptr[dunwho->duncla].killexempt) {
                            ok=0;
                        }
                    }
                    else if (dunwho->dunlev < (getply(who)->dunlev-doptions.levkill)) {
                        if (!classptr[dunwho->duncla].killexempt) {
                            ok=0;
                        }
                    }
                }
                if (ok) {
                    dun_msg(who,UHITME);
                    prf_msg(HHITME,dunoth->dunname);
                    dun_outply(dusrnum);
                    dun_dam2(dusrnum,who,(dunwho->dunlev * 15),(int)ionplus);
                    ionplus--;
                    if (ionplus < 0L) {
                        ionplus=0L;
                    }
                }
            }
        }
    }
}


void
dun_searc(void)  /* search player sepll */
{
    int i,flag;
    PLAYER *dunoth;
    flag=0;
    for (i=0; i < maxcreat; i++) {
        if (getply(i)->dunaptr.stt == PLAYING && i != dusrnum) {
            dunoth=getply(i);
            if (sameto(dmargv[1],dunoth->dunname)) {
                if (!(dunoth->dunaptr.mutflags&HIDDEN)) {
                    prf("%s is the year %d A.D.\r",dunoth->dunname,(dunoth->dunzc * 100)+2000);
                    dun_outply(dusrnum);
                    i=maxcreat;
                    flag=1;
                }
                else {
                    prf("For some reason you can't search %s!\r",dunoth->dunname);
                    dun_outply(dusrnum);
                    i=maxcreat;
                    flag=1;
                }
            }
        }
    }
    if (flag == 0) dun_msg(dusrnum,PROCFL);
}

void
dun_find(void)  /* find player sepll */
{
    int i,xc,yc,flag,ii,lev,who;
    PLAYER *dunoth;
    flag=0;
    lev=dunwho->dunzc;
    ii=gethash(lev)->ctr;
    for (i=0; i < ii; i++) {
        who=gethash(lev)->who[i];
        if (getply(who)->dunaptr.stt == PLAYING && who != dusrnum) {
            dunoth=getply(who);
            if (sameto(dmargv[1],dunoth->dunname)) {
                if (!(dunoth->dunaptr.mutflags&HIDDEN) && who != monstart) {
                    xc=dunwho->dunxc-dunoth->dunxc;
                    yc=dunwho->dunyc-dunoth->dunyc;
                    if (dunwho->dunzc != dunoth->dunzc) dun_msg(dusrnum,PROCFL);
                    else {
                        prf("%s is ",dunoth->dunname);
                        if (xc == 0 && yc == 0) {
                            prf("right here!\r");
                            dun_outply(dusrnum);
                        }
                        else {
                            if (xc < 0) prf("%d east; ",abs(xc));
                            else if (xc > 0) prf("%d west; ",xc);
                            if (yc < 0) prf("%d north; ",abs(yc));
                            else if (yc > 0) prf("%d south; ",yc);
                            prf("\r");
                            dun_outply(dusrnum);
                            dun_msg(who,SOMTHI);
                        }
                    }
                    i=ii;
                    flag=1;
                }
                else {
                    prf("For some reason,you can't find %s!\r",dunoth->dunname);
                    dun_outply(dusrnum);
                    flag=1;
                    i=ii;
                }
            }
        }
    }
    if (flag == 0) dun_msg(dusrnum,PROCFL);
}

void
dun_hide(void)  /* hide spell */
{
    dun_msg(dusrnum,UFADE);
    prf_msg(DISAP,dunwho->dunname);
    dun_outdun(PLYROOM,-1,dusrnum,0);
    dunwho->dunaptr.mutflags|=INVIS;
    dunwho->dunaptr.mutflags|=HIDDEN;
}

void
dun_pois(void)  /*  Poison bolt */
{
    int dir,xc,yc,zc,flag,flag2;
    PLAYER *dunoth;
    flag=dunwho->dunaptr.pcomba;
    dir=dun_getdir(dmargv[1]);
    if (dir >-1) {
        //if (flag >-1) dunoth=getply(flag);
        xc=dunwho->dunxc;
        yc=dunwho->dunyc;
        zc=dunwho->dunzc;
        dun_msg(dusrnum,URELPO,gendir[dir]);
        prf_msg(HCASPO,dunwho->dunname,gendir[dir]);
        dun_outdun(PLYROOM,-1,dusrnum,0);
        flag2=0;
        do {
            prf_msg(HISSO);
            dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
            if (flag >-1) {
                dunoth = getply(flag);
                if (xc == dunoth->dunxc && yc == dunoth->dunyc && zc == dunoth->dunzc) {
                    prf_msg(SOHBB,dunoth->dunname);
                    dun_outdun(OTHROOM,flag,-1,0);
                    dun_msg(flag,YBHBB);
                    if (dunwho->dunxc != xc || dunwho->dunyc != yc || dunwho->dunzc != zc) {
                        dun_msg(dusrnum,YHBBB,dunoth->dunname);
                    }
                    dun_dam2(dusrnum,flag,(dunwho->dunlev * 2),5);
                    dunoth->poison=dunoth->poison+(dunwho->dunlev * 5);
                    break;
                }
            }
            if (dun_load(dun_getrm(xc,yc,zc)) == 0) break;
            if (proomptr.prmdir[dir] != 1) {
                if (proomptr.prmdir[dir] > 10 && proomptr.prmdir[dir] < 20) {
                    prf_msg(DARTSTCK,gendir[dir]);
                    dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
                    flag2=6;
                }
                else if (proomptr.prmdir[dir] > 19) {
                    prf_msg(LIGMELT,gendir[dir]);
                    dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
                    flag2=6;
                }
                else if (proomptr.prmdir[dir] == 2) {
                    prf_msg(DARTWALL,gendir[dir]);
                    dun_outdun(dun_getrm(xc,yc,zc),-1,-1,0);
                    flag2=6;
                }
                else if (proomptr.prmdir[dir] != 10) flag2=6;
            }
            xc=xc+genx[dir];
            yc=yc+geny[dir];
            zc=zc+genz[dir];
            flag2++;
        } while (flag2 < 5);
    }
    else dun_hlp();
}


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                         DIS-SPELL ACTION HANDLER                        *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void
dun_dispell(void)   /* dispell current spell if in use on player */
{
    struct pspelrec *dspell;
    if (dunwho->dunaptr.lespe != 0) {
        dunwho->dunaptr.lespe=0;
        dspell=&pspelptr[dunwho->dunaptr.dunrsp];
        if (dspell->dispel != NULL) {
            dun_msg(dusrnum,SPEOVE,dspell->spenam);
            (*(dspell->dispel))();
        }
    }
}

void
dun_dislig(void)     /* dispell LIGHT */
{
    dun_load(PLYROOM);
    dunwho->dunaptr.mutflags&=~LIGHT;
    if (dun_dark(0) == 1) {
        prf_msg(DARKOV);
        dun_outdun(PLYROOM,-1,-1,0);
    }
}

void
dun_disin(void)   /* dispell INVISIBILITY */
{
    dunwho->dunaptr.mutflags&=~INVIS;
    dun_msg(dusrnum,HEMAP);
    prf_msg(MAPP,dunwho->dunname);
    dun_outdun(PLYROOM,-1,dusrnum,0);
}

void
dun_nodex(void)   /* dispell magical dexterity */
{
    dunwho->dundex-=500;
}

void
dun_nostr(void)    /* dispell hercules strength */
{
    dunwho->dunstr-=500;
}

void
dun_nhide(void)    /* dispell hidden */
{
    dun_msg(dusrnum,HEMAP);
    prf_msg(MAPP,dunwho->dunname);
    dun_outdun(PLYROOM,-1,dusrnum,0);
    dunwho->dunaptr.mutflags&=~INVIS;
    dunwho->dunaptr.mutflags&=~HIDDEN;
}

void
dun_rdsc(void)    /* read a scroll */
{
    int i;
    if (dmargc < 2) dun_hlp();
    else {
        i=dun_ihand(dmargv[1],2);
        if (i >-1) {
            if (pitemptr[dunwho->dunite[i]].pitty == SCROLL) {
                dun_dispell();
                dun_msg(dusrnum,FINMEM,pspelptr[dunwho->dunist[i]].spenam);
                dun_msg(dusrnum,SCRDIS);
                prf_msg(MUMHIM,dunwho->dunname,SEX);
                dun_outdun(PLYROOM,-1,dusrnum,0);
                dunwho->dunaptr.dunrsp=dunwho->dunist[i];
                dunwho->dunaptr.dunmsp=0;
                dunwho->dunaptr.totwt-=pitemptr[dunwho->dunite[i]].wieght;
                dunwho->dunite[i]=-1;
                dunwho->dunist[i]=-1;
            }
            else dun_msg(dusrnum,HLPREAD);
        }
        else dun_msg(dusrnum,NOTCAR,dmargv[1]);
    }
}

void
dun_cp(void)
{
    PLAYER *dunoth;
    int i;
    if (dmargc < 2) {
        dun_hlp();
        return;
    }
    for (i=0; i < nterms; i++) {
        dunoth=getply(i);
        if (dunoth->dunaptr.stt == PLAYING) {
            if (sameto(dmargv[1],dunoth->dunname)) {
                if (dunoth->poison > 0) {
                    dunoth->poison=0;
                    dun_msg(i,HEU,dunwho->dunname);
                    dun_msg(dusrnum,UHEA,dunoth->dunname);
                    return;
                }
                else {
                    dun_msg(dusrnum,NHEA,dunoth->dunname);
                    return;
                }
            }
        }
    }
    dun_msg(dusrnum,PROCFL);
}

void
dun_pl(void)
{
    int dir,dir2,xc,yc,zc;
    dir=dun_getdir(dmargv[1]);
    if (dir >-1) {
        if (proomptr.prmdir[dir] > 11 && proomptr.prmdir[dir] < 20) {
            xc=dunwho->dunxc;
            yc=dunwho->dunyc;
            zc=dunwho->dunzc;
            proomptr.prmdir[dir]=10;
            updcas();
            dir2=1;
            if (dir == 1 || dir == 3) { /* || dir == 5) { */
                dir2=-1;
            }
            dun_load(dun_getrm(xc+genx[dir],yc+geny[dir],zc+genz[dir]));
            proomptr.prmdir[dir+dir2]=10;
            updcas();
            dun_msg(dusrnum,LOCKPI,gendir[dir]);
            prf_msg(HEPL,dunwho->dunname,gendir[dir]);
            dun_outdun(PLYROOM,-1,dusrnum,0);
        }
        else {
            if (proomptr.prmdir[dir] == 10) {
                dun_msg(dusrnum,ALOP,gendir[dir]);
            }
            else if (proomptr.prmdir[dir] == 11) {
                dun_msg(dusrnum,NTLK,gendir[dir]);
            }
            else {
                dun_msg(dusrnum,NTGT,gendir[dir]);
            }
        }
    }
    else {
        dun_hlp();
    }
}









