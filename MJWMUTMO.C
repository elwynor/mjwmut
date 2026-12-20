/*****************************************************************************
 * MJWMUTMO.C - Mutants! v4.00: monster intelligence                         *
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
dun_inimon(char *ptemp,int flag)  /* initialize a monster */
{
    static int output[1000];
    int i,type,flag2,ctr,dam,savusr;
    PLAYER *dunoth,*dunmons;
    savusr=dusrnum;
    dusrnum=flag;
    merr=1;
    dunoth=getply(flag);
    dunoth->dunaptr.stt=PLAYING;
    if (flag > monstart) {
        dunoth->dunxc=(SHORT)atoi(spr("%c%c%c\0",ptemp[0],ptemp[1],ptemp[2]));
        dunoth->dunyc=(SHORT)atoi(spr("%c%c%c\0",ptemp[3],ptemp[4],ptemp[5]));
        dunoth->dunzc=(SHORT)atoi(spr("%c%c%c\0",ptemp[6],ptemp[7],ptemp[8]));
        flag2=abs(dunoth->dunzc);
        if (flag2 > ((9900-2000)/100)) {
            flag2=((9900-2000)/100);
        }
        if (flag2 < 1) {
            flag2=1;
        }
        ctr=0;
        for (i=0; i < maxtypes; i++) {
            if (flag2 < 79) {
                if (pmonsptr[i].monlev-2 <=flag2 && pmonsptr[i].monlev+2 >=flag2) {
                    output[ctr]=i;
                    ctr++;
                }
            }
            else {
                if (pmonsptr[i].monlev > 78) {
                    if (i != SATAN) {
                        output[ctr]=i;
                        ctr++;
                    }
                }
            }
        }
        type=output[dun_rand(ctr)];
        dunoth->duncla=(SHORT)type;
    }
    else {
        dunoth->dunxc=(SHORT)satx;
        dunoth->dunyc=(SHORT)saty;
        dunoth->dunzc=(SHORT)satyr;
        type=SATAN;
        dunoth->duncla=(SHORT)type;
    }
    setmem(dunoth->dunname,NAMSIZ,30);
    mjfmt(dunoth->dunname,sizeof(dunoth->dunname),"%s-%d",pmonsptr[type].monnam,flag-nterms+1);
    if (dunoth->dunzc > 0) {
        dunoth->dunlev=pmonsptr[type].monlev;
    }
    else {
        dunoth->dunlev=1;
    }
    dunoth->dunint= (SHORT)(10+dun_rand(20 * dunoth->dunlev));
    dunoth->dunstr= (SHORT)(10+dun_rand(10 * dunoth->dunlev));
    dunoth->duncon= (SHORT)(10+dun_rand(20 * dunoth->dunlev));
    dunoth->dundex= (SHORT)(10+dun_rand(5 * dunoth->dunlev));
    dunoth->dunwis= (SHORT)(10+dun_rand(20 * dunoth->dunlev));
    dunoth->duncha= (SHORT)(10+dun_rand(20 * dunoth->dunlev));
    dunoth->dunscr=10000 * ((long)dunoth->dunlev+1);
    dunoth->dunarm=pmonsptr[type].monarm;
    if (dunoth->dunarm > -1) {
        dunoth->dunast=pitemptr[dunoth->dunarm].pdsta;
    }
    else {
        dunoth->dunast=-1;
    }
    dunoth->dunhp= (SHORT)(10+dun_rand(30 * dunoth->dunlev));
    dunoth->maxhp=dunoth->dunhp;
    dunoth->dungold=(dun_rand(dunoth->dunlev+1) * 1200)+280;
    if (dunoth->dungold < 0) {
        dunoth->dungold=1000000L;
    }
    for (i=0; i<10; i++) {
        if (i > 2) {
            dunoth->dunite[i]=-1;
            dunoth->dunist[i]=-1;
        }
        else {
            dunoth->dunite[i]=pmonsptr[type].monite[i];
            if (dunoth->dunite[i] >-1) {
                dunoth->dunist[i]=pitemptr[dunoth->dunite[i]].pdsta;
            }
            else {
                dunoth->dunist[i]=-1;
            }
        }
    }
    dunoth->dunist[0]+=pmonsptr[type].spebon;
    dunoth->dunaptr.mutflags=0L;
    dunoth->dunaptr.totwt=0;
    dunoth->dunaptr.lespe=0;
    dunoth->dunaptr.dunrsp=pmonsptr[type].monspell;
    dunoth->dunaptr.dunmsp=0;
    dunoth->spcomp=(long)random(10000)*(long)dunoth->dunlev;
    dunoth->dunaptr.summon=0;
    dunoth->dunaptr.combat=0;
    dunoth->poison=0;
    dunoth->dunaptr.totwt=0;
    dunoth->dunaptr.pcomba=-1;
    dunmons=dunoth;
    if (initz != 0) {
        for (i=0; i < nterms; i++) {
            merr=2;
            dunoth=getply(i);
            if (dunoth->dunaptr.stt == PLAYING) {
                if (dunoth->dunxc == dunmons->dunxc && dunoth->dunyc == dunmons->dunyc && dunoth->dunzc == dunmons->dunzc) {
                    dam=(dunmons->dunlev*3)-dun_armor(i);
                    if (dam < 0) {
                        dam=0;
                    }
                    prf_msg(EGGEX);
                    dun_msg(i,DAMAGE,spr("%d",dam));
                    dun_outdun(OTHROOM,-1,-1,0);
                    dunoth->dunhp=dunoth->dunhp-(SHORT)dam;
                }
            }
        }
    }
    dunoth=dunmons;
    prf_msg(HATD,dunmons->dunname);
    dun_outdun(OTHROOM,-1,-1,0);
    if (initz != 0) {
        dusrnum=savusr;
        dunwho=getply(dusrnum);
    }
}


void
dun_monat(int duid)    /* monster intellegence function handler */
{
    int i,lev,who,ii;
    PLAYER *dunoth;
    if (duid > -1) {
        merr=4;
        dunoth=getply(duid);
        lev=dunoth->dunzc;
        ii=gethash(lev)->ctr;
        for (i=0; i < ii; i++) {
            who=gethash(lev)->who[i];
            merr=5;
            dunwho=getply(who);
            if (dunwho->dunaptr.stt == PLAYING && who > nterms-1) {
                if (dunwho->dunaptr.pcomba == duid) {
                    monturn = 0;
                    dusrnum = who;
                    if (dunwho->dunzc == dunoth->dunzc) {
                        dun_load(PLYROOM);
                        if (dunwho->dunhp < 10) {
                            if (random(4) == 0) {
                                dun_monret(duid);
                            }
                        }
                        if (dunwho->dunxc != dunoth->dunxc || dunwho->dunyc != dunoth->dunyc) {
                            if (dunwho->dunhp > 10) {
                                monturn=0;
                                chk_staff();
                                if (!monturn) {
                                    dun_monfol(duid);
                                }
                            }
                        }
                        else {
                            if (dunwho->dunaptr.summon == 0) {
                                if (random(2) == 0) {
                                    dun_monatt();
                                }
                                else {
                                    dun_monheal();
                                }
                                chksat();
                                dun_monwear();
                                dun_monrem();
                                dun_monconv();
                                dun_monpick();
                                dun_mondrop();
                                dun_moncast();
                                dun_mondumb();
                            }
                        }
                    }
                }
            }
        }
    }
}


void
monspoll(void)
{
    PLAYER *dunoth;
    hypercombat();
    clrprf();
    gpollctr++;
    if (gpollctr < doptions.monpollr) {
        return;
    }
    gpollctr=0;
    gpolling++;
    nextmon++;
    if (nextmon > (maxcreat-1)) {
        nextmon=monstart;
    }
    merr=6;
    if (getply(nextmon)->dunaptr.stt == PLAYING) {
        dusrnum=nextmon;
        dunwho=getply(nextmon);
        monturn=0;
        if (dunwho->dunaptr.pcomba > -1) {
            merr=8;
            dunoth=getply(dunwho->dunaptr.pcomba);
            if (dunoth->dunzc == dunwho->dunzc) {
                if (dunwho->dunaptr.summon == 0) {
                    if (dunoth->dunxc == dunwho->dunxc && dunoth->dunyc == dunwho->dunyc) {
                        if (dunwho->dunhp < 11) {
                            dun_load(PLYROOM);
                            if (random(4) == 0) {
                                dun_monret(dunwho->dunaptr.pcomba);
                            }
                        }
                        else {
                            if (random(3) == 0) {
                                dun_monatt();
                                monturn=0;
                            }
                        }
                    }
                    else {
                        if (dunwho->dunhp > 10) {
                            dun_load(PLYROOM);
                            monturn=0;
                            chk_staff();
                            if (!monturn) {
                                dun_monfol(dunwho->dunaptr.pcomba);
                            }
                        }
                        else {
                            dun_load(PLYROOM);
                            if (random(4) == 0) {
                                dun_monret(dunwho->dunaptr.pcomba);
                            }
                        }
                    }
                }
                else {
                    if (dunoth->dunxc != dunwho->dunxc || dunoth->dunyc != dunwho->dunyc) {
                        dun_load(PLYROOM);
                        monturn=0;
                        chk_staff();
                        if (!monturn) {
                            dun_monfol(dunwho->dunaptr.pcomba);
                        }
                    }
                }
            }
        }
        if (dunwho->dunaptr.summon == 0) {
            chksat();
            dun_monheal();
            dun_monwear();
            dun_monrem();
            dun_monconv();
            if (monturn == 0) {
                dun_load(PLYROOM);
                dun_monpick();
                dun_mondrop();
                dun_monroam();
                dun_mondumb();
            }
        }
        else {
            merr=9;
            prf("%s says: Awaiting your command, Master %s.\r",dunwho->dunname,getply(dunwho->dunaptr.pcomba)->dunname);
            dun_outdun(PLYROOM,-1,dusrnum,0);
        }
    }
    clrprf();
}




void 
dun_monpick(void)    /* monster picking up an item */
{
    int ii,ok;
    if (monturn == 0) {
        ok=0;
        for (ii=0; ii<10; ii++) {
            if (dunwho->dunite[ii] == -1) {
                ii=11;
                ok=1;
            }
        }
        if (ok == 1) {
            for (ii=0; ii < 6; ii++) {   /* pick something up */
                if (proomptr.pitem[ii] > 1 && dun_rand(2) == 0) {
                    mjcpy(dmargv[0],sizeof(dmargv[0]),"get",10);
                    mjcpy(dmargv[1],sizeof(dmargv[1]),pitemptr[proomptr.pitem[ii]].pitnam,10);
                    dmargc=2;
                    dun_get();
                    monturn=1;
                    return;
                }
            }
        }
    }
}

void 
dun_mondrop(void)   /* drop broken stuff */
{
    int i;
    if (monturn == 0) {
        for (i=0; i<10; i++) {
            if (dunwho->dunite[i] >-1) {
                if (dunwho->dunite[i] < 2) {
                    mjcpy(dmargv[0],sizeof(dmargv[0]),"drop",10);
                    mjcpy(dmargv[1],sizeof(dmargv[1]),pitemptr[dunwho->dunite[i]].pitnam,20);
                    dmargc=2;
                    dun_drop();
                    monturn=1;
                    return;
                }
            }
        }
    }
}

void 
dun_monroam(void)      /* make a monster roam */
{
    int i,who,ii,lev;
    PLAYER *dunoth;
    if (monturn == 0) {
        mjcpy(dmargv[0],sizeof(dmargv[0]),gendir[dun_rand(4)],10);
        dmargc=1;
        dun_dirh();

        /* mod v2.20-make monsters hostile towards other monsters */
        /* adding hashing in v3.0 for speed EGF 01.22.94          */

        lev=dunwho->dunzc;
        ii=gethash(lev)->ctr;
        for (i=0; i < ii; i++) {
            who=gethash(lev)->who[i];
            merr=10;
            dunoth=getply(who);
            if (who != dusrnum && dunoth->dunaptr.stt == PLAYING) {
                if (dunwho->dunzc == dunoth->dunzc && dunwho->dunyc == dunoth->dunyc && dunwho->dunxc == dunoth->dunxc) {
                    addcomhash(dusrnum);
                    dunwho->dunaptr.pcomba=who;
                    prf("%s ",  dunwho->dunname);
                    prf("%ss ",pmonsptr[dunwho->duncla].montal);
                    prf("%s, ", pmonsptr[dunwho->duncla].monbat);
                    merr=11;
                    prf("%s!\r",getply(dunwho->dunaptr.pcomba)->dunname);
                    dun_outdun(PLYROOM,-1,-1,4);
                    i=ii;
                }
            }
        }
        monturn=1;
    }
}

void 
dun_monfol(int dwho)   /* make a monster follow */
{
    char temp[10];
    PLAYER *dunoth;
    merr=12;
    dunoth=getply(dwho);
    if (monturn == 0) {
        if (dunoth->dunzc == dunwho->dunzc) {
            if (dun_rand(2) == 0) {
                if (dunwho->dunaptr.summon == 0) {
                    merr=13;
                    prf("%s %ss: %s, %s!\r",dunwho->dunname,
                    pmonsptr[dunwho->duncla].montal,
                    pmonsptr[dunwho->duncla].monbat,
                    getply(dunwho->dunaptr.pcomba)->dunname);
                    dun_outdun(PLYROOM,dusrnum,-1,4);
                }
                else {
                    if (dun_rand(5) == 0) {
                        prf("%s: Has anyone seen %s?\r",dunwho->dunname,dunoth->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,4);
                    }
                }
            }
            mjcpy(temp,sizeof(temp),PLYROOM,10);
            if (dunwho->dunxc > dunoth->dunxc) dmargv[0][0]='w';
            else if (dunwho->dunxc < dunoth->dunxc) dmargv[0][0]='e';
            if (dunwho->dunyc > dunoth->dunyc) dmargv[0][0]='s';
            else if (dunwho->dunyc < dunoth->dunyc) dmargv[0][0]='n';
            dmargv[0][1]='\0';
            dmargc=1;
            dun_dirh();
            monturn=1;
        }
    }
}

void 
dun_monret(int dwho)   /* make a monster retreat */
{
    PLAYER *dunoth;
    merr=14;
    dunoth=getply(dwho);
    if (!(dunoth->dunaptr.mutflags&INVIS)) {
        dun_monconf(dusrnum);
        dmargv[0][0]='\0';
        if (dunwho->dunzc == dunoth->dunzc &&
        dunwho->dunyc == dunoth->dunyc &&
        dunwho->dunxc == dunoth->dunxc) {
            mjcpy(dmargv[0],sizeof(dmargv[0]),gendir[dun_rand(4)],10);
        }
        else {
            if (dunwho->dunxc > dunoth->dunxc) dmargv[0][0]='e';
            else if (dunwho->dunxc < dunoth->dunxc) dmargv[0][0]='w';
            if (dunwho->dunyc > dunoth->dunyc) dmargv[0][0]='n';
            else if (dunwho->dunyc < dunoth->dunyc) dmargv[0][0]='s';
        }
        if (dmargv[0][0] != '\0') {
            dmargv[0][1]='\0';
            dmargc=1;
            merr=15;
            prf("%s screams: Get away from me, %s!!!\r",dunwho->dunname,getply(dunwho->dunaptr.pcomba)->dunname);
            dun_outdun(PLYROOM,dusrnum,-1,0);
            dun_dirh();
            monturn=1;
        }
    }
}

void 
dun_monatt(void)   /* make a monster attack */
{
    int flag,i;
    long a,b;
    if (dunwho->dunlev < 10) {
        if (random(3) == 0) {
            return;
        }
    }
    if (dunwho->dunaptr.summon == 0) {
        if (monturn == 0) {
            if (dun_rand(pmonsptr[dunwho->duncla].monattu) == 0) {
                merr=16;
                flag=dun_isply(getply(dunwho->dunaptr.pcomba)->dunname);
                if (flag > -1) {
                    merr=17;
                    if (dun_dark(0) == 0 && !(getply(flag)->dunaptr.mutflags&INVIS)) {
                        prf("The %s %s you!\r",dunwho->dunname,pmonsptr[dunwho->duncla].monspe);
                        dun_outply(flag);
                        merr=18;
                        prf("The %s %s %s!\r",dunwho->dunname,pmonsptr[dunwho->duncla].monspe,getply(dunwho->dunaptr.pcomba)->dunname);
                        dun_outdun(PLYROOM,flag,-1,0);
                        dun_dam2(dusrnum,flag,pmonsptr[dunwho->duncla].monatdm,dunwho->dunlev);
                    }
                }
            }
            else {
                chk_staff();
                if (monturn == 0) {
                    b=-1000;
                    flag=-1;
                    for (i=0; i<10; i++) {
                        if (dunwho->dunite[i] >-1) {
                            a=dun_howgood(dunwho->dunite[i],dunwho->dunist[i]);
                            if (a > b) {
                                b=a;
                                flag=i;
                            }
                        }
                    }
                    if (flag >-1) {
                        mjcpy(dmargv[0],sizeof(dmargv[0]),"wield",10);
                        mjcpy(dmargv[1],sizeof(dmargv[1]),pitemptr[dunwho->dunite[flag]].pitnam,20);
                        dmargc=2;
                        dun_wiel();
                        monturn=1;
                    }
                }
            }
        }
    }
}

void 
dun_monrem(void)   /*  if carrying better armor,then remove,wear */
{
    long a,b;
    int i,flag;
    if (monturn == 0) {
        if (dunwho->dunarm >-1) {
            a=dun_howgood(dunwho->dunarm,dunwho->dunast);
            flag=-1;
            for (i=0; i<10; i++) {
                if (dunwho->dunite[i] >-1) {
                    if (pitemptr[dunwho->dunite[i]].pitty == 2) {
                        b=dun_howgood(dunwho->dunite[i],dunwho->dunist[i]);
                        if (a < b) flag=i;
                    }
                }
            }
            if (flag >-1) {
                mjcpy(dmargv[0],sizeof(dmargv[0]),"remove",10);
                dmargc=1;
                dun_remo();
                if (dunwho->dunarm ==-1) monturn=1;
            }
        }
    }
}

void 
dun_monwear(void)   /* monster puts on some armor */
{
    int i,flag;
    long a,b;
    if (monturn == 0) {
        if (dunwho->dunarm ==-1) {
            flag=-1;
            for (i=0; i<10; i++) {
                if (dunwho->dunite[i] >-1) {
                    if (pitemptr[dunwho->dunite[i]].pitty == 2) {
                        a=dun_howgood(dunwho->dunite[i],dunwho->dunist[i]);
                        if (flag >-1) {
                            b=dun_howgood(dunwho->dunite[flag],dunwho->dunist[flag]);
                        }
                        else b=-1;
                        if (a > b) flag=i;
                    }
                }
            }
            if (flag >-1) {
                mjcpy(dmargv[0],sizeof(dmargv[0]),"wear",10);
                mjcpy(dmargv[1],sizeof(dmargv[1]),pitemptr[dunwho->dunite[flag]].pitnam,20);
                dmargc=2;
                dun_wear();
                if (dunwho->dunarm >-1) monturn=1;
            }
        }
    }
}

void 
dun_monconv(void)    /* convert skulls/items to ions */
{
    int i;
    for (i=0; i<10; i++) {
        if (dunwho->dunite[i] == 2) {
            mjcpy(dmargv[0],sizeof(dmargv[0]),"convert",10);
            mjcpy(dmargv[1],sizeof(dmargv[1]),"skull",10);
            dmargc=2;
            dun_conv();
            monturn=1;
            i=10;
        }
    }
    if (monturn == 0) {
        if (dunwho->dunite[9] >-1) {
            mjcpy(dmargv[0],sizeof(dmargv[0]),"convert",10);
            mjcpy(dmargv[1],sizeof(dmargv[1]),pitemptr[dunwho->dunite[9]].pitnam,20);
            dmargc=2;
            dun_conv();
            monturn=1;
        }
    }
}

void 
dun_moncast(void)    /* cast a spell (If they have one) */
{
    if (monturn == 0 && dun_rand(20) == 0) {
        if (dunwho->dunaptr.dunrsp >-1 && dunwho->dunaptr.lespe == 0) {
            mjcpy(dmargv[0],sizeof(dmargv[0]),"cast",10);
            dmargc=1;
            dunwho->spcomp=dunwho->spcomp+pspelptr[dunwho->dunaptr.dunrsp].castcost;
            dun_cast();
            if (dunwho->dunaptr.lespe > 0) {
                monturn=1;
            }
        }
    }
}

void 
dun_monconf(int who)   /* summon spell is broken */
{
    int temp;
    merr=19;
    if (getply(who)->dunaptr.summon == 1 && who > monstart-1) {
        temp=dusrnum;
        dusrnum=who;
        merr=20;
        dunwho=getply(who);
        prf("%s gets a confused look on %s face.\r",dunwho->dunname,SEX);
        dun_outdun(PLYROOM,-1,-1,0);
        dunwho->dunaptr.summon=0;
        merr=21;
        dunwho=getply(temp);
        dusrnum=temp;
    }
}

void 
dun_monheal(void)   /* heal a monster */
{
    if (dunwho->dunhp < dunwho->maxhp && dunwho->dunhp > 9) {
        dunwho->dunhp=dunwho->dunhp-4;
        dun_heal();
        monturn=1;
    }
}

void 
dun_mondumb(void)    /* make the monster do something totally stupid */
{
    /* to add new actions,add to list-thats all! */
    char *stupid_list[]={
        "looking around dumbfounded.",
        "sniffing around.",
        "grunting.",
        "looking at you.",
        "gasping in amazement!",
        "wondering what your doing.",
        "looking at you stupidly.",
        "looking awefully sad.",
        "looking very happy.",
        "smiling at you.",
        "saying: what?",
        "sitting down.",
        "crying.",
        "pleading with you.",
        "begging you.",
        "trying to make friends with you.",
        "looking away from you.",
        "thinking.",
        "making strange noises.",
        "singing a strange song.",
        "laughing.",
    };
    chksat();
    if (monturn == 0 && dun_rand(30) == 0) {
        prf("%s is %s\r",dunwho->dunname,stupid_list[dun_rand(sizeof(stupid_list)/sizeof(*stupid_list))]);
        dun_outdun(PLYROOM,-1,-1,0);
        monturn=1;
    }
}

void /* check to see if monster has staff,if so,use it! */
chk_staff(void)
{
    int i,who,what;
    char direction[10];
    if (dunwho->dunlev < 6) {
        return;
    }
    what=-1;
    for (i=0; i < 10; i++) {
        if (pitemptr[dunwho->dunite[i]].pitty == STAFF) {
            if (dunwho->dunist[i] > 1) {
                if (pitemptr[dunwho->dunite[i]].pdspe == 2) {
                    prf("%s laughs: You can't fool me!!\r",dunwho->dunname);
                    dun_outdun(PLYROOM,-1,-1,0);
                    stzcpy(dmargv[0],"CONV",10);
                    stzcpy(dmargv[1],pitemptr[dunwho->dunite[i]].pitnam,10);
                    dmargc=2;
                    dun_conv();
                    monturn=1;
                    return;
                }
                what=i;
                i=10;
            }
        }
    }
    if (what >-1) {
        setmem(direction,10,0);
        who=dunwho->dunaptr.pcomba;
        if (who > -1) {
            merr=22;
            if (dunwho->dunzc == getply(who)->dunzc) {
                merr=23;
                if (dunwho->dunyc == getply(who)->dunyc) {
                    merr=24;
                    if (dunwho->dunxc < getply(who)->dunxc) {
                        stlcpy(direction,"east",sizeof(direction));
                    }
                    else {
                        stlcpy(direction,"west",sizeof(direction));
                    }
                }
                else {
                    merr=25;
                    if (dunwho->dunxc == getply(who)->dunxc) {
                        merr=26;
                        if (dunwho->dunyc < getply(who)->dunyc) {
                            stlcpy(direction,"north",sizeof(direction));
                        }
                        else {
                            stlcpy(direction,"south",sizeof(direction));
                        }
                    }
                }
                if (strlen(direction) > 0) {
                    mjcpy(dmargv[0],sizeof(dmargv[0]),"point",10);
                    mjcpy(dmargv[1],sizeof(dmargv[1]),direction,12);
                    mjcpy(dmargv[2],sizeof(dmargv[2]),pitemptr[dunwho->dunite[what]].pitnam,25);
                    dmargc=3;
                    dun_staf();
                    if (dunwho->dunist[what] < 1) {
                        dunwho->dunist[what]++;
                    }
                    monturn=1;
                }
            }
        }
    }
}

// self adjust polling rate if link is active

void
polladjust(void)
{
    if (selfpoll && gpoll >-1) {
        if (gpolling > 2) {
            doptions.monpollr+=100;
        }
        else {
            doptions.monpollr-=100;
            if (doptions.monpollr < 100) {
                doptions.monpollr=100;
            }
        }
        gpolling=0;
    }
    rtkick(1,polladjust);
}


void
hypercombat(void)         /* hyper monster combat mode v3.0 */
{
    int who;
    PLAYER *dunoth;
    hcpollctr++;
    if (hcpollctr < doptions.booster) {
        return;
    }
    hcpollctr=0;
    hcctr++;
    if (hcctr > comhctr) {
        hcctr=0;
    }
    if (comhctr > 0) {
        who=comhash[hcctr];
        if (who < nterms || who > maxcreat) {
            remchhash(who);
            return;
        }
        merr=27;
        dunwho=getply(comhash[hcctr]);
        if (dunwho->dunaptr.stt == PLAYING) {
            dusrnum=comhash[hcctr];
            monturn=0;
            if (dunwho->dunaptr.pcomba > -1) {
                merr=28;
                dunoth=getply(dunwho->dunaptr.pcomba);
                if (dunoth->dunzc == dunwho->dunzc) {
                    if (dunwho->dunaptr.summon == 0) {
                        if (dunoth->dunxc == dunwho->dunxc && dunoth->dunyc == dunwho->dunyc) {
                            if (dunwho->dunhp < 11) {
                                dun_load(PLYROOM);
                                if (random(4) == 0) {
                                    dun_monret(dunwho->dunaptr.pcomba);
                                }
                            }
                            else {
                                if (random(2) == 0) {
                                    dun_monatt();
                                    monturn=0;
                                }
                            }
                        }
                        else {
                            if (dunwho->dunhp > 10) {
                                dun_load(PLYROOM);
                                monturn=0;
                                chk_staff();
                                if (!monturn) {
                                    dun_monfol(dunwho->dunaptr.pcomba);
                                }
                            }
                            else {
                                dun_load(PLYROOM);
                                if (random(4) == 0) {
                                    dun_monret(dunwho->dunaptr.pcomba);
                                }
                            }
                        }
                    }
                    else {
                        if (dunoth->dunxc != dunwho->dunxc || dunoth->dunyc != dunwho->dunyc) {
                            dun_load(PLYROOM);
                            monturn=0;
                            chk_staff();
                            if (!monturn) {
                                dun_monfol(dunwho->dunaptr.pcomba);
                            }
                        }
                    }
                }
            }
            if (dunwho->dunaptr.summon == 0) {
                dun_monheal();
                dun_monwear();
                dun_monrem();
                dun_monconv();
                if (monturn == 0) {
                    dun_load(PLYROOM);
                    dun_monpick();
                    dun_mondrop();
                    dun_moncast();
                    dun_monroam();
                    dun_mondumb();
                }
            }
            else {
                merr=29;
                prf("%s says: Awaiting your command, Master %s.\r",dunwho->dunname,getply(dunwho->dunaptr.pcomba)->dunname);
                dun_outdun(PLYROOM,-1,dusrnum,0);
            }
        }
    }
}

void
chksat(void)
{
    if (dusrnum != nterms) {
        return;
    }
    if (dunwho->dunhp < doptions.satret) {
        if (dunwho->dunaptr.pcomba < nterms && dunwho->dunaptr.pcomba > -1) {
            prf("%s: I will escape, %s!\r",dunwho->dunname,getply(dunwho->dunaptr.pcomba)->dunname);
            dun_outdun(PLYROOM,-1,-1,0);
            warpmon(dunwho->dunaptr.pcomba);
            dunwho->dunaptr.pcomba=-1;
            monturn=0;
            dun_monroam();
            monturn=1;
        }
    }
}

void
warpmon(int wply)
{
    PLAYER *dunoth;
    int i,ii,who,lev;
    lev=getply(wply)->dunzc;
    ii=gethash(lev)->ctr;
    for (i=0; i < ii; i++) {
        who=gethash(lev)->who[i];
        if (getply(who)->dunaptr.stt == PLAYING && who > nterms) {
            dunoth=getply(who);
            prf_msg(HEWPORT,dunoth->dunname);
            dun_outdun(OTHROOM,-1,-1,0);

            remhash(who);  /* remove hash v3.0 */

            dunoth->dunxc=getply(wply)->dunxc;
            dunoth->dunyc=getply(wply)->dunyc;

            ii=newhash(lev);
            gethash(lev)->x[ii]=getply(wply)->dunxc;
            gethash(lev)->y[ii]=getply(wply)->dunyc;
            gethash(lev)->who[ii]=who;

            prf_msg(HECPORT,dunoth->dunname);
            dun_outdun(OTHROOM,-1,-1,0);
            prf("%s: Leave him alone, %s!\n",dunoth->dunname,getply(wply)->dunname);
            dun_outdun(OTHROOM,-1,-1,0);
            dunoth->dunaptr.pcomba=wply;
            addcomhash(who);
            return;
        }
    }
}














