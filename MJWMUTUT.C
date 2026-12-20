/*****************************************************************************
 * MJWMUTUT.C - Mutants! v4.00: utilities                                    *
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
/* V10 keeps string literals read-only: btuxmt()/btuxmn() can write into their string. */
#define BTXLIT(fn,chan,lit) do { CHAR btxlit_[] = lit; fn(chan,btxlit_); } while (0)
#ifndef GCDOSP
#include "wgsmajor.h"
#include "majorwin.h"
#endif
#include "layer.h"
#include "mjwmutx.h"
#include "mjwmuth.h"
#include "mjwmutp.h"

char *dun_aoran(   /* a or an??   parm2=0 for upper case */
char *parm1,
int parm2)
{
    // RH: Made a bunch of changes for memory safety. vowel was size 6, since strcpy added \0.
    static char dunret[4];
    //char vowel[5];
    //int i;
    //strcpy(vowel,"AEIOU");
    //setmem(dunret,4,0);
    memset(dunret, 0, sizeof(dunret));

    dunret[0] = (parm2 == 0) ? 'A' : 'a';
    dunret[1]=' ';
    //if (parm2 == 0) dunret[0]='A';
    //else dunret[0]='a';
    if (parm1 && parm1[0]) {
        char c = (char)toupper((unsigned char)parm1[0]); 
        if (strchr("AEIOU", c)) {
            dunret[1] = 'n';
            dunret[2] = ' ';
            //dunret[3] is already 0 from memset
        }
    }
    //for (i=0; i<5; i++) {
    //    if (toupper(parm1[0]) == vowel[i]) {
    //        dunret[1]='n';
    //        dunret[2]=' ';
    //        i=6;
    //    }
    //}
    
    return(dunret);
}

char *dun_form(int dunm1)       /* FORMAT A CO-ORDINATE */
{
    char dunxf[4];
    static char prefor[4];
    setmem(prefor,4,0);
    setmem(dunxf,4,0);
    mjcpy(dunxf,sizeof(dunxf),spr("%d",dunm1),3);
    if (dunm1 >=0) prefor[0]='+';
    else prefor[0]='-';
    if (dunm1 < 10 && dunm1 >-10) {
        prefor[1]='0';
        if (dunm1 < 0) {
            prefor[2]=dunxf[1];
        }
        else {
            prefor[2]=dunxf[0];
        }
    }
    else {
        if (dunm1 < 0) {
            prefor[1]=dunxf[1];
            prefor[2]=dunxf[2];
        }
        else {
            prefor[1]=dunxf[0];
            prefor[2]=dunxf[1];
        }
    }
    prefor[3]='\0';
    return(prefor);
}

char *dun_getrm(    /* FORMAT A ROOM LOCATION BASED ON X,Y,Z */
int dunx,
int duny,
int dunz)
{
    static char pretrm[10];
    setmem(pretrm,10,0);
    stlcpy(pretrm,dun_form(dunx),sizeof(pretrm));
    stlcat(pretrm,dun_form(duny),sizeof(pretrm));
    stlcat(pretrm,dun_form(dunz),sizeof(pretrm));
    stlcat(pretrm,"\0",sizeof(pretrm));
    return(pretrm);
}

char *dun_ing(char *dunm1)   /* add ing to a verb */
{
    static char pretrm[255];
    char vowel[6],temp_cons[25];
    int i;
    mjcpy(vowel,sizeof(vowel),"aeiou",6);
    setmem(pretrm,255,0);
    stlcpy(pretrm,dunm1,sizeof(pretrm));
    for (i=0; i < 5; i++) {
        if (tolower(pretrm[strlen(pretrm)-1]) == vowel[i]) {
            pretrm[strlen(pretrm)-1]='\0';
            i=5;
        }
    }
    if (strlen(pretrm) > 1) {
        if (tolower(pretrm[strlen(pretrm)-1]) != tolower(pretrm[strlen(pretrm)-2])) {
            mjcpy(temp_cons,sizeof(temp_cons),"bcdmnprstz",25);
            for (i=0; i < (int)strlen(temp_cons); i++) {
                if (temp_cons[i] == tolower(pretrm[strlen(pretrm)-1])) {
                    pretrm[strlen(pretrm)]=temp_cons[i];
                    i=strlen(temp_cons);
                }
            }
        }
    }
    stlcat(pretrm,"ing",sizeof(pretrm));
    return(pretrm);
}

long dun_worth(  /* find the worth of an item */
int stat,int itptr)
{
    long worth;
    worth=0;
    worth+=(long)(pitemptr[itptr].fixval * stat);
    worth+=(long)(pitemptr[itptr].value);
    if (stat > 100) worth+=(long)((stat-100)*1000);
    return(worth);
}

int
dun_mark(
int which)
{
    int flag=0;

    // fix bc5 bug
    if (flag == 99) {
        shocst("","flag=99");
    }

    setbtv(psalebb);
    if (qeqbtv(PLYROOM,0)) {
        gcrbtv(&psaleptr,0);
        if (which == 1) {
            flag=(int)psaleptr.markup;
        }
        else {
            flag=(int)psaleptr.markdown;
        }
    }
    else {
        flag=0;
    }
    if (sameas(psaleptr.namind,"Village Shop")) {
        if (which == 1) {
            flag=doptions.stormu;
        }
        else {
            flag=doptions.stormd;
        }
    }
    return(flag);
}

void
dispclass(void)     /* ask user what class to select */
{
    int i,v;
    char temp[NAMSIZ];

    setbtv(pplybb);

    prf("\r");
    i=0;
    setmem(temp,NAMSIZ,0);
    stlcpy(temp,uacoff(usrnum)->userid,sizeof(temp));
    if (qeqbtv(temp,0)) {
        gcrbtv(dunwho,0);
        v=1;
        if (v == 10000) {
            shocst("","");
        }
        do {
            i++;
            prf("%d. %-18s Level: %-3d Year: %-4d  (%-3d%3d)",i,classptr[dunwho->duncla].clanam,dunwho->dunlev,(dunwho->dunzc*100)+2000,dunwho->dunxc,dunwho->dunyc);
            if (dunwho->dundead >-1) {
                prf(" DEAD: %d day(s) left.",dunwho->dundead);
            }
            prf("\r");
            v=aqnbtv(dunwho);
            if (v == 1) {
                gcrbtv(dunwho,0);
                if (!sameas(temp,dunwho->dunname)) {
                    v=0;
                }
            }
        } while (v == 1);
    }
    prf("\rType BURY [class number] to reset a player.\r");
    dun_msg(dusrnum,CLASEL);
}

long
dun_howgood(   /* how good is an item for combat */
int itptr, int itsta)
{
    long howgood;
    howgood=-1L;
    if (itptr > 1 && itptr < itemsiz) {
        howgood=itsta;
        howgood+=(pitemptr[itptr].pdspe * 10);
        howgood+=(pitemptr[itptr].pddam * 10);
        if (itsta > 100L) {
            howgood=howgood+((itsta-100L) * 100L);
        }
    }
    return(howgood);
}

void
prf_msg(
int msgnum,...)
{
    va_list ap;
    char *p1,*p2,*p3,*p4;

    va_start(ap,msgnum);
    p1=va_arg(ap,char *);
    p2=va_arg(ap,char *);
    p3=va_arg(ap,char *);
    p4=va_arg(ap,char *);
    va_end(ap);

    setmbk(dunmb);
    prf("%s",RED);
    prfmsg(msgnum,p1,p2,p3,p4);
    prf("%s",WHITE);
}

void
dun_msg(
int towho,...)
{
    va_list ap;
    int msgnum;
    char *p1,*p2,*p3,*p4;

    va_start(ap,towho);
    msgnum=va_arg(ap,int);
    p1=va_arg(ap,char *);
    p2=va_arg(ap,char *);
    p3=va_arg(ap,char *);
    p4=va_arg(ap,char *);
    va_end(ap);

    if (towho < monstart && towho > -1) {
        setmbk(dunmb);
        prf("%s***\r%s",WHITE,YELLOW);
        prfmsg(msgnum,p1,p2,p3,p4);
        outprf(towho);
    }
    clrprf();
}

void
dun_hlp(void)   /* print help to user */
{
    if (dusrnum > monstart || dusrnum < 0) {
        return;
    }
    if (hlpmsg >-1) {
        setmbk(dunmb);
        prfmsg(hlpmsg);
        outprf(dusrnum);
        clrprf();
    }
    else {
        prf("WHAT?\r");
        outprf(dusrnum);
        clrprf();
    }
}

int
dun_load(char *pldrm)               /* room caching/loading/flushing */
{

    char index[10];
    stzcpy(index,pldrm,10);
    setbtv(proombb);
    if (acqbtv(&proomptr,index,0)) {
        return(1);
    }
    return(0);
}

void
updcas(void)
{
    setbtv(proombb);
    if (qeqbtv(proomptr.prmin,0)) {
        gcrbtv(NULL,0);
        updbtv(&proomptr);
    }
    else {
        insbtv(&proomptr);
    }
}

void 
dun_clrmap(void)   /* clear player map */
{
    int x;
    if (dusrnum < monstart) { 
        for (x=0; x < 9; x++) {
            stlcpy(mutmap[dusrnum].play_map[x],".........\0",sizeof(mutmap[dusrnum].play_map[x]));
        }
        dun_load(PLYROOM);
        if (proomptr.maint == 1) mutmap[dusrnum].play_map[4][4]='m';
        if (proomptr.trade == 1) mutmap[dusrnum].play_map[4][4]='t';
        if (mutmap[dusrnum].play_map[4][4] == '.') mutmap[dusrnum].play_map[4][4]='#';
    }
}

int dun_ispel(char *parm1)          /* is spell in book? if so,return member */
{

    int i,pflag;
    pflag=-1;
    for (i=0; i<20; i++) {
        if (dunwho->dunspe[i] >-1) {
            if (sameto(parm1,pspelptr[dunwho->dunspe[i]].spenam)) {
                pflag=i;
                i=21;
            }
        }
    }
    return(pflag);
}

int
dun_isply(char *pid)     /* re-written V3.0   EGF 01.23.94 */
{
    PLAYER *dunoth;
    int lev,i,ii,who;

    lev=dunwho->dunzc;
    ii=gethash(lev)->ctr;
    for (i=0; i < ii; i++) {
        who=gethash(lev)->who[i];
        dunoth=getply(who);
        if (sameto(pid,dunoth->dunname) && dunoth->dunaptr.stt == PLAYING) {
            if (dunoth->dunxc == dunwho->dunxc && dunoth->dunyc == dunwho->dunyc) {
                if (!(dunoth->dunaptr.mutflags&INVIS)) {
                    return(who);
                }
            }
        }
    }
    return(-1);
}


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
* is item on hand,if so,return member *
* dunx is the item desc,num is the     *
* number of args in comm line-1       *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
int dun_ihand(
char *dunx,
int num)
{
    int i,pflag,pctr,which;
    char ptemp[255];
    pctr=0;
    pflag=-1;
    which=0;
    if (dmargc > num) which=atoi(dmargv[num]);
    for (i=0; i<10; i++) {
        if (dunwho->dunite[i] >-1) {
            mjcpy(ptemp,sizeof(ptemp),ITEMSCAN.pitnam,strlen(dunx));
            ptemp[strlen(dunx)]='\0';
            if (sameas(ptemp,dunx) && pctr == which) {
                pflag=i;
                i=11;
            }
            else if (sameas(ptemp,dunx)) pctr++;
        }
    }
    if (pflag ==-1) {
        for (i=0; i<10; i++) {
            if (dunwho->dunite[i] >-1) {
                mjcpy(ptemp,sizeof(ptemp),ITEMSCAN.pitnam,strlen(dunx));
                ptemp[strlen(dunx)]='\0';
                if (sameas(ptemp,dunx)) {
                    pflag=i;
                    i=11;
                }
            }
        }
    }
    return(pflag);
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
* is item on ground,if so,return member *
* dunx is item desc,which is # of args   *
* in comm line-1                        *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

int dun_ifloor(
char *dunx,
int which)
{
    int i,pflag,pctr;
    char ptemp[255];
    pctr=0;
    pflag=-1;
    if (dmargc > which) which=atoi(dmargv[which]);
    else which=0;
    for (i=0; i<6; i++) {
        if (proomptr.pitem[i] >-1) {
            mjcpy(ptemp,sizeof(ptemp),pitemptr[proomptr.pitem[i]].pitnam,strlen(dunx));
            ptemp[strlen(dunx)]='\0';
            if (sameas(ptemp,dunx) && pctr == which) {
                pflag=i;
                i=6;
            }
            else if (sameas(ptemp,dunx)) pctr++;
        }
    }
    if (pflag ==-1) {
        for (i=0; i<6; i++) {
            if (proomptr.pitem[i] >-1) {
                mjcpy(ptemp,sizeof(ptemp),pitemptr[proomptr.pitem[i]].pitnam,strlen(dunx));
                ptemp[strlen(dunx)]='\0';
                if (sameas(ptemp,dunx)) {
                    pflag=i;
                    i=11;
                }
            }
        }
    }
    return(pflag);
}

void dun_dam(      /* damage a player from another player */
int pusat,int pusdef, int itemcl)
{
    int pdam,temp;
    PLAYER *dunoth;
    temp=dusrnum;
    dunoth=getply(pusdef);
    dunoth->dunaptr.combat=doptions.comtime;
    dunwho->dunaptr.combat=doptions.comtime;
    //pdam=0;
    if (dunoth->dunhp > 0) {
        pdam=(dunwho->dunstr / 10);
        if (itemcl >-1) {
            if (pitemptr[dunwho->dunite[itemcl]].pitty != ARMOR) {
                pdam=pdam+pitemptr[dunwho->dunite[itemcl]].pddam;
                if (pitemptr[dunwho->dunite[itemcl]].pitty == SWORD && 
                dunwho->dunite[itemcl] == 0) {
                    pdam=pdam-pitemptr[dunwho->dunite[itemcl]].pddam;
                }
            }
            else pdam=pdam+4;
            if (pitemptr[dunwho->dunite[itemcl]].pitty == SWORD) {
                if (dunwho->dunist[itemcl] < 100) {
                    pdam=pdam-((100-dunwho->dunist[itemcl]) / 10);
                }
                if (pdam < 0 ) pdam=0;
                if (dunwho->dunist[itemcl] < 101 && dunwho->dunist[itemcl] > 0) dunwho->dunist[itemcl]-=(short)dun_armor(pusdef);
                if (dunwho->dunist[itemcl] < 0 && dunwho->dunite[itemcl] != 0) {
                    dun_msg(dusrnum,SCRAK,pitemptr[dunwho->dunite[itemcl]].pitnam);
                    prf_msg(HSCRA,dunwho->dunname,pitemptr[dunwho->dunite[itemcl]].pitnam);
                    dun_outdun(PLYROOM,dusrnum,-1,0);
                    dunwho->dunite[itemcl]=0;
                    dunwho->dunist[itemcl]=0;
                }
                if (dunwho->dunist[itemcl] > 100 && dunwho->dunist[itemcl] < 111) {
                    pdam+=(dunwho->dunist[itemcl]-100);
                }
                else if (dunwho->dunist[itemcl] > 110) {
                    dunoth->poison=dunoth->poison+10;
                    if (dunoth->poison > 50) dunoth->poison=50;
                    pdam+=(dunwho->dunist[itemcl]-100);
                }
            }
        }
        pdam-=(dun_armor(pusdef)/3);
        if (dunoth->dunast > 100) pdam-=((dunoth->dunast-100)/2);
        if (itemcl >-1) {
            if (pitemptr[dunwho->dunite[itemcl]].pitty == SWORD) {
                if (dunwho->dunist[itemcl] > 100) {
                    pdam=pdam+((dunwho->dunist[itemcl]-100) * 3);
                }
            }
        }
        else pdam=pdam / 2;
        if (pdam < 0) pdam=0;
        if (pdam > 0) dun_msg(pusdef,DAMAGE,spr("%d",pdam));
        if (pusdef > monstart-1) {
            if (dunoth->dunhp > 10) {
                if (dunoth->dunhp-pdam < 11) {
                    dunoth->dunhp=9;   /* made 9 so retreating is always possible */
                }
                else dunoth->dunhp-=(short)pdam;
            }
            else dunoth->dunhp-=(short)pdam;
        }
        else dunoth->dunhp-=(short)pdam;
        if (dunoth->dunarm > 1) {    /* damage armor */
            if (dunoth->dunast < 101 && dunoth->dunast > 0) {
                if (pdam > 1) dunoth->dunast-=(short)pdam;
                else dunoth->dunast-=2;
            }
            if (dunoth->dunast < 0) {
                dunoth->dunast=0;
                dunoth->dunarm=1;
                dun_msg(pusdef,ACIH);
                prf_msg(HACIH,dunoth->dunname);
                dun_outdun(OTHROOM,-1,pusdef,0);
            }
        }
        if (dunoth->dunhp <=0) {
            dun_kill(pusdef,pusat);
        }
        else {
            
            /* here is the monster combat routine */
            
            if (pusdef > monstart-1 && pusat < nterms && dunoth->dunaptr.pcomba != pusat) {
                if (dunoth->dunaptr.pcomba == -1) {
                    pdam=dusrnum;
                    dusrnum=pusdef;
                    mjcpy(dmargv[0],sizeof(dmargv[0]),"combat",10);
                    mjcpy(dmargv[1],sizeof(dmargv[1]),getply(pusat)->dunname,NAMSIZ);
                    dmargc=2;
                    dunwho=getply(pusdef);
                    dun_comb();
                    dunwho=getply(pdam);
                    dusrnum=pdam;
                }
                else {
                    switch (random(3)) {
                    case 0:
                        pdam=dusrnum;
                        dusrnum=pusdef;
                        dunwho=getply(pusdef);
                        dun_monret(pdam);
                        dusrnum=pdam;
                        dunwho=getply(pdam);
                        //dunoth=getply(pusdef);
                        break;
                    case 1:
                        pdam=dusrnum;
                        dusrnum=pusdef;
                        mjcpy(dmargv[0],sizeof(dmargv[0]),"combat",10);
                        mjcpy(dmargv[1],sizeof(dmargv[1]),getply(pusat)->dunname,NAMSIZ);
                        dmargc=2;
                        dunwho=getply(pusdef);
                        dun_comb();
                        dunwho=getply(pdam);
                        dusrnum=pdam;
                        break;
                    }
                }
            }
        }
    }
    dusrnum=temp;
}

void dun_dam2(   /* damage player->player with special spells */
int pusat, int pusdef, int howmuch, int special)
{
    int damage;
    PLAYER *dunoth;
    dunoth=getply(pusdef);
    dunoth->dunaptr.combat=doptions.comtime;
    dunwho->dunaptr.combat=doptions.comtime;
    damage=howmuch;
    damage=damage+special;
    damage=damage-(dun_armor(pusdef) / 4);
    if (damage < 6) damage=6;
    dun_msg(pusdef,DAMAGE,spr("%d",damage));
    dunoth->dunhp=dunoth->dunhp-(SHORT)damage;
    if (dunoth->dunhp <=0) dun_kill(pusdef,pusat);
    else {
        if (pusdef > monstart-1) {
            if (dunoth->dunaptr.pcomba != dusrnum) {
                damage=dusrnum;
                dusrnum=pusdef;
                dunwho=getply(pusdef);
                dunwho->dunaptr.pcomba=damage;
                prf("%s %ss %s, %s!\r",dunwho->dunname,pmonsptr[dunwho->duncla].montal,pmonsptr[dunwho->duncla].monbat,getply(dunwho->dunaptr.pcomba)->dunname);
                dun_outdun(PLYROOM,-1,-1,4);
                dun_monconf(dusrnum);
                dusrnum=damage;
                dunwho=getply(dusrnum);
            }
            if (dunoth->dunlev > 10) {
                if (proomptr.dark > 0) {
                    proomptr.dark=0;
                    updcas();
                    prf_msg(DARKLI);
                    dun_outdun(PLYROOM,-1,-1,0);
                }
            }
        }
    }
}


/* who died; who got killed */
void dun_kill(       /* kill a player */
int pwhod, int pwhok)
{
    int temp;
    long ion,expbon;
    char what[255];
    PLAYER *dunoth;
    setmem(what,255,0);
    dunoth=getply(pwhod);
    if (pwhok < monstart) stlcat(what,classptr[dunwho->duncla].clanam,sizeof(what));
    mjfmt(what,sizeof(what)," %s has slain ",dunwho->dunname);
    if (pwhod < monstart) stlcat(what,spr("%s ",classptr[dunoth->duncla].clanam),sizeof(what));
    stlcat(what,spr("%s!",dunoth->dunname),sizeof(what));
    dun_telm(what);
    dun_msg(pwhod,HKILL,dunwho->dunname);
    dun_msg(pwhod,YOUDEAD);
    remchhash(pwhok);
    if (pwhod != pwhok) {
        ion=0;
        if (dunoth->spcomp > 0) ion=(dunoth->spcomp / 2);
        if (ion < 0) ion=0;
        if (dunoth->dunzc == 79 && pwhod > monstart) {
            if (getply(monstart)->dunaptr.stt == PLAYING) {
                setmem(what,255,0);
                if (dunoth->dunyc > getply(monstart)->dunyc) stlcat(what,"south-",sizeof(what));
                else if (dunoth->dunyc < getply(monstart)->dunyc) stlcat(what,"north-",sizeof(what));
                if (dunoth->dunxc > getply(monstart)->dunxc) stlcat(what,"west-",sizeof(what));
                else if (dunoth->dunxc < getply(monstart)->dunxc) stlcat(what,"east-",sizeof(what));
                if (strlen(what) > 0) {
                    what[strlen(what)-1]='\0';
                    prf_msg(WHRSAT,dunoth->dunname,dunwho->dunname,what);
                    dun_outdun(PLYROOM,-1,-1,0);
                }
            }
        }
        prf_msg(YSLAY,dunoth->dunname);
        expbon=dunoth->dunscr/15;
        if (expbon > doptions.maxplp && pwhod < monstart) {
            expbon=doptions.maxplp;
        }
        prf_msg(YEXPI,spr("%ld",expbon));
        prf_msg(YCOLL,spr("%ld",dunoth->dungold),spr("%ld",ion));
        dun_outply(pwhok);
        dunwho->dunscr+=expbon;
        if (pwhod < monstart || pwhok < monstart) dunwho->dungold+=dunoth->dungold;
        dunwho->spcomp+=ion;
        if (pwhok > monstart-1) {
            if (dunwho->dunscr > (dunwho->dunlev * 10000)) dun_levinc(pwhok);
        }
        else {
            if (dunwho->dunlev < MAXPLEVL) {
                if (dunwho->dunscr >=levelptr[dunwho->duncla].reqexp[dunwho->dunlev-1]) dun_levinc(pwhok);
            }
            else {
                if (dunwho->dunscr >=(levelptr[dunwho->duncla].reqexp[MAXPLEVL-1]) * (dunwho->dunlev-MAXPLEVL+1)) dun_levinc(pwhok);
            }
        }
    }
    dunoth->dunhp=0;
    temp=dusrnum;
    dunwho=getply(pwhod);
    dusrnum=pwhod;
    dun_dispell();
    dunwho=getply(temp);
    dusrnum=temp;
    dunoth->dunaptr.combat=-1;
    fade2blk(pwhod);
}

void
dun_levinc(int pwho)
{
    int i,t,new_lev;
    LEVEL *levptr;

    if (pwho < monstart) {   /* increase a player's level */
        dun_msg(pwho,LEVINC);
        new_lev=dunwho->dunlev-1;
        t=0;
        if (new_lev > MAXPLEVL-1) {
            new_lev=MAXPLEVL-1;
            t=1;
        }
        levptr=&levelptr[dunwho->duncla];
        dunwho->dunstr += (SHORT)levptr->strinc[new_lev];
        dunwho->dunint += (SHORT)levptr->intinc[new_lev];
        dunwho->dunwis += (SHORT)levptr->wisinc[new_lev];
        dunwho->dundex += (SHORT)levptr->dexinc[new_lev];
        dunwho->duncon += (SHORT)levptr->coninc[new_lev];
        dunwho->duncha += (SHORT)levptr->chainc[new_lev];
        dunwho->maxhp  += (SHORT)levptr->mhpinc[new_lev];
        dunwho->dunhp  += (SHORT)levptr->mhpinc[new_lev];
        if (levptr->mspell[new_lev] >-1 && t == 0) {
            for (i=0; i < sizspell; i++) {
                if (dunwho->dunspe[i] ==-1) {
                    dunwho->dunspe[i] = (SHORT) levptr->mspell[new_lev];
                    dun_msg(dusrnum,GRSP,pspelptr[levptr->mspell[new_lev]].spenam);
                    break;
                }
            }
        }
        dunwho->dunlev++;
    }
    else {    /* increase a monster's level */
        if (dunwho->dunlev > 3) {
            dunwho->dunlev++;
            dunwho->dunstr+=2;
            dunwho->dunint+=2;
            dunwho->dunwis+=2;
            dunwho->dundex+=2;
            dunwho->duncon+=2;
            dunwho->duncha+=2;
            dunwho->maxhp+=10;
            dunwho->dunhp=dunwho->maxhp;
        }
    }
}

void dun_outply(int dunm)   /* special dungeon prf() command */
{


    if (dunm < nterms && dunm >-1) {
        btuxmt(dunm,spr("%s***\r",WHITE));
        outprf(dunm);
    }
    clrprf();
}

void dun_outdun(  /* special out message function */
char dunroom[],
int exp1, int exp2, int noise)
{
    int i;
    char droom[10];
    PLAYER *dunoth;
    mjcpy(droom,sizeof(droom),dunroom,10);
    for (i=0; i < nterms; i++) {
        if (getply(i)->dunaptr.stt == PLAYING && i != exp1 && i != exp2) {
            dunoth=getply(i);
            if (sameas(droom,OTHROOM)) {
                BTXLIT(btuxmt,i,"***\r");
                outprf(i);
            }
        }
    }
    clrprf();
    dun_noise(droom,noise);
}

void dun_noise(   /* dungeon out noise function */
char dunroom[],
int noise)
{
    char temp[40],howfar[10],howloud[10],droom[10];
    int i,flag,xx,yy,zz;
    int effect[]={0,METAL,DEATH,FOOTSTEP,YELLSCR,BATTLE,MYCRASH,
    THUMP,MUMBLE,EXPLODE};
    PLAYER *dunoth;
    if (noise > 0) {
        mjcpy(droom,sizeof(droom),dunroom,10);
        xx=atoi(spr("%c%c%c",droom[0],droom[1],droom[2]));
        yy=atoi(spr("%c%c%c",droom[3],droom[4],droom[5]));
        zz=atoi(spr("%c%c%c",droom[6],droom[7],droom[8]));
        for (i=0; i<nterms; i++) {
            if (getply(i)->dunaptr.stt == PLAYING) {
                dunoth=getply(i);
                if (!sameas(droom,OTHROOM)) {
                    flag=abs(xx-dunoth->dunxc);
                    flag=flag+abs(yy-dunoth->dunyc);
                    if (flag <=doptions.range && zz == dunoth->dunzc) {
                        setmem(temp,40,0);
                        if (yy-dunoth->dunyc < 0) stlcat(temp,"south",sizeof(temp));
                        else if (yy-dunoth->dunyc > 0) stlcat(temp,"north",sizeof(temp));
                        if (!sameas(temp,"")) stlcat(temp,"-",sizeof(temp));
                        if (xx-dunoth->dunxc < 0) stlcat(temp,"west",sizeof(temp));
                        else if (xx-dunoth->dunxc > 0) stlcat(temp,"east",sizeof(temp));
                        if (strlen(temp) < 7) temp[5]='\0';
                        setmem(howfar,10,0);
                        setmem(howloud,10,0);
                        if (flag < doptions.range/2) {
                            stlcpy(howfar,"",sizeof(howfar));
                            stlcpy(howloud,"loud",sizeof(howloud));
                        }
                        else {
                            stlcpy(howfar," far",sizeof(howfar));
                            stlcpy(howloud,"faint",sizeof(howloud));
                        }
                        if (!(dunoth->dunaptr.mutflags&DEAF)) {
                            dun_msg(i,effect[noise],howloud,howfar,temp);
                        }
                    }
                }
            }
        }
    }
}

void
dun_timer(void)   /* dungeon master player timing function */
{
    int i,cost;
    struct pspelrec *dspell;
    PLAYER *dunoth;
    if (doptions.dunclean == 0) {
        for (i=0; i<nterms; i++) {    /* user activities */
            if (getply(i)->dunaptr.stt == PLAYING) {
                dunoth=getply(i);
                if (((long)dunoth->dunaptr.totwt > (long)((long)doptions.mxwgt*(long)dunoth->dunstr)) &&
                     dunoth->dunstr < 60) {
                    if (!(dunoth->dunaptr.mutflags&ENCUMD)) {
                        dunoth->dunaptr.mutflags|=ENCUMD;
                        dun_msg(i,ENCUMB);
                    }
                }
                else {
                    if (dunoth->dunaptr.mutflags&ENCUMD) {
                        dunoth->dunaptr.mutflags&=~ENCUMD;
                        prf("***\rYou regain your strength.\r");
                        dun_outply(i);
                    }
                }
                /* subract time from spell memorization */
                if (dunoth->dunaptr.dunrsp >-1 && dunoth->dunaptr.dunmsp > 0) {
                    dunoth->dunaptr.dunmsp=dunoth->dunaptr.dunmsp-DUNTIMER;
                    if (dunoth->dunaptr.dunmsp < 1) {
                        dunoth->dunaptr.dunmsp=0;
                        dun_msg(i,FINMEM,pspelptr[dunoth->dunaptr.dunrsp].spenam);
                    }
                }
                if (dunoth->dunaptr.lespe > 0) {
                    dunoth->dunaptr.lespe-=DUNTIMER;
                    if (dunoth->dunaptr.lespe <=0) {
                        dunoth->dunaptr.lespe=0;
                        dspell=&pspelptr[dunoth->dunaptr.dunrsp];
                        dun_msg(i,SPEOVE,dspell->spenam);
                        dunwho=getply(i);
                        dusrnum=i;
                        (*(dspell->dispel))();
                    }
                    else {
                        dspell=&pspelptr[dunoth->dunaptr.dunrsp];
                        if (i < monstart) {
                            dunoth->spcomp-=(dspell->durcost * DUNTIMER);
                        }
                        if (dunoth->spcomp < 1) {
                            usrnum=-1;
                            dunoth->spcomp=0;
                            dun_msg(i,NOION);
                            dunwho=getply(i);
                            dusrnum=i;
                            (*(dspell->dispel))();
                            dunoth->dunaptr.lespe=0;
                        }
                    }
                }
                if (dunoth->dunaptr.combat > 0) dunoth->dunaptr.combat-=DUNTIMER;
                if (i < monstart) {
                    if (dunoth->poison > 0) {
                        dun_msg(i,UPOIS);
                        cost=dunoth->poison;
                        cost=cost-(dunoth->duncon / 100);
                        if (cost < 2) cost=2;
                        dunoth->dunhp-= (SHORT)cost;
                        if (dunoth->dunhp < 1) {
                            dunoth->dunhp=1;
                        }
                        dunoth->poison--;
                        if (dunoth->dunhp < 15) {
                            dun_msg(i,ILLS);
                            if (dunoth->dunhp < 1) {
                                dun_msg(i,POKY);
                            }
                        }
                        if (dunoth->poison <=0) {
                            dunoth->poison=0;
                            dun_msg(i,POWO);
                        }
                    }
                    if (dunoth->dunhp < 1) {
                        dun_dispell();
                        dun_msg(i,YOUDEAD);
                        fade2blk(i);
                    }
                }
            }
        }
    }
    rtkick(DUNTIMER,dun_timer);
}

void
dun_timer2(void)  /* dungeon rtkick routine 2 */
{
    int i;
    long amount;
    if (doptions.dunclean == 0) {
        for (i=0; i<nterms; i++) {    /* user activities */
            if (getply(i)->dunaptr.stt == PLAYING) {
                dunwho=getply(i);
                dusrnum=i;
                if (dunwho->dunaptr.exhaust > 0) {
                    dunwho->dunaptr.exhaust=dunwho->dunaptr.exhaust-dunwho->duncon;
                    if (dunwho->dunaptr.exhaust < 0) dunwho->dunaptr.exhaust=0;
                }
                // reduced it just a little june 3/93 EGF
                amount=classptr[dunwho->duncla].ioncon*(dunwho->dunlev/2);
                if (amount > 10000) {
                    amount=10000;
                }
                dunwho->spcomp-=amount;
                if (dunwho->spcomp < 1) {
                    dunwho->spcomp=0;
                    dun_msg(dusrnum,NOILE);
                    dunwho->dunhp-=dunwho->dunlev;
                    if (dunwho->dunhp < 1) dun_msg(dusrnum,DISTA);
                }
                if (dunwho->dunhp < 1) fade2blk(dusrnum);
            }
        }
    }
    rtkick(DUNTIME2,dun_timer2);
}


void
dun_regni(void)
{
    int rndit;
    setbtv(proombb);
    key4.z= (SHORT)dun_rand(79);
    key4.maxz= (SHORT)dun_rand(maxrooms[key4.z]);
    acqbtv(&proomptr,&key4,3);
    if (proomptr.pitem[0] == -1) {
        rndit=dun_rand(regenptr.regen_size);
        proomptr.pitem[0]= (SHORT)regenptr.regen_ptr[rndit];
        proomptr.pitst[0]= (SHORT)regenptr.regen_stat[rndit];
        updbtv(&proomptr);
        prf_msg(ITAP,pitemptr[proomptr.pitem[0]].pitnam);
        dun_outdun(proomptr.prmin,-1,-1,0);
    }
    rtkick(DUNTIME3,dun_regni);
}

void
dun_monbait(void)   /* monster bait routine */
{
    int size_table,ctr,pick,flag,zz,ii;
    PLAYER *dunoth;
    size_table=0;
    for (ctr=0; ctr < nterms; ctr++) {
        if (getply(ctr)->dunaptr.stt == PLAYING) {
            tableptr[size_table].table=ctr;
            size_table++;
        }
    }
    if (size_table > 0) {
        pick=dun_rand(size_table);
        dunoth=getply(tableptr[pick].table);
        flag=0;
        for (ctr=0; ctr < 10; ctr++) {
            if (dunoth->dunite[ctr] == BAIT) {
                flag=1;
                ctr=10;
            }
        }
        if (flag == 1) {
            for (ctr=monstart+1; ctr < maxcreat; ctr++) {
                if (getply(ctr)->dunaptr.stt == PLAYING) {
                    if (getply(ctr)->dunzc == dunoth->dunzc) {
                        if (getply(ctr)->dunaptr.pcomba ==-1) {
                            prf_msg(HEWPORT,getply(ctr)->dunname);
                            dun_outdun(dun_getrm(getply(ctr)->dunxc,
                            getply(ctr)->dunyc,getply(ctr)->dunzc),-1,-1,0);

                            remhash(ctr);  /* remove hash v3.0 */

                            getply(ctr)->dunxc=dunoth->dunxc;
                            getply(ctr)->dunyc=dunoth->dunyc;

                            /* monster bait hashing v3.0 */

                            zz=getply(ctr)->dunzc;
                            ii=newhash(zz);
                            gethash(zz)->x[ii]=getply(ctr)->dunxc;
                            gethash(zz)->y[ii]=getply(ctr)->dunyc;
                            gethash(zz)->who[ii]=ctr;

                            prf_msg(HECPORT,getply(ctr)->dunname);
                            dun_outdun(OTHROOM,-1,-1,0);
                            if (!(dunoth->dunaptr.mutflags&INVIS)) {
                                prf_msg(GIMBAIT,getply(ctr)->dunname,dunoth->dunname);
                                dun_outdun(OTHROOM,-1,-1,0);
                                getply(ctr)->dunaptr.pcomba=tableptr[pick].table;
                                addcomhash(ctr);
                            }
                            ctr=maxcreat;
                        }
                    }
                }
            }
        }
    }
    rtkick(DUNTIME4,dun_monbait);
}

int dun_armor(int plynum)   /* whats a players armor class? */
{
    int dunmor;
    PLAYER *dunoth;
    dunoth=getply(plynum);
    dunmor=0;
    if (dunoth->dunarm >-1) {
        dunmor=dunmor+pitemptr[dunoth->dunarm].pddam;  /* add protection */
        dunmor=dunmor-((100-dunoth->dunast)/10);     /*-armor damage */
        if (dunmor < 0) dunmor=0;
        if (dunoth->dunast > 100) {
            dunmor=dunmor+dunoth->dunast-100;            /* add magic   */
            dunmor=dunmor+pitemptr[dunoth->dunarm].pdspe;  /* add special */
        }
    }
    dunmor=dunmor+(dunoth->dundex / 10);  /* add dexterity */
    return(dunmor);
}

void dun_spre(void)     /* print ready spell,and memorized status */
{
    if (dunwho->dunaptr.dunrsp ==-1) {
        prf("No spell memorized.");
    }
    else {
        prf("%s: ",pspelptr[dunwho->dunaptr.dunrsp].spenam);
        if (dunwho->dunaptr.dunmsp < 1 && dunwho->dunaptr.lespe > 0) prf("CASTED.");
        else if (dunwho->dunaptr.dunmsp < 1 && dunwho->dunaptr.lespe == 0) prf("READY.");
        else prf("(memorizing %d)",dunwho->dunaptr.dunmsp);
    }
    prf("\r");
}

void
fade2blk(int parm1)  /* make player fade away */
{
    int i,ctr;
    PLAYER *dunoth;

    dunoth=getply(parm1);
    dun_load(OTHROOM);
    dunoth->dunite[9]=dunoth->dunarm;
    dunoth->dunist[9]=dunoth->dunast;
    dunoth->dunite[8]=2;
    dunoth->dunist[8]=dunoth->duncla;
    dunoth->dunaptr.summon=0;
    if (parm1 < monstart) {
        ctr=dusrnum;
        dusrnum=parm1;
        dunwho=getply(dusrnum);
        dun_dispell();
        dusrnum=ctr;
        dunwho=getply(dusrnum);
        dunoth->dunist[8]=111;
    }
    for (i=0; i<10; i++) {
        if (dunoth->dunite[i] > 1) {
            for (ctr=0; ctr<6; ctr++) {
                if (proomptr.pitem[ctr] ==-1) {
                    prf("\r%s%s is falling from %s's body!\r***",dun_aoran(pitemptr[dunoth->dunite[i]].pitnam,0),pitemptr[dunoth->dunite[i]].pitnam,dunoth->dunname);
                    proomptr.pitem[ctr]=dunoth->dunite[i];
                    proomptr.pitst[ctr]=dunoth->dunist[i];
                    ctr=6;
                }
            }
        }
    }
    prf_msg(CRUMB,dunoth->dunname);
    dun_outdun(OTHROOM,-1,-1,0);
    updcas();
    for (i=0; i < maxcreat; i++) {
        if (getply(i)->dunaptr.stt == PLAYING) {
            if (getply(i)->dunaptr.pcomba == parm1) {
                getply(i)->dunaptr.pcomba=-1;
                if (i > (monstart-1)) {
                    dun_monconf(i);
                }
            }
        }
    }
    if (parm1 > monstart-1) {
        getply(parm1)->dunaptr.stt=0;
        if (parm1 > monstart) {
            mons2egg(parm1);
        }
    }
    else {
        if (gpoll == parm1) {
            stop_polling(gpoll);
            gpoll=-1;
            getply(parm1)->dunaptr.stt=SELCLASS;
            for (ctr=0; ctr < nterms; ctr++) {
                if (getply(ctr)->dunaptr.stt == PLAYING) {
                    gpoll=ctr;
                    begin_polling(gpoll,monspoll);
                    ctr=nterms;
                }
            }
        }
        dun_plyrem(parm1);
    }
}

int dun_getdir(char dir[])   /* convert a direction input to a number */
{
    int flag;

    flag=-1;
    if (dir[0] == 'n') flag=0;
    else if (dir[0] == 's') flag=1;
    else if (dir[0] == 'e') flag=2;
    else if (dir[0] == 'w') flag=3;

    return(flag);
}

void dun_log( /* logging utilities for events */
char *who, char *log,
long stat)
{
    char logr[100];
    int i,flag;
    PLAYER *dunoth;
    if (!sameas(who,"Village Shop")) {
        mjcpy(logr,sizeof(logr),log,100);
        if (sameas(log,"POST")) {
            mjfmt(logr,sizeof(logr),"%ld Riblets have been added to your bank balance.",stat);
        }
        flag=0;
        for (i=0; i<monstart; i++) {
            if (getply(i)->dunaptr.stt == PLAYING) {
                dunoth=getply(i);
                if (sameas(dunoth->dunname,who)) {
                    if (sameas(log,"POST")) {
                        dunoth->dungold=dunoth->dungold+stat;
                    }
                    prf("%s\r",logr);
                    dun_outply(i);
                    flag=1;
                    i=monstart;
                }
            }
        }
        if (flag == 0 && stat !=-10) {
            mjcpy(mlogptr.logind,sizeof(mlogptr.logind),who,NAMSIZ);
            mjcpy(mlogptr.logdes,sizeof(mlogptr.logdes),logr,100);
            mlogptr.logstat=stat;
            setbtv(plogbb);
            insbtv(&mlogptr);
            if (sameas(log,"POST")) {
                mjcpy(mlogptr.logdes,sizeof(mlogptr.logdes),"POST",100);
                insbtv(&mlogptr);
            }
        }
    }
}

void dun_flulog(void)   /* flush a log */
{
    char temp_name[NAMSIZ];
    setmem(temp_name,NAMSIZ,0);
    stlcpy(temp_name,uacoff(usrnum)->userid,sizeof(temp_name));
    setbtv(plogbb);
    if (qeqbtv(temp_name,0)) {
        dun_msg(usrnum,LOGR);
        setbtv(plogbb);
        do {
            gcrbtv(&mlogptr,0);
            if (sameas(mlogptr.logind,temp_name)) {
                if (sameas(mlogptr.logdes,"POST")) {
                    dunwho->dungold=dunwho->dungold+mlogptr.logstat;
                }
                else {
                    prf("%s\r",mlogptr.logdes);
                }
                delbtv();
            }
            else break;
        } while(qnxbtv());
        outprf(dusrnum);
        clrprf();
    }
}

int dun_rand(int number)    /* generate a random number */
{
    int retval;

    retval=0;
    if (number > 0) {
        retval=random(number);
    }
    return(retval);
}

int dun_chkhit(    /* did player manage to hit other player */
int who, int itmem)
{
    int retval,combo;
    PLAYER *dunoth;
    dunoth=getply(who);
    combo=dunoth->dundex-dunwho->dundex;
    if (combo < 10 && combo > 0) retval=dun_rand(6);
    else retval=1;
    if (retval > 2) retval=1;
    if (dunwho->dunist[itmem] > 100) retval=1; /* hit if magical weopon */
    if (dusrnum > monstart-1) retval=1; /* hit if monster */
    return(retval);
}

void 
dun_creusr(void)  /* create new player-all classes put on file */
{
    int i;
    setbtv(pplybb);
    for (i=0; i<MAXCLASS; i++) {
        dun_resply(i);
        mjcpy(dunglb.dunname,sizeof(dunglb.dunname),uacoff(usrnum)->userid,NAMSIZ);
        insbtv(&dunglb);
    }
}

void dun_resply(int wclass)   /* reset a player */
{
    int ii;

    dunglb.duncla= (SHORT)wclass;
    dunglb.dunstr= (SHORT)classptr[dunglb.duncla].cminstr;
    dunglb.dunint= (SHORT)classptr[dunglb.duncla].cminint;
    dunglb.dunwis= (SHORT)classptr[dunglb.duncla].cminwis;
    dunglb.dundex= (SHORT)classptr[dunglb.duncla].cmindex;
    dunglb.duncon= (SHORT)classptr[dunglb.duncla].cmincon;
    dunglb.duncha= (SHORT)classptr[dunglb.duncla].cmincha;
    dunglb.dunhp= (SHORT)classptr[dunglb.duncla].maxchp;
    dunglb.dunxc=0;                             /* x location          */
    dunglb.dunyc=0;                             /* y location          */
    dunglb.dunzc=0;                             /* z location          */
    dunglb.dunlev=1;                            /* level               */
    dunglb.dunscr=0;                            /* score               */
    dunglb.maxhp=dunglb.dunhp;                  /* maximum hp's        */
    dunglb.dunarm=-1;                           /* wearing armor       */
    dunglb.dunast=-1;                           /* armor stat          */
    for (ii=0; ii<10; ii++) {
        dunglb.dunite[ii]=-1;                   /* clear items         */
        dunglb.dunist[ii]=-1;                   /* item statistic      */
    }
    for (ii=0; ii<20; ii++) {
        dunglb.dunspe[ii]=-1;                   /* set spells          */
    }
    dunglb.dungold=0;                           /* gold riblets        */
    dunglb.spcomp=30000;                        /* spell ions          */
    dunglb.dundead=-1;                          /* player dead flag    */
    dunglb.poison=0;                            /* player not poisoned */
}

int dun_chklight(int who)  /* check if other players have light source */
{
    int i;
    PLAYER *dunoth;

    who=0;
    for (i=0; i < nterms; i++) {
        if (getply(i)->dunaptr.stt == PLAYING) {
            dunoth=getply(i);
            if (dunwho->dunxc == dunoth->dunxc && dunwho->dunyc == dunoth->dunyc && dunwho->dunzc == dunoth->dunzc) {
                if (dunoth->dunaptr.mutflags&LIGHT) {
                    who=1;
                    i=nterms;
                }
            }
        }
    }
    return(who);
}

void dun_chknlig(void)   /* check if player entered has light source */
{
    if (dunwho->dunaptr.mutflags&LIGHT) {
        prf_msg(LIGHTR,dunwho->dunname);
        dun_outdun(PLYROOM,dusrnum,-1,0);
    }
}

int dun_dark(int where)  /* is room dark? */
{
    where=0;
    if (proomptr.dark > 0) {
        if (dun_chklight(0) == 0) {
            where=1;
        }
    }

    return(where);
}

void dun_crm(  /* create a room */
int dunx,int duny,int dunz)
{
    int i,flag;
    int dundir[4]={0,0,0,0};
    char *desc[]={
        "You see rubble everywhere.",
        "Crumbling buildings surround you.",
        "You're in an abandoned building.",
        "The two moons are rising above.",
        "You hear volcanoes erupt in the distance.",
        "You feel a cold breeze.",
        "Graffiti lines the city walls.",
        "Relics of the war line the streets.",
        "Broken lamp posts line the streets.",
        "The street is cracked here.",
        "You're in a wrecked building.",
        "An old hydro line has fallen here.",
        "Broken glass covers the road.",
        "The wind is whistling through open windows.",
        "An eerie calm settles in the distance.",
    };
    for (i=0; i<4; i++) {
        flag=1;
        if (i == 1 || i == 3) flag=-1;
        dundir[i]=0;
        if (dun_load(dun_getrm(dunx+genx[i],duny+geny[i],dunz+genz[i])) == 1) {
            if (proomptr.prmdir[i+flag] == 0) {
                proomptr.prmdir[i+flag]=1;
                updcas();
                dundir[i]=1;
                prf_msg(NEXIT,gendir[i+flag]);
                dun_outdun(dun_getrm(dunx+genx[i],duny+geny[i],dunz+genz[i]),-1,-1,0);
            }
        }
    }
    flag=0;
    if (dun_load(dun_getrm(dunx,duny,dunz)) == 0) {
        mjcpy(proomptr.prmin,sizeof(proomptr.prmin),dun_getrm(dunx,duny,dunz),10);
        proomptr.prmst=0;
        proomptr.trade=0;
        proomptr.maint=0;
        proomptr.dark=0;
        setmem(proomptr.portal,10,0);
        for (i=0; i<4; i++) {
            proomptr.prmdir[i]= (SHORT)dundir[i];
        }
        for (i=0; i<6; i++) {
            proomptr.pitem[i]=-1;
            proomptr.pitst[i]=-1;
        }
        mjcpy(proomptr.bared,sizeof(proomptr.bared),"",NAMSIZ);
        setmem(proomptr.sign,50,0);
        stlcat(proomptr.sign,desc[dun_rand(sizeof(desc)/sizeof(*desc))],sizeof(proomptr.sign));
        flag=1;
    }
    else {
        for (i=0; i<4; i++) {
            if (dundir[i] == 1) {
                proomptr.prmdir[i]=1;
            }
        }
    }
    updcas();
    if (flag > 0) {
        if (dun_rand(6) == 0) {
            dun_sale(proomptr.prmin);
            if (dun_rand(6) == 0) {
                setmem(proomptr.sign,50,0);
                stlcat(proomptr.sign,"City Trading Centre",sizeof(proomptr.sign));
                proomptr.trade=1;
                updcas();
                setbtv(psalebb);
                if (qeqbtv(&proomptr.prmin,0)) {
                    gcrbtv(&psaleptr,0);
                    psaleptr.cash=999999999L;
                    psaleptr.taxrate=doptions.startax;
                    psaleptr.sellval=doptions.inisell;
                    psaleptr.security=99999999L;
                    mjcpy(psaleptr.namind,sizeof(psaleptr.namind),"Village Shop",NAMSIZ);
                    updbtv(&psaleptr);
                }
            }
        }
        else {
            if (dun_rand(6) == 0) {
                setmem(proomptr.sign,50,0);
                stlcat(proomptr.sign,"You're in a maintenance shop.",sizeof(proomptr.sign));
                proomptr.maint=1;
                updcas();
            }
        }
    }
}

void 
dun_iniply(void)   /* initialize a player */
{
    int i;
    if (uacoff(usrnum)->sex == 'M') dunwho->dunaptr.plysex=0;
    else dunwho->dunaptr.plysex=1;
    setmbk(dunmb);
    dunwho->dunaptr.exhaust=0;
    dunwho->dunaptr.pcomba=-1;
    dunwho->dunaptr.totwt=0;
    for (i=0; i<10; i++) {
        if (dunwho->dunite[i] >-1) {
            dunwho->dunaptr.totwt=dunwho->dunaptr.totwt+pitemptr[dunwho->dunite[i]].wieght;
        }
    }
    for (i=0; i < 3; i++) {
        setmem(dunwho->dunaptr.dlmargv[i],20,0);
    }
    dunwho->dunaptr.mutflags=BLURB;
    dunwho->dunaptr.lespe=0;             /* no spells active    */
    dunwho->dunaptr.dunrsp=-1;           /* set no spells ready */
    dunwho->dunaptr.dunmsp=-1;           /* memorize timer      */
    dunwho->dunaptr.summon=0;            /* not able to summon  */
    dunwho->dunaptr.combat=0;            /* combat flag         */
    
    /* v3.00 player hashing */
    
    i=newhash(dunwho->dunzc);
    gethash(dunwho->dunzc)->x[i]=dunwho->dunxc;
    gethash(dunwho->dunzc)->y[i]=dunwho->dunyc;
    gethash(dunwho->dunzc)->who[i]=dusrnum;
    
}

void
dun_saveply(void)   /* save a player to disk */
{
    int i,flag;
    PLAYER duntemp;
    plyexits(dusrnum);
    if (dunwho->dunaptr.lespe > 0) dun_dispell();
    setbtv(pplybb);
    if (qeqbtv(dunwho->dunname,0)) {
        flag=0;
        do {
            gcrbtv(&duntemp,0);
            if (duntemp.duncla == dunwho->duncla) {
                flag=1;
            }
            else {
                if (aqnbtv(&duntemp) == 0) flag=1;
                else gcrbtv(&duntemp,0);
            }
        } while (flag == 0);
        updbtv(dunwho);
    }
    else shocst("MUTANT ERROR","MUTANTS->CANT SAVE PLAYER");
    dunwho->dunaptr.pcomba=-1;
    setbtv(pplybb);
    for (i=0; i < maxcreat; i++) {
        if (getply(i)->dunaptr.pcomba == dusrnum) {
            getply(i)->dunaptr.pcomba=-1;
            if (i > (monstart-1)) {
                dun_monconf(i);
            }
        }
    }
}

void dun_sale(char area[])  /* make area sellable */
{
    int i,x,y,z;

    if (dun_load(area) == 1) {
        mjcpy(psaleptr.rmind,sizeof(psaleptr.rmind),area,10);
        mjcpy(psaleptr.namind,sizeof(psaleptr.namind),"FOR SALE",NAMSIZ);
        for (i=0; i<20; i++) {
            psaleptr.itsale[i]=-1;
            psaleptr.itstat[i]=-1;
        }
        psaleptr.markup=doptions.stormu;
        psaleptr.markdown=doptions.stormd;
        psaleptr.cash=0;
        z=atoi(spr("%c%c",area[7],area[8]));
        z++;
        psaleptr.taxrate=doptions.startax * (long)z;
        psaleptr.security=0;
        psaleptr.sellval=doptions.inisell * (atoi(spr("%c%c",area[7],area[8]))+1);
        setbtv(psalebb);
        if (qeqbtv(area,0) == 0) {
            insbtv(&psaleptr);
            dun_load(area);
            setmem(proomptr.sign,50,0);
            mjfmt(proomptr.sign,sizeof(proomptr.sign),"A sign reads: FOR SALE $ %ld",psaleptr.sellval);
            proomptr.trade=2;
            for (i=0; i<4; i++) {
                if (proomptr.prmdir[i] == 1) {
                    proomptr.prmdir[i]=10;
                    updcas();
                    x=atoi(spr("%c%c%c",proomptr.prmin[0],proomptr.prmin[1],proomptr.prmin[2]));
                    y=atoi(spr("%c%c%c",proomptr.prmin[3],proomptr.prmin[4],proomptr.prmin[5]));
                    z=atoi(spr("%c%c%c",proomptr.prmin[6],proomptr.prmin[7],proomptr.prmin[8]));
                    dun_load(dun_getrm(x+genx[i],y+geny[i],z+genz[i]));
                    if (i == 1 || i == 3) proomptr.prmdir[i-1]=10;
                    else proomptr.prmdir[i+1]=10;
                    updcas();
                    dun_load(dun_getrm(x,y,z));
                }
            }
            updcas();
        }
    }
}

void
dun_plyrem(int who)   /* reset a player on file */
{
    int flag,i;
    PLAYER *dunoth,duntemp;

    dunoth=getply(who);
    plyexits(who);
    setbtv(pplybb);
    if (qeqbtv(dunoth->dunname,0)) {
        flag=0;
        do {
            gcrbtv(&duntemp,0);
            if (duntemp.duncla == dunoth->duncla) break;
            else {
                if (aqnbtv(&duntemp) == 0) break;
                else gcrbtv(&duntemp,0);
            }
        } while (flag == 0);
    }
    dunoth->dungold=0;
    dunoth->spcomp=0;
    dunoth->poison=0;
    dunoth->dundead=dunoth->dunlev;
    for (i=0; i<10; i++) {
        dunoth->dunite[i]=-1;
        dunoth->dunist[i]=-1;
    }
    dunoth->dunarm=-1;
    dunoth->dunast=-1;
    dunoth->dunhp=dunoth->maxhp;
    updbtv(dunoth);
    getply(who)->dunaptr.stt=SELCLASS;
}

void dun_punusr(void)     /* punish a user */
{
    char temp[200];
    dunwho->dunstr-= (SHORT)doptions.penpl;
    dunwho->dundex-= (SHORT)doptions.penpl;
    dunwho->duncon-= (SHORT)doptions.penpl;
    dunwho->dunint-= (SHORT)doptions.penpl;
    dunwho->dunwis-= (SHORT)doptions.penpl;
    dunwho->duncha-= (SHORT)doptions.penpl;
    if (dunwho->dunstr < 0) dunwho->dunstr=0;
    if (dunwho->dunint < 0) dunwho->dunint=0;
    if (dunwho->dunwis < 0) dunwho->dunwis=0;
    if (dunwho->dundex < 0) dunwho->dundex=0;
    if (dunwho->duncon < 0) dunwho->duncon=0;
    if (dunwho->duncha < 0) dunwho->duncha=0;
    setmem(temp,200,0);
    mjfmt(temp,sizeof(temp),"Your %s has been punished for exiting the last battle! (%d points per stat lost)",
    classptr[dunwho->duncla].clanam,doptions.penpl);
    dun_log(dunwho->dunname,temp,0);
}

void dun_telm(char *what)  /* send message to all users in game */
{
    int i;

    prf("***\rTelepathic Blurb: %s\r",what);
    for (i=0; i<monstart; i++) {
        if (getply(i)->dunaptr.stt == PLAYING && i != dusrnum) {
            if (getply(i)->dunaptr.mutflags&BLURB) {
                outprf(i);
            }
        }
    }
    clrprf();
}


void dun_mapit(int x,int y)   /* update map */
{
    int xx,yy;

    if (dusrnum < monstart) {
        if (x == 1) {
            for (xx=0; xx<8; xx++) {
                for (yy=0; yy<9; yy++) {
                    mutmap[dusrnum].play_map[xx][yy]=mutmap[dusrnum].play_map[xx+1][yy];
                    if (xx == 0) {
                        mutmap[dusrnum].play_map[8][yy]='.';
                    }
                }
            }
        }
        else if (x ==-1) {
            for (xx=8; xx>0; xx--) {
                for (yy=0; yy<9; yy++) {
                    mutmap[dusrnum].play_map[xx][yy]=mutmap[dusrnum].play_map[xx-1][yy];
                    if (xx == 8) {
                        mutmap[dusrnum].play_map[0][yy]='.';
                    }
                }
            }
        }
        if (y == 1) {
            for (yy=8; yy>0; yy--) {
                for (xx=0; xx<9; xx++) {
                    mutmap[dusrnum].play_map[xx][yy]=mutmap[dusrnum].play_map[xx][yy-1];
                    if (yy == 8) {
                        mutmap[dusrnum].play_map[xx][0]='.';
                    }
                }
            }
        }
        else if (y ==-1) {
            for (yy=0; yy<8; yy++) {
                for (xx=0; xx<9; xx++) {
                    mutmap[dusrnum].play_map[xx][yy]=mutmap[dusrnum].play_map[xx][yy+1];
                    if (yy == 0) {
                        mutmap[dusrnum].play_map[xx][8]='.';
                    }
                }
            }
        }
        if (proomptr.maint == 1) mutmap[dusrnum].play_map[4][4]='m';
        if (proomptr.trade == 1) mutmap[dusrnum].play_map[4][4]='t';
        if (mutmap[dusrnum].play_map[4][4] == '.') mutmap[dusrnum].play_map[4][4]='#';
    }
}

int dun_areaok(int retval)
{
    int re2val;

    re2val=retval;
    if (abs(dunwho->dunxc) > 5 || abs(dunwho->dunyc) > 5) re2val=1;
    return(re2val);
}

struct tabrec *
gethash(int who)
{
    char *r;
    if (who < 0 || who > 79) {
        /* who = level */
        catastro("Hashing Error: Illegal member to hash array");
    }
    r=&memheapmh[who/eachmh][(who%eachmh)*sizeof(MONHASH)];
    return((MONHASH *)r);
}



struct player *
getply(int who)
{
    char *r;
    if ((who < 0) || (who >=(maxcreat+1))) {
        r=&memheap[0/each][(0%each)*sizeof(PLAYER)];
        return((PLAYER *)r);
    }
    r=&memheap[who/each][(who%each)*sizeof(PLAYER)];
    return((PLAYER *)r);
}



void
dun_surcharge(void)
{
    int ctr;
    for (ctr=0; ctr < nterms; ctr++) {
        if (getply(ctr)->dunaptr.stt == PLAYING) {
            curusr(ctr);
            dedcrd(doptions.surcharge,0);
        } 
    }
    rtkick(60,dun_surcharge);
}

void
mons2egg(int who)
{
    char name[20];
    MONSTER *tmpmons;
    char *cp;
    char x[4] = { 0,0,0,0 }, y[4] = { 0,0,0,0 };
    long abss;
    int i,ii;
    PLAYER *dunoth;

    dunoth=getply(who);
    remcomhash(who);     /* 3.0 */
    setbtv(monsbb);
    if (dunoth->dunlev > 78) {
        tmpmons=(MONSTER *)alcmem(sizeof(MONSTER));
        for (cp=dunoth->dunname+strlen(dunoth->dunname)-1; *cp; cp--) {
            if (*cp == '-') {
                *cp='\0';
                stzcpy(name,dunoth->dunname,20);
                if (acqbtv(tmpmons,name,1)) {
                    if (sameas(name,"Satan")) {
                        tmpmons->monlev+=4;
                    }
                    tmpmons->inc++;
                    if (tmpmons->inc > 3 || sameas(name,"Satan")) {
                        tmpmons->inc=0;
                        tmpmons->monlev++;
                        updbtv(tmpmons);
                        galfree(tmpmons);
                        break;
                    }
                    else {
                        updbtv(tmpmons);
                        galfree(tmpmons);
                        break;
                    }
                }
            }
        }
    }
    setbtv(proombb);
    gcrbtv(NULL,0);
    abss=absbtv();
    key4.z=dunoth->dunzc;
    key4.maxz= (SHORT)dun_rand(maxrooms[key4.z]);
    acqbtv(&proomptr,&key4,3);
    x[0]=proomptr.prmin[0];
    x[1]=proomptr.prmin[1];
    x[2]=proomptr.prmin[2];
    x[3]='\0';
    y[0]=proomptr.prmin[3];
    y[1]=proomptr.prmin[4];
    y[2]=proomptr.prmin[5];
    y[3]='\0';

    dunoth->dunxc= (SHORT)atoi(x);
    dunoth->dunyc= (SHORT)atoi(y);

    ii=gethash(dunoth->dunzc)->ctr;
    for (i=0; i < ii; i++) {
        if (gethash(dunoth->dunzc)->who[i] == who) {
            break;
        }
    }
    gethash(dunoth->dunzc)->x[i]=dunoth->dunxc;
    gethash(dunoth->dunzc)->y[i]=dunoth->dunyc;
    aabbtv(&proomptr,abss,0);
    dunoth->dunaptr.stt=EGG;
    dunoth->poison=2;
    prf_msg(DUSTF);
    dun_outdun(OTHROOM,-1,-1,0);
}

void
updmons(void)
{
    PLAYER *dunoth;
    int est,een,i,fg=0;
    est=(seggctr-1)*100;
    een=seggctr*100;
    est=est+nterms;
    een=een+nterms;
    if (een > maxcreat) {
        een=maxcreat;
        est=een-100;
        if (est < nterms) {
            est=nterms;
        }
        fg=1;
    }
    for (i=est; i < een; i++) {
        dunoth=getply(i);
        if (dunoth->dunaptr.stt == EGG) {
            dunoth->poison--;
            if (dunoth->poison == 0) {
                dunoth->dunaptr.stt=HATCH;
                prf_msg(HATCHN);
                dun_outdun(OTHROOM,-1,-1,0);
            }
        }
        else if (dunoth->dunaptr.stt == HATCH) {
            dun_inimon(OTHROOM,i);
        }
    }
    seggctr++;
    if (fg) {
        seggctr=1;
    }
    rtkick(1,updmons);
}

int
newhash(int level)               /*   get a new hash element  v3.00      */
{
    gethash(level)->ctr++;

    return(gethash(level)->ctr-1);
}

void
remhash(int who)                 /*v3 remove player/monster from table   */
{
    int i,ii,lev;

    lev=getply(who)->dunzc;
    ii=gethash(lev)->ctr;
    for (i=0; i < ii; i++) {
        if (who == gethash(lev)->who[i]) {
            break;
        }
    }
    if (i == ii) {
        return;
    }
    gethash(lev)->x[i]=gethash(lev)->x[gethash(lev)->ctr-1];
    gethash(lev)->y[i]=gethash(lev)->y[gethash(lev)->ctr-1];
    gethash(lev)->who[i]=gethash(lev)->who[gethash(lev)->ctr-1];
    gethash(lev)->ctr--;
}

void
addcomhash(int who)              /*   add monster in combat list         */
{
    int i;

    if (who < nterms) {
        return;
    }
    for (i=0; i < comhctr; i++) {
        if (comhash[i] == who) {
            return;
        }
    }
    comhash[comhctr]=who;
    comhctr++;
}

void
remcomhash(int who)              /*   remove from combat hash            */
{
    int i;

    for (i=0; i < comhctr; i++) {
        if (comhash[i] == who) {
            comhash[i]=comhash[comhctr-1];
            comhctr--;
            return;
        }
    }
}

void
plyexits(int who)
{

    remhash(who);
    remchhash(who);
}

void
remchhash(int who)
{
    int i,nn;

    for (i=0; i < comhctr; i++) {
        nn=getply(comhash[i])->dunaptr.pcomba;

        if (nn == who || nn == -1) {
            comhash[i]=comhash[comhctr-1];
            comhctr--;
            i--;
            if (comhctr == 0) {
                return;
            }
        }
    }
}

void
scrkill(void)
{
    int i;
    for (i=0; i < nterms; i++) {
        if (getply(i)->dunaptr.stt == PLAYING) {
            scrkill2(i);
        }
    }
    rtkick((doptions.scrkiltm+random(20))*60,scrkill);
}

void
scrkill2(int who)
{
    int l,r,m,a,sym;
    PLAYER *othply;

    othply=getply(who);
    othply->dunaptr.stt=SCRKILL;
    usroff(who)->substt=SCRKILL;
    l=random(9)+1;
    r=random(9)+1;
    m=random(2);
    if (m) {
        a=l+r;
        sym='+';
    }
    else {
        a=l-r;
        sym='-';
    }
    mjfmt(othply->dunaptr.scrans,sizeof(othply->dunaptr.scrans),"%d",a);
    mjfmt(othply->dunaptr.scrque,sizeof(othply->dunaptr.scrque),"%d%c%d",l,sym,r);
    dunwho->dunaptr.tries=0;
    showscqu(who);
}

void
proscan(void)
{
    char what[255];
    if (dmargc < 2) {
        showscqu(dusrnum);
        return;
    }
    if (!sameas(dmargv[0],"AN")) {
        showscqu(usrnum);
        return;
    }
    if (sameas(dmargv[1],dunwho->dunaptr.scrans)) {
        dunwho->dunaptr.stt=PLAYING;
        usrptr->substt=PLAYING;
        dmargc=1;
        prf("\r\rGOOD!\r\r");
        dun_look();
        if (dunwho->dunaptr.main == 0) {
            return;
        }
        prf_msg(MAPP,dunwho->dunname);
        dun_outdun(PLYROOM,dusrnum,-1,0);
        dunwho->dunaptr.stt=PLAYING;
        setmem(what,255,0);
        mjfmt(what,sizeof(what),"%s %s has just arrived into this world",
        classptr[dunwho->duncla].clanam,dunwho->dunname);
        dun_telm(what);
        dunwho->dunaptr.main=0;
        return;
    }
    dunwho->dunaptr.tries++;
    if (dunwho->dunaptr.tries > 2) {
        usrptr->substt=INMENUS;
        dmargc=1;
        dmargv[0][0]='*';
        dun_cmds();
        return;
    }
    showscqu(dusrnum);
}


void
showscqu(int who)
{


    char *num[11][7]={
             {{"   *     "},
              {"  **     "},
              {"   *     "},
              {"   *     "},
              {"   *     "},
              {"   *     "},
              {"******** "}},

             {{" *****   "},
              {"      *  "},
              {"      *  "},
              {"  ****   "},
              {"*        "},
              {"*        "},
              {" ******  "}},

             {{" ******  "},
              {"       * "},
              {"       * "},
              {"    ***  "},
              {"       * "},
              {"       * "},
              {" ******  "}},

             {{"*    *   "},
              {"*    *   "},
              {"*    *   "},
              {"******** "},
              {"     *   "},
              {"     *   "},
              {"     *   "}},

             {{" ******  "},
              {"*        "},
              {"*        "},
              {" *****   "},
              {"      *  "},
              {"      *  "},
              {"******   "}},

             {{"   **     "},
              {"  *       "},
              {" *        "},
              {" * *****  "},
              {" *      * "},
              {" *      * "},
              {"  ******  "}},

             {{" *******  "},
              {"       *  "},
              {"      *   "},
              {"     *    "},
              {"    *     "},
              {"    *     "},
              {"    *     "}},

             {{"  ******  "},
              {" *      * "},
              {" *      * "},
              {"  ******  "},
              {" *      * "},
              {" *      * "},
              {"  ******  "}},

             {{"   *****  "},
              {"  *     * "},
              {"  *     * "},
              {"   ****** "},
              {"        * "},
              {"       *  "},
              {"      *   "}},

             {{"     *      "},
              {"     *      "},
              {"     *      "},
              {" ********** "},
              {"     *      "},
              {"     *      "},
              {"     *      "}},

             {{"           "},
              {"           "},
              {"           "},
              {" ********* "},
              {"           "},
              {"           "},
              {"           "}}};

    int i,ct,sym,a;
    char buf[5],*cp,lead[10];

    btuclo(who);

    setmem(lead,10,32);
    lead[random(10)]='\0';
    for (i=0; i < 11; i++) {
        sym=random(90)+33;
        for (a=0; a < 7; a++) {
            for (cp=num[i][a]; *cp; cp++) {
                if (*cp == '*') {
                    *cp=(char)sym;
                }
            }
        }
    }
    for (i=0; i < 7; i++) {
        mjfmt(buf,sizeof(buf),"%c",getply(who)->dunaptr.scrque[0]);
        prf("%s%s",lead,num[atoi(buf)-1][i]);
        ct=getply(who)->dunaptr.scrque[1];
        if (ct == '+') prf("%s",num[9][i]);
        else prf("%s%s",lead,num[10][i]);
        mjfmt(buf,sizeof(buf),"%c",getply(who)->dunaptr.scrque[2]);
        prf("%s%s\r",lead,num[atoi(buf)-1][i]);
    }
    prf("\r\rPlease answer the above math question. We do this to make sure that\r");
    prf("you are on the other end of the computer and not a script.\r");
    prf("Answer the question by typing AN answer. For example, for 2+2\r");
    prf("you would enter       AN 4\r\r");
    outprf(who);
}


VOID initrnd(VOID)                 /* initialize random number seed        */
{
#ifdef __BUILDV10MODULE  
    srand((unsigned)time(NULL)); // BBSV10
#else
    randomize(); // WG32, MBBS6/WG1/WG2
#endif
}

INT getrnd(INT lo, INT hi)         /* Returns random # between lo and hi   */
{
    if ((hi < 0) || (lo < 0)) {
        return(0);
    }

    if (hi < lo) {
        INT tmp = lo;
        lo = hi;
        hi = tmp;
    }

    if (hi == lo) {
        return lo;
    }

#ifdef __BUILDV10MODULE
    return(lo + rand() % (hi - lo + 1)); // BBSV10
#else
    return (random(hi - lo + 1) + lo); //WG32, MBBS6/WG1/WG2
#endif
}

#ifdef __BUILDV10MODULE
INT random(INT hi)
{
    if (hi <= 0) {
        return 0;
    }
    return getrnd(0, hi - 1); // replicate the behavior of Borland's random(int hi); 
}
#endif
