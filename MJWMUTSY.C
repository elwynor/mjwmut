/*****************************************************************************
 * MJWMUTSY.C - Mutants! v4.00: SysOp routines                               *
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
dun_sys(void)
{
    // modified sysop routine handler-03/30/93 EGF
    int ctr;
    SYSOP *execptr;

    setmbk(dunmb);

    if (dmargc < 2) {
        if (sys_hlp() == 0) {
            dun_msg(dusrnum,HELPPR);
        }
    }
    else {
        if (dmargv[1][0] == '?') {
            if (sys_hlp() == 0) {
                dun_msg(dusrnum,HELPPR);
            }
        }
        else {
            for (ctr=0; ctr < syssiz; ctr++) {
                if (sameas(sysop[ctr].syscom,dmargv[1])) {
                    setmbk(dunmb);
                    if (hasmkey(sysop[ctr].keyreq)) {
                        if (dmargc > 2) {
                            if (dmargv[2][0] == '?') {
                                prfmsg(sysop[ctr].syshelp);
                                outprf(usrnum);
                            }
                            else {
                                execptr=&sysop[ctr];
                                (*(execptr->sysrout))();
                                ctr=syssiz+1;
                            }
                        }
                        else {
                            execptr=&sysop[ctr];
                            (*(execptr->sysrout))();
                            ctr=syssiz+1;
                        }
                    }
                    else {
                        dun_msg(dusrnum,HELPPR);
                    }
                }
            }
            if (ctr == syssiz+1) {
                prf("Type SYS for a list of SYSOP commands.\r");
                outprf(usrnum);
            }
        }
    }
}

int
sys_hlp(void)
{
    int slen,ctr;
    static char buffer[512];
    setmbk(dunmb);
    slen=0;
    for (ctr=0; ctr < syssiz; ctr++) {
        if (hasmkey(sysop[ctr].keyreq)) {
            slen=1;
            break;
        }
    }
    if (slen == 1) {
        setmem(buffer,512,0);
        prf("\rType SYS [COMMAND] ? for help on any of these topics.\r\r");
        for (ctr=0; ctr < syssiz; ctr++) {
            if (hasmkey(sysop[ctr].keyreq)) {
                stlcat(buffer,sysop[ctr].syscom,sizeof(buffer));
                stlcat(buffer,",",sizeof(buffer));
            }
        }
        if (buffer[0] != '\0') {
            buffer[strlen(buffer)-2]='\0';
        }
        prf("%s%s\r\r",YELLOW,buffer);
        outprf(dusrnum);
        return(1);
    }
    return(0);
}

void
dun_syssale(void)
{
    dun_sale(PLYROOM);
    prf("Ok,this area is now for sale!\r");
    dun_outply(dusrnum);
}

void
dun_reposys(void)
{
    // report on any store
    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        prf("(OWNED BY: %s)\r",psaleptr.namind);
        setmbk(dunmb);
        prfmsg(REPORT,spr("%ld",psaleptr.markup),
        spr("%ld",psaleptr.markdown),spr("%ld",psaleptr.cash),
        spr("%ld",psaleptr.taxrate));
        prfmsg(REPORT2,spr("%ld",psaleptr.security),
        spr("%ld",psaleptr.taxrate * 50));
        outprf(dusrnum);
    }
}




void
dun_killp(void)   /* Kill a player */
{
    char who[NAMSIZ];
    int i,flag;
    if (dmargc < 3 || strlen(dmargv[2]) > 9) dun_hlp();
    else {
        setmem(who,NAMSIZ,0);
        for (i=0; i<(int)strlen(dmargv[2]); i++) {
            if (i == 0) who[i]=(char)toupper(dmargv[2][i]);
            else who[i]=dmargv[2][i];
        }
        flag=0;
        for (i=0; i<nterms; i++) {
            if (getply(i)->dunaptr.stt == PLAYING) {
                if (strncmp(who,getply(i)->dunname,strlen(dmargv[2])) == 0) {
                    flag=1;
                    getply(i)->dunhp=0;
                    getply(i)->spcomp=0;
                    prf("Consider %s dead.\r",getply(i)->dunname);
                    dun_outply(dusrnum);
                    i=nterms;
                }
            }
        }
        if (flag == 0) dun_msg(dusrnum,PLON);
    }
}


void
dun_barr(void)    /* barr a player from a room */
{
    char who[NAMSIZ];
    int i;
    if (dmargc < 3 || strlen(dmargv[2]) > 9) dun_hlp();
    else {
        setmem(who,NAMSIZ,0);
        for (i=0; i<(int)strlen(dmargv[2]); i++) {
            if (i==0) who[i]=(char)toupper(dmargv[2][i]);
            else who[i]=dmargv[2][i];
        }
        dun_load(PLYROOM);
        mjcpy(proomptr.bared,sizeof(proomptr.bared),who,NAMSIZ);
        updcas();
        dun_msg(dusrnum,RESTP,who);
    }
}

void dun_aspe(void)
{
    int ctr,flag;
    if (dmargc < 2) {
        dun_hlp();
    }
    else {
        if (atoi(dmargv[2]) < 0 || atoi(dmargv[2]) > 21) {
            dun_msg(dusrnum,SPOOR);
        }
        else {
            flag=0;
            for (ctr=0; ctr < 20; ctr++) {
                if (dunwho->dunspe[ctr] == atoi(dmargv[2])) {
                    prf("You already have that spell!\r");
                    flag=-1;
                    ctr=20;
                }
                else if (dunwho->dunspe[ctr] ==-1) {
                    flag=ctr;
                }
            }
            if (flag >-1) {
                dunwho->dunspe[flag]=(SHORT)atoi(dmargv[2]);
                prf("Spell added.\r");
            }
            outprf(dusrnum);
        }
    }
}

void
dun_trade(void)   /* sysop command to allow trading in a room */
{
    int i;
    dun_load(PLYROOM);
    if (proomptr.trade != 1) {
        mjcpy(psaleptr.rmind,sizeof(psaleptr.rmind),PLYROOM,10);
        mjcpy(psaleptr.namind,sizeof(psaleptr.namind),"Village Shop",NAMSIZ);
        for (i=0; i<20; i++) {
            psaleptr.itsale[i]=-1;
            psaleptr.itstat[i]=-1;
        }
        psaleptr.markup=10;
        psaleptr.markdown=-10;
        psaleptr.cash=99999999L;
        psaleptr.sellval=10000L;
        psaleptr.security=99999999L;
        psaleptr.taxrate=0;
        setbtv(psalebb);
        if (qeqbtv(PLYROOM,0)) {
            gcrbtv(NULL,0);
            updbtv(&psaleptr);
        }
        else insbtv(&psaleptr);
        prf_msg(TRAL);
        proomptr.trade=1;
    }
    else {
        setbtv(psalebb);
        if (qeqbtv(PLYROOM,0) == 1) {
            gcrbtv(NULL,0);
            delbtv();
            prf_msg(TRALN);
            proomptr.trade=0;
        }
        else catastro("TRADING ROOM NOT FOUND ON FILE!");
    }
    mjcpy(proomptr.sign,sizeof(proomptr.sign),"City Trading Centre",50);
    updcas();
    dun_outply(dusrnum);
}

void
dun_maint(void)
{
    dun_load(PLYROOM);
    if (proomptr.maint == 0) {
        prf_msg(MAIAL);
        proomptr.maint=1;
        stzcpy(proomptr.sign,"You're in a Maintenance Shop.",50);
    }
    else {
        prf_msg(MAIALN);
        proomptr.maint=0;
        stzcpy(proomptr.sign,"You smell dead fish everywhere.",50);
    }
    updcas();
    dun_outply(dusrnum);
}

void
dun_sdark(void)   /* make room dark/light */
{
    dun_load(PLYROOM);
    if (proomptr.dark == 1) {
        proomptr.dark=0;
        prf_msg(RLI);
    }
    else {
        proomptr.dark=1;
        prf_msg(RDA);
    }
    dun_outply(dusrnum);
    updcas();
}

void
dun_sitem(void)   /* sysop creates an item */
{
    if (dmargc < 2) {
        dun_hlp();
    }
    else {
        if (atoi(dmargv[2])-1 > (itemsiz-1) || atoi(dmargv[2]) < 1) {
            dun_msg(dusrnum,ITEMTH,spr("%d",itemsiz));
        }
        else {
            dun_load(PLYROOM);
            proomptr.pitem[0]=(SHORT)atoi(dmargv[2])-1;
            proomptr.pitst[0]=pitemptr[proomptr.pitem[0]].pdsta;
            updcas();
            prf_msg(ITAP,pitemptr[proomptr.pitem[0]].pitnam);
            dun_outdun(PLYROOM,-1,-1,0);
        }
    }
}

void
dun_port(void)   /* sysop creats a portal */
{
    int xx,yy,zz;
    if (dmargc < 5) dun_hlp();
    else {
        xx=atoi(dmargv[2]);
        yy=atoi(dmargv[3]);
        zz=atoi(dmargv[4]);
        dun_load(PLYROOM);
        mjcpy(proomptr.portal,sizeof(proomptr.portal),dun_getrm(xx,yy,zz),10);
        updcas();
        dun_msg(dusrnum,POR);
    }
}

void
dun_walk(void)
{
    if (dunwho->dunaptr.mutflags&WALK ? (dunwho->dunaptr.mutflags&=~WALK) :
    (dunwho->dunaptr.mutflags|=WALK));
    prf("Walking through walls: %s\r",dunwho->dunaptr.mutflags&WALK ?
    "ON" : "OFF");
    outprf(dusrnum);
}



void
dun_resetw(void)
{
    int dir,dir2;
    if (dmargc < 3) dun_hlp();
    else {
        dir=dun_getdir(dmargv[2]);
        if (dir >-1) {
            dun_load(PLYROOM);
            proomptr.prmdir[dir]=0;
            updcas();
            dun_load(PLYNDIR);
            dir2=1;
            if (dir == 1 || dir == 3) dir2=-1;
            proomptr.prmdir[dir+dir2]=0;
            updcas();
            dun_msg(dusrnum,WALRE,gendir[dir]);
        }
        else dun_hlp();
    }
}


void
dun_power(void)
{
    // player editor EGF 03/31/93
    int i,flag;
    long newstat;
    char who[NAMSIZ];
    if (dmargc < 5) {
        dun_msg(dusrnum,HLPPWR);
    }
    else {
        setmem(who,NAMSIZ,0);
        for (i=4; i < dmargc; i++) {
            stlcat(who,dmargv[i],sizeof(who));
            if (i+1 < dmargc) {
                stlcat(who," ",sizeof(who));
            }
        }
        for (i=0; i < nterms; i++) {
            if (getply(i)->dunaptr.stt == PLAYING) {
                if (sameas(getply(i)->dunname,who)) {
                    newstat=atol(dmargv[3]);
                    flag=0;
                    if (sameas(dmargv[2],"STR")) {
                        getply(i)->dunstr=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"INT")) {
                        getply(i)->dunint=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"WIS")) {
                        getply(i)->dunwis=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"DEX")) {
                        getply(i)->dundex=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"CON")) {
                        getply(i)->duncon=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"CHA")) {
                        getply(i)->duncha=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"HIT")) {
                        getply(i)->dunhp=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"MHP")) {
                        getply(i)->maxhp=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"LEV")) {
                        getply(i)->dunlev=(short)newstat;
                    }
                    else if (sameas(dmargv[2],"EXP")) {
                        getply(i)->dunscr=newstat;
                    }
                    else if (sameas(dmargv[2],"RIB")) {
                        getply(i)->dungold=newstat;
                    }
                    else if (sameas(dmargv[2],"ION")) {
                        getply(i)->spcomp=newstat;
                    }
                    else {
                        flag=1;
                    }
                    if (flag == 0) {
                        dun_msg(dusrnum,EDITED);
                    }
                    else {
                        dun_msg(dusrnum,HLPPWR);
                    }
                    i=nterms+1;
                }
            }
        }
        if (i < nterms+1) {
            dun_msg(dusrnum,PLON);
        }
    }
}

void
dun_sysdesc(void)
{
    char *cp;
    if (dmargc < 3) {
        dun_help();
        return;
    }
    rstrin();
    cp=strstr(input," ");
    cp++;
    cp=strstr(cp," ");
    cp++;
    stzcpy(proomptr.sign,cp,50);
    setbtv(proombb);
    updbtv(&proomptr);
    dun_msg(dusrnum,NEWDS);
}

void
dun_renew(void)
{
    proomptr.trade=0;
    proomptr.maint=0;
    proomptr.dark=0;
    setmem(proomptr.bared,30,0);
    stzcpy(proomptr.sign,"You smell dead fish everywhere.",50);
    updcas();
    dun_msg(dusrnum,RENEWED);
}

void
dun_door(void)
{
    int dir,dir2;
    if (dmargc < 3) {
        dun_hlp();
    }
    else {
        dir=dun_getdir(dmargv[2]);
        dir2=1;
        if (dir == 1 || dir == 3) {
            dir2=-1;
        }
        if (dir >-1) {
            if (dun_load(dun_getrm(dunwho->dunxc+genx[dir],dunwho->dunyc+geny[dir],dunwho->dunzc))) {
                if (proomptr.prmdir[dir+dir2] < 10) {
                    proomptr.prmdir[dir+dir2]=10;
                    updcas();
                    dun_load(PLYROOM);
                    proomptr.prmdir[dir]=10;
                    updcas();
                    dun_msg(dusrnum,ROODR,gendir[dir]);
                }
                else {
                    proomptr.prmdir[dir+dir2]=1;
                    updcas();
                    dun_load(PLYROOM);
                    proomptr.prmdir[dir]=1;
                    updcas();
                    dun_msg(dusrnum,ROODRR,gendir[dir]);
                }
            }
            else {
                prf("There is no room on the other side!\r");
                dun_outply(dusrnum);
            }
        }
        else {
            dun_hlp();
        }
    }
}

void
dun_boost(void)
{
    if (dmargc < 3) {
        prf("Booster is set to %s\r",spr("%ld",doptions.booster));
        outprf(dusrnum);
        return;
    }
    else {
        doptions.booster=atol(dmargv[2]);
        prf("Booster now set to %s\r",spr("%ld",doptions.booster));
        outprf(dusrnum);
    }
}

