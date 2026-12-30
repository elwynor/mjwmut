/*****************************************************************************
 * MJWMUTMA.C - Mutants! v4.00: mainline                                     *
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
#include "mjwlib.h"
#ifdef __BUILDV10MODULE
#include <share.h>
#endif

char *strip(char *buf);

#ifdef __BUILDV10MODULE
#define MUTOPEN(name) _fsopen(name,"rb",_SH_DENYNO)
#else
#define MUTOPEN(name) fopen(name,"rb")
#endif

void EXPORT init__mjtmut(void);
GBOOL dun_logon(void);
GBOOL dun_main(void);
void dun_hang(void);
void dun_clean(void);
void dun_delete(char *uid);
void dun_shut(void);

void rip_welcome(void);


struct module mutantmod={    /*    module interface block            */
    "",                     /*    name used to refer to this module */
    dun_logon,              /*    user logon supplemental routine   */
    dun_main,               /*    input routine if selected         */
    dfsthn,                 /*    status-input routine if selected  */
    NULL,                   /*    "injoth" routine for this module  */
    NULL,                   /*    user logoff supplemental routine  */
    dun_hang,               /*    hangup (lost carrier) routine     */
    dun_clean,              /*    midnight cleanup routine          */
    dun_delete,             /*    delete-account routine            */
    dun_shut                /*    finish-up (sys shutdown) routine  */
};

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                           COMMAND HANDLER                               *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

INT
pasearch(CHAR *command)
{
    int a;
    for (a=0; a < dunsiz; a++) {
        if (strlen(command) > 2) {
            if (sameto(command,dunarr[a].duncom)) {
                return(a);
            }
        }
        if (sameas(command,dunarr[a].duncom)) {
            return(a);
        }
    }
    return(-1);
}


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                       SYSTEM INITIALIZATION ROUTINE                     *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/


void EXPORT
init__mjwmut(void)
{
    FILE *fp;
    unsigned n;
    long tindex;
    static char buffer[80];
    int numalcs,lev,i,ii,ctr,ctr2,z,done,x,y,a;
    static int staclas1[]={CL1E2,CL2E2,CL3E2,CL4E2,CL5E2};
    static int staclas2[]={CL1S2,CL2S2,CL3S2,CL4S2,CL5S2};
    static int staclas3[]={CL1I2,CL2I2,CL3I2,CL4I2,CL5I2};
    static int staclas4[]={CL1W2,CL2W2,CL3W2,CL4W2,CL5W2};
    static int staclas5[]={CL1D2,CL2D2,CL3D2,CL4D2,CL5D2};
    static int staclas6[]={CL1C2,CL2C2,CL3C2,CL4C2,CL5C2};
    static int staclas7[]={CL1H2,CL2H2,CL3H2,CL4H2,CL5H2};
    static int staclas8[]={CL1T2,CL2T2,CL3T2,CL4T2,CL5T2};
    static int staclas9[]={CL1P2,CL2P2,CL3P2,CL4P2,CL5P2};
    static int staclas10[]={CL1TH,CL2TH,CL3TH,CL4TH,CL5TH};
    static long dunlo=0x80000001L,dunhi=0x7FFFFFFFL;
    MONSTER tempmons;
    ITEMS tempitem;

    merr=-1;
    stzcpy(mutantmod.descrp,gmdnam("MJWMUT.MDF"),MNMSIZ);
    mutstt=register_module(&mutantmod);
    shocst("Mutants! v4.00a","(C) Copyright 2026 Elwynor Technologies - www.elwynor.com");

    initrnd();
    dungdef();
    dunmb=opnmsg("MJWMUTX.MCV");
    setmbk(dunmb);
    doptions.maxmonst=numopt(MAXMONST,100,9999);
    doptions.startax=lngopt(STARTAX,dunlo,dunhi);
    doptions.inisell=lngopt(INISELL,dunlo,dunhi);
    doptions.stormu=numopt(STORMU,-1000,1000);
    doptions.stormd=numopt(STORMD,-1000,1000);
    doptions.range=numopt(ORANGE,0,50);
    doptions.monpollr=numopt(MONPOLL,0,32000);
    doptions.maxmove=1;
    doptions.comtime=numopt(OCOMTIM,0,1000);
    doptions.mxwgt=numopt(MXWIEGHT,0,100);
    doptions.crdrte=lngopt(CRDRTE,dunlo,dunhi);
    doptions.ionrte=lngopt(IONRTE,dunlo,dunhi);
    doptions.dspcrd=ynopt(DSPCRD);
    doptions.dsplog=ynopt(DSPLOG);
    doptions.dsphead=0;
    doptions.penpl=numopt(PENPL,0,100);
    doptions.maxplp=lngopt(MAXPLP,dunlo,dunhi);
    doptions.surcharge=numopt(SURCHRG,0,600);
    doptions.booster=lngopt(DEFBST,0,1000000L);
    doptions.levkill=numopt(LEVKILL,0,1000);
    doptions.satret=numopt(SATRET,0,10000);
    doptions.scrkil=ynopt(SCRKL);
    doptions.scrkiltm=numopt(SCRTM,1,1440);
    satyr=numopt(SATYR,1,79);
    satx=numopt(SATX,-99,99);
    saty=numopt(SATY,-99,99);
    HOSTILE=numopt(AGGRESS,1,20);
    path=stgopt(DATPATH);

    proombb=m_opnbtv("MJWMUTR.DAT",sizeof(ROOMS));
    psalebb=m_opnbtv("MJWMUTS.DAT",sizeof(SALES));
    pplybb=m_opnbtv("MJWMUTPL.DAT",sizeof(PLAYER));
    plogbb=m_opnbtv("MJWMUTLO.DAT",sizeof(LOGS));
    dhghbb=m_opnbtv("MJWMUTHI.DAT",sizeof(DUNHGH));
    itembb=m_opnbtv("MJWMUTI.DAT",sizeof(ITEMS));
    monsbb=m_opnbtv("MJWMUTM.DAT",sizeof(MONSTER));

    monstart=nterms;
    maxcreat=monstart+doptions.maxmonst;
    nextmon=monstart;

    comhash=(int *)alczer(doptions.maxmonst*sizeof(int));
    comhctr=0;
    hcctr=0;
    hcpollctr=0;

    each=65528U/sizeof(PLAYER);
    numalcs=((maxcreat+1)/each);
    if (((maxcreat+1)%each) != 0) {
        numalcs++;
    }
    memheap=(char **)alcmem(numalcs*sizeof(char *));
    for (ii=0 ; ii < numalcs ; ii++) {
        memheap[ii]=(char *)alczer(each*sizeof(PLAYER));
    }
    
    eachmh=65528U/sizeof(MONHASH);
    numalcs=(81/eachmh);
    if ((81%eachmh) != 0) {
        numalcs++;
    }
    memheapmh=(char **)alcmem(numalcs*sizeof(char *));
    for (ii=0; ii < numalcs; ii++) {
        memheapmh[ii]=(char *)alczer(eachmh*sizeof(MONHASH));
    }
    
    for (ii=0; ii < 80; ii++) {
        for (i=0; i < 200; i++) {
            gethash(ii)->who[i]=-998;
        }
        gethash(ii)->ctr=0;
    }
    
    setbtv(proombb);
    for (ii=0; ii < 80; ii++) {
        key4.z=(SHORT)ii;
        key4.maxz=(SHORT)9999;
        if (qltbtv(&key4,3)) {
            gcrbtv(&proomptr,3);
        }
        maxrooms[ii]=proomptr.numrmz;
    }

    for (ii=0; ii<maxcreat; ii++) {
        getply(ii)->dunaptr.stt=0;
        getply(ii)->dunaptr.lstt=0;
    }

    mutmap=(PLAYMAP *)alcmem((unsigned)(n=((nterms+1) * sizeof(PLAYMAP))));
    setmem(mutmap,n,0);
    tableptr=(TABLE *)alcmem((unsigned)(n=((nterms+1) * sizeof(TABLE))));
    setmem(tableptr,n,0);
    setbtv(proombb);
    moncltu=0;
    gloflag=0;
    doptions.dunclean=0;

    setbtv(monsbb);
    if (!qhibtv(0)) {
        catastro("NO MONSTERS ON FILE");
    }

    gcrbtv(&tempmons, 0);
    maxtypes=(int)tempmons.monind;
    maxtypes++;
    pmonsptr=(MONSTER *)alcmem(n=(maxtypes+1)*sizeof(MONSTER));
    setmem(pmonsptr,n,0);
    tindex=0;
    if (qeqbtv(&tindex,0)) {
        ctr=0;
        do {
            gcrbtv(&pmonsptr[ctr],0);
            ctr++;
        } while (qnxbtv());
    }
    else {
        catastro("CANNOT FIND FIRST MONSTER RECORD");
    }

    setbtv(itembb);
    if (!qhibtv(0)) {
        catastro("NO ITEMS ON FILE");
    }

    gcrbtv(&tempitem, 0);
    itemsiz=(int)tempitem.itemind;
    itemsiz++;
    pitemptr=(ITEMS *)alcmem(n=(itemsiz * sizeof(ITEMS)));
    setmem(pitemptr,n,0);
    tindex=0;
    if (qeqbtv(&tindex,0)) {
        ctr=0;
        do {
            gcrbtv(&pitemptr[ctr],0);
            ctr++;
        } while (qnxbtv());
    }
    else {
        catastro("CANNOT FIND FIRST ITEM RECORD");
    }


    ctr2=0;

    for (ctr=0; ctr < itemsiz; ctr++) {
        if (pitemptr[ctr].pitty == MISC) {
            regenptr.regen_ptr[ctr2]=ctr;
            regenptr.regen_stat[ctr2]=pitemptr[ctr].pdsta;
            ctr2++;
        }
    }

    regenptr.regen_size=ctr2;
    seggctr=1;
    initz=0;

    if ((fp=MUTOPEN("mjwmut.ixx")) == NULL) {
        catastro("MUTANTS: Cannot find MUTMAP.IXX");
        return;
    }


    done=0;
    for (ii=0; ii < 80; ii++) {
        ixx[ii].x=(int *)alcmem(sizeof(int)*150);
        ixx[ii].y=(int *)alcmem(sizeof(int)*150);
        ixx[ii].siz=0;
        do {
            if (!fgets(buffer,80,fp)) {
                done=1;
                break;
            }
            z=atoi(spr("%c%c%c\0",buffer[6],buffer[7],buffer[8]));
            if (z != ii) {
                break;
            }
            ixx[ii].x[ixx[ii].siz]=atoi(spr("%c%c%c\0",buffer[0],buffer[1],buffer[2]));
            ixx[ii].y[ixx[ii].siz]=atoi(spr("%c%c%c\0",buffer[3],buffer[4],buffer[5]));
            ixx[ii].siz++;
            if (ixx[ii].siz > 148) {
                ixx[ii].siz--;
            }
        } while (1);
        if (done) {
            ii=80;
        }
    }
    fclose(fp);


    lev=satyr;
    for (ii=monstart; ii < maxcreat; ii++) {
        n=random(ixx[lev].siz);
        x=ixx[lev].x[n];
        y=ixx[lev].y[n];
        z=lev;
        i=newhash(z);
        gethash(z)->x[i]=x;
        gethash(z)->y[i]=y;
        gethash(z)->who[i]=ii;
        dun_inimon(dun_getrm(x,y,z),ii);
        lev++;
        if (lev > 79) {
            lev=0;
        }
    }

    for (ii=0; ii < 80; ii++) {
        galfree(ixx[ii].x);
        galfree(ixx[ii].y);
    }


    rip_initialize();   // 2.31
    dun_timer2();
    dun_timer();
    dun_regni();
    dun_monbait();      // 2.10
    dun_surcharge();    // 2.30
    gpoll=-1;         // 2.31
    gpollctr=0;       // 2.31
    polladjust();       // 2.31d
    initz=1;
    if (doptions.scrkil) {
        scrkill();
    }
    rtkick(1,updmons);

    for (i=0; i < 5; i++) {
        stzcpy(classptr[i].clanam,getMsgBlk(CL1+i),26);
        classptr[i].cminstr=numopt(CLS1STR+(9*i),1,1000);
        classptr[i].cminint=numopt(CLS1INT+(9*i),1,1000);
        classptr[i].cminwis=numopt(CLS1WIS+(9*i),1,1000);
        classptr[i].cmindex=numopt(CLS1DEX+(9*i),1,1000);
        classptr[i].cmincon=numopt(CLS1CON+(9*i),1,1000);
        classptr[i].cmincha=numopt(CLS1CHA+(9*i),1,1000);
        classptr[i].maxchp=numopt(CLS1MHP+(9*i),1,1000);
        classptr[i].plheal=numopt(CLS1HEL+(9*i),1,32000);
        classptr[i].ioncon=numopt(CLS1ION+(9*i),1,32000);
        if (!ynopt(staclas10[i])) {
            classptr[i].cansteal=-1;
        }
        else {
            classptr[i].cansteal=numopt(staclas10[i]+1,1,99);
        }
        classptr[i].killexempt=ynopt(staclas10[i]+2);
        classptr[i].resscharge=lngopt(staclas10[i]+3,0L,10000000L);
    }

    for (a=0; a < 5; a++) {                          // which class
        for (i=0; i < 10; i++) {                     // which level
            levelptr[a].reqexp[i]=lngopt((staclas1[a]+i),0,10000000L);
            levelptr[a].strinc[i]=numopt((staclas2[a]+i),0,99);
            levelptr[a].intinc[i]=numopt((staclas3[a]+i),0,99);
            levelptr[a].wisinc[i]=numopt((staclas4[a]+i),0,99);
            levelptr[a].dexinc[i]=numopt((staclas5[a]+i),0,99);
            levelptr[a].coninc[i]=numopt((staclas6[a]+i),0,99);
            levelptr[a].chainc[i]=numopt((staclas7[a]+i),0,99);
            levelptr[a].mhpinc[i]=numopt((staclas8[a]+i),0,99);
            levelptr[a].mspell[i]=numopt((staclas9[a]+i),-1,99);
        }
    }

    for (a=0; a < sizspell; a++) {
        stzcpy(pspelptr[a].spenam,getMsgBlk(SPNAM1+(a*5)),30);
        pspelptr[a].spemem=numopt(SPCAS1+(a*5),0,1000);
        pspelptr[a].castcost=lngopt(SPCOS1+(a*5),0L,10000000L);
        pspelptr[a].durcost=lngopt(SPMAT1+(a*5),0L,10000000L);
        pspelptr[a].speitem=numopt(SPITE1+(a*5),-1,1000);
    }

    for (a=0; a < dunsiz; a++) {
        stzcpy(dunarr[a].duncom,getMsgBlk(COM1+a),20);
    }
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                         USER LOG ON SUPPLEMENTAL                        *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/


GBOOL
dun_logon(void)
{
    if (doptions.dsplog) {
        setmbk(dunmb);
        prfmsg(LOGON,CYAN);
        outprf(usrnum);
    }
    isusrrip();
    return(0);
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                           CARRIER LOST ROUTINE                          *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void
dun_hang(void)
{
    int ctr;
    merr=30;
    dunwho=getply(usrnum);
    if (dunwho->dunaptr.stt == PLAYING) {
        dusrnum=usrnum;
        dunwho->dunaptr.stt=0;
        if (dunwho->dunaptr.combat > 0 && kilipg == 0) {
            dun_punusr();
        }
        dun_saveply();
        btupmt(dusrnum,0);
        if (gpoll == usrnum) {
            stop_polling(usrnum);
            gpoll=-1;
            merr=32;
            for (ctr=0; ctr < nterms; ctr++) {
                if (ctr != usrnum && getply(ctr)->dunaptr.stt == PLAYING) {
                    gpoll=ctr;
                    begin_polling(ctr,monspoll);
                    ctr=nterms;
                }
            }
        }
    }
    dunwho->dunaptr.stt=-1;
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                        MIDNIGHT CLEANUP ROUTINE                         *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void
dun_clean(void)
{
    int ctr,y;
    long tscr=0,twrth=0;
    char temp[100],temp_usr[NAMSIZ],yy[4];
    doptions.dunclean=1;
    usrnum=-1;
        shocst("Mutants Cleanup","Mutants Cleanup");
        setbtv(psalebb);  /* adjust the tax rates,deduct,check bankruptcies */
        if (qlobtv(0)) {
            do {
                gcrbtv(&psaleptr,0);
                if (sameas(psaleptr.namind,"Village Shop\0")) {
                    for (ctr=0; ctr < 20; ctr++) {
                        psaleptr.itsale[ctr]=-1;
                        psaleptr.itstat[ctr]=-1;
                    }
                    psaleptr.cash=99999999L;
                    psaleptr.security=9999999L;
                    updbtv(&psaleptr);
                }
                else {
                    if (!sameas(psaleptr.namind,"FOR SALE")) {
                        psaleptr.cash=psaleptr.cash-psaleptr.taxrate;
                        if (psaleptr.cash < 0) {
                            psaleptr.cash=0;
                            setmem(yy,4,0);
                            usrnum=-1;
                            yy[0]=proomptr.prmin[7];
                            yy[1]=proomptr.prmin[8];
                            y=atoi(yy)+1;
                            mjcpy(temp_usr,sizeof(temp_usr),psaleptr.namind,NAMSIZ);
                            mjcpy(psaleptr.namind,sizeof(psaleptr.namind),"FOR SALE",NAMSIZ);
                            setbtv(psalebb);
                            updbtv(&psaleptr);
                            if (dun_load(psaleptr.rmind) != 0) {
                                proomptr.trade=2;
                                setmem(proomptr.sign,50,0);
                                mjfmt(proomptr.sign,sizeof(proomptr.sign),
                                "POWER OF SALE $ %ld",(doptions.inisell*(long)y));
                                setmem(proomptr.bared,10,0);
                                updcas();
                                dun_log(temp_usr,
                                "One of your stores could not meet its tax commitments.",0);
                            }
                        }
                        else updbtv(&psaleptr);
                    }
                }
                setbtv(psalebb);
            } while (qnxbtv());
        }
        setbtv(pplybb);    /*-1 days from dead players,reset if 0 */
        if (qlobtv(0)) {
            do {
                gcrbtv(&dunglb,0);
                if (dunglb.dundead >-1) {
                    dunglb.dundead=dunglb.dundead-1;
                    if (dunglb.dundead == 0) {
                        dun_resply(dunglb.duncla);
                        updbtv(&dunglb);
                        setmem(temp,100,0);
                        mjfmt(temp,sizeof(temp),
                        "Your %s has been buried and layed to rest.",
                        classptr[dunglb.duncla].clanam);
                        dun_log(dunglb.dunname,temp,0);
                    }
                    else updbtv(&dunglb);
                }
                if (dunglb.duncla == 0) {
                    setbtv(dhghbb);    /* update scores */
                    if (qeqbtv(dunglb.dunname,0) == 0) {
                        mjcpy(dhghptr.hghnam,sizeof(dhghptr.hghnam),dunglb.dunname,30);
                        dhghptr.hghscr=0;
                        dhghptr.hghwrth=0;
                        dhghptr.highflag=0;
                        setmem(dhghptr.reserved,6,0);
                        insbtv(&dhghptr);
                    }
                    tscr=0;
                    twrth=0;
                }
                tscr+=dunglb.dunscr;
                twrth+=dunglb.dungold;
                if (dunglb.duncla == (MAXCLASS-1)) {
                    setbtv(dhghbb);
                    if (qeqbtv(dunglb.dunname,0)) {
                        gcrbtv(&dhghptr,0);
                        dhghptr.hghscr=tscr;
                        dhghptr.hghwrth=twrth;
                        updbtv(&dhghptr);
                    }
                }
                setbtv(pplybb);
            } while (qnxbtv());
        }
        setbtv(psalebb);    /*  add worth of stores to players */
        if (qlobtv(0)) {
            do {
                gcrbtv(&psaleptr,0);
                setbtv(dhghbb);
                if (qeqbtv(psaleptr.namind,0)) {
                    gcrbtv(&dhghptr,0);
                    dhghptr.hghwrth=dhghptr.hghwrth+psaleptr.cash;
                    updbtv(&dhghptr);
                }
                setbtv(psalebb);
            } while (qnxbtv());
        }
        doptions.dunclean=0;
    shocst("Mutants cleanup done!","Mutants cleanup done!");
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                        DELETE ACCOUNT ROUTINE                           *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void
dun_delete(char *uid)
{
    char tchr[NAMSIZ];
    PLAYER plytemp;
    setmem(tchr,NAMSIZ,0);
    stlcpy(tchr,uid,sizeof(tchr));
    setbtv(plogbb);   /* remove from logs */
    if (qeqbtv(tchr,0)) {
        do {
            gcrbtv(&mlogptr,0);
            if (!sameas(tchr,mlogptr.logind)) break;
            delbtv();
        } while (qnxbtv());
    }
    setbtv(pplybb);
    if (qeqbtv(tchr,0)) {   /* remove from player file */
        do {
            gcrbtv(&plytemp,0);
            if (!sameas(tchr,plytemp.dunname)) break;
            delbtv();
        } while (qnxbtv());
    }
    setbtv(dhghbb);    /* remove from score list */
    if (qeqbtv(uid,0)) {
        do {
            gcrbtv(&dhghptr,0);
            if (!sameas(uid,dhghptr.hghnam)) break;
            delbtv();
        } while (qnxbtv());
    }
    setbtv(psalebb);
    if (qeqbtv(tchr,1)) {
        do {
            gcrbtv(&psaleptr,1);
            if (!sameas(tchr,psaleptr.namind)) break;
            psaleptr.cash=0;
            updbtv(&psaleptr);
        } while (qnxbtv());
    }
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                         SYSTEM SHUTDOWN ROUTINE                         *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void
dun_shut(void)
{
    clsbtv(pplybb);
    clsbtv(proombb);
    clsbtv(psalebb);
    clsbtv(plogbb);
    clsbtv(dhghbb);
    clsbtv(monsbb);
    clsbtv(itembb);
    clsmsg(dunmb);
}

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
*                            MAIN INPUT ROUTINE                           *
*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

GBOOL
dun_main(void)
{
    int i,ii;
    char temp[NAMSIZ],what[255];
    merr=33;
    dunwho=getply(usrnum);
    dusrnum=usrnum;
    dmargc=margc;
    if (margc > 0) {
        if (dmargc > 20) dmargc=20;
        for (i=0; i<20; i++) {
            setmem(dmargv[i],200,0);
        }
        for (i=0; i<dmargc; i++) {
            for (ii=0; ii<(int)strlen(margv[i]); ii++) {
                dmargv[i][ii]=(char)tolower(margv[i][ii]);
            }
            dmargv[i][strlen(margv[i])]='\0';
        }
    }
    else {
        mjcpy(dmargv[0],sizeof(dmargv[0]),"",1);
    }
    switch(usrptr->substt) {
    case ENTERED:
        dunwho->dunaptr.stt=1;
        if (ifitsrip()) {
            rip_welcome();
        }
        else {
            dun_msg(usrnum,WELCOME,VERSION);
        }
        dun_cmds();
        usrptr->substt=dunwho->dunaptr.stt;
        if (toupper(margv[0][0]) == 'X') {
            rip_reset_windows();
            rip_kill_mouse_fields();
            return(0);
        }
        break;
    case INMENUS:
        dun_cmds();
        usrptr->substt=dunwho->dunaptr.stt;
        if (toupper(margv[0][0]) == 'X') {
            rip_reset_windows();
            return(0);
        }
        break;
    case PLAYING:
        if (getply(usrnum)->dunaptr.stt != SELCLASS) {
            dun_game();
        }
        merr=34;
        if (getply(usrnum)->dunaptr.stt == SELCLASS) {
            rip_class();
            dispclass();
        }
        merr=35;
        usrptr->substt=getply(usrnum)->dunaptr.stt;
        break;
    case SELCLASS:
        if (sameas(margv[0],"x")) {
            btupmt(usrnum,0);
            if (ifitsrip()) {
                rip_welcome();
            }
            dun_msg(dusrnum,PROMPTW);
            dunwho->dunaptr.stt=INMENUS;
        }
        else {
            if (sameas(margv[0],"BURY")) dun_bury();
            else {
                if (atoi(margv[0]) < 1 || atoi(margv[0]) > MAXCLASS) {
                    if (margv[0][0] == '?') dispclass();
                    else dun_msg(usrnum,CLASEL);
                }
                else {
                    setmem(temp,NAMSIZ,0);
                    stlcpy(temp,uacoff(usrnum)->userid,sizeof(temp));
                    setbtv(pplybb);
                    if (qeqbtv(temp,0)) {
                        i=0;
                        do {
                            i++;
                            gcrbtv(dunwho,0);
                        } while (aqnbtv(NULL) && i < atoi(margv[0]));
                    }
                    dmargc=1;
                    if (dunwho->dundead ==-1) {
                        rip_enter();
                        btupmt(usrnum,'>');
                        dun_iniply();
                        dun_clrmap();
                        prfmsg(STARTR);
                        outprf(usrnum);
                        dun_flulog();
                        if (gpoll ==-1) {
                            begin_polling(usrnum,monspoll);
                            gpoll=usrnum;
                        }
                        dun_look();
                        prf_msg(MAPP,dunwho->dunname);
                        dun_outdun(PLYROOM,dusrnum,-1,0);
                        dunwho->dunaptr.stt=PLAYING;
                        setmem(what,255,0);
                        mjfmt(what,sizeof(what),"%s %s has just arrived into this world",
                        classptr[dunwho->duncla].clanam,dunwho->dunname);
                        dun_telm(what);
                        dunwho->dunaptr.main=0;
                    }
                    else {
                        dun_msg(dusrnum,HRESS);
                        dispclass();
                        dunwho->dunaptr.stt=SELCLASS;
                    }
                }
            }
        }
        break;
    case SCRKILL:
        proscan();
        break;
    }
    usrptr->substt=dunwho->dunaptr.stt;
    return(1);
}

/* main entry command handler */

void
dun_cmds(void)
{
    char ptemp[NAMSIZ];
    setmbk(dunmb);
    switch (toupper(dmargv[0][0])) {
    case 'P':
        dunwho->dunaptr.tries=0;
        setmem(ptemp,NAMSIZ,0);
        stlcpy(ptemp,uacoff(usrnum)->userid,sizeof(ptemp));
        setbtv(pplybb);
        if (qeqbtv(ptemp,0) == 0) {
            dun_creusr();
        }
        rip_class();
        dispclass();
        dunwho->dunaptr.stt=SELCLASS;
        break;
    case 'I':
        dun_info();
        break;
    case 'H':
        dun_high();
        break;
    case 'X':
        prfmsg(ENDR);
        outprf(usrnum);
        btupmt(usrnum,0);
        dunwho->dunaptr.stt=0;
        usrptr->substt=0;
        break;
    case '?':
        dun_msg(usrnum,WELCOME,VERSION);
        dun_msg(usrnum,PROMPTW);
        break;
    default:
        dun_msg(usrnum,PROMPTW);
    }
    usrptr->substt=dunwho->dunaptr.stt;
}

/* display info to user */
void
dun_info(void)
{
    prfmsg(INFO);
    prfmsg(INFO2);
    outprf(usrnum);
}

/* main game control handler */

void
dun_game(void)
{
    struct duncmd *duncptr;
    int i,max,aa;
    max=dmargc;
    if (max > 3) {
        max=3;
    }
    if (!sameas(dmargv[0],"last")) {
        for (i=0; i < max; i++) {
            mjcpy(dunwho->dunaptr.dlmargv[i],sizeof(dunwho->dunaptr.dlmargv[i]),dmargv[i],20);
            dunwho->dunaptr.dlmargv[i][19]='\0';
            dunwho->dunaptr.dlmargc=dmargc;
        }
        for (i=max; i < 3; i++) {
            setmem(dunwho->dunaptr.dlmargv[i],20,0);
        }
    }
    else {
        for (i=0; i < 3; i++) {
            mjcpy(dmargv[i],sizeof(dmargv[i]),dunwho->dunaptr.dlmargv[i],20);
            dmargv[i][19]='\0';
            dmargc=dunwho->dunaptr.dlmargc;
        }
    }
    if ((aa=pasearch(dmargv[0])) > -1) {
        duncptr=&dunarr[aa];
        hlpmsg=duncptr->cmdhlp;
        setmbk(dunmb);
        if (!hasmkey(ACTKEY) && duncptr->liveonly == 1) {
            dun_msg(dusrnum,ONLYLIVE);
        }
        else {
            if (dunwho->dunhp < 1) {
                prf("\r***\rHey! You're dead!\r\r");
                outprf(usrnum);
            }
            else {
                dun_load(PLYROOM);
                (*(duncptr->dunout))();
            }
        }
    }
    else {
        if (dmargc == 1) {
            dun_msg(dusrnum,ACTION,dun_ing(dmargv[0]));
            prf_msg(ACTION2,dunwho->dunname,dun_ing(dmargv[0]));
            dun_outdun(PLYROOM,dusrnum,-1,0);
        }
        else {
            dun_msg(dusrnum,HELPPR);
        }
    }
    merr=36;
    if (dmargc > 0 && getply(usrnum)->dunaptr.stt == PLAYING) {
        dusrnum=usrnum;
        dun_monat(dusrnum);
    }
    dusrnum=usrnum;
    merr=37;
    dunwho=getply(usrnum);
    prf("%s",WHITE);
    outprf(usrnum);
}

void
rip_welcome(void)
{
    prf("\r");
    outprf(usrnum);
    rip_reset_windows();
    rip_kill_mouse_fields();
    rip_text_window(2,1,83,24,1);
    rip_rectangle(0,0,625,220);
    rip_color(7);
    rip_button_style(DEFINED,7);
    rip_button(3,230,625,320,"","");
    rip_move(320,230);
    rip_font_style(3,0,4);
    rip_color(4);
    rip_text("Mutants! V4.00a");
    rip_font_style(3,0,2);
    rip_move(320,270);
    rip_text("(C) Elwynor Technologies");
    rip_move(320,300);
    rip_text("Originally by MajorWare / E. Furrer");
    rip_button_style(STYLE1,8);
    rip_button(10, 240,0,0,"Play Mutants!","P^M");
    rip_button(10, 265,0,0,"Information",  "I^M");
    rip_button(10, 290,0,0,"High Scores",  "H^M");
    rip_button(140,240,0,0,"Whats new?",   "W^M");
    rip_button(140,265,0,0,"Exit",         "X^M");
}

void
rip_enter(void)
{
    prf("\r");
    outprf(usrnum);
    rip_reset_windows();
    rip_kill_mouse_fields();
    rip_text_window(2,1,70,24,1);
    rip_rectangle(0,0,505,220);
    rip_color(7);
    rip_button_style(DEFINED,7);
    rip_button(3,230,625,320,"","");
    rip_button_style(STYLE1,8);
    rip_button(5,  235,0,0,"Inventory",         "INV^M");
    rip_button(5,  255,0,0,"Items",             "ITE^M");
    rip_button(5,  275,0,0,"Who's Around",      "WHO^M");
    rip_button(5,  295,0,0,"Stat",              "STA^M");
    rip_button(125,235,0,0,"Get Item",          "GET ");
    rip_button(125,255,0,0,"Point Staff",       "POINT ");
    rip_button(125,275,0,0,"Combat",            "COMBAT ");
    rip_button(125,295,0,0,"Wield Item",        "WIELD ");
    rip_button(245,235,0,0,"Heal Yourself",     "HEAL^M");
    rip_button(245,255,0,0,"Look",              "LOOK^M");
    rip_button(245,275,0,0,"Travel",            "TRAVEL ");
    rip_button(245,295,0,0,"Convert",           "CONVERT ");
    rip_button(365,235,0,0,"EAST",              "EAST ");
    rip_button(365,255,0,0,"NORTH",             "NORTH ");
    rip_button(365,275,0,0,"SOUTH",             "SOUTH ");
    rip_button(365,295,0,0,"WEST",              "WEST ");
    rip_button(510,200,0,0,"REPEAT CMD",        "LAST^M");
    rip_button_style(STYLE2,7);
    rip_button(490,238,0,0,"1",                 "1");
    rip_button(510,238,0,0,"2",                 "2");
    rip_button(530,238,0,0,"3",                 "3");
    rip_button(490,258,0,0,"4",                 "4");
    rip_button(510,258,0,0,"5",                 "5");
    rip_button(530,258,0,0,"6",                 "6");
    rip_button(490,278,0,0,"7",                 "7");
    rip_button(510,278,0,0,"8",                 "8");
    rip_button(530,278,0,0,"9",                 "9");
    rip_button(490,298,0,0,"E",                 "^M");
    rip_button(510,298,0,0,"0",                 "0");
    rip_button(530,298,0,0,"E",                 "^M");
    rip_button(575,238,0,0,"N",                 "N^M");
    rip_button(555,258,0,0,"W",                 "W^M");
    rip_button(595,258,0,0,"E",                 "E^M");
    rip_button(575,278,0,0,"S",                 "S^M");
    rip_button_style(STYLE2,4);
    rip_button(610,305,0,0,"R",                 "RESETRIP^M");
    rip_button(590,305,0,0,"X",                 "X^M");
    rip_button(570,305,0,0,"O",                 "RIP OFF^M");
    rip_button_style(STYLE1,8);
    rip_query("$SMF$");
    rip_resetboxes();
    rip_clrboxes();
}

void
dun_last(void)
{
    int i;
    prf("REPEAT COMMAND: ");
    for (i=0; i < 3; i++) {
        prf("%s ",dunwho->dunaptr.dlmargv[i]);
    }
    prf("\r");
    dun_outdun(PLYROOM,dusrnum,-1,0);
}


void
rip_class(void)
{
    rip_reset_windows();
    rip_kill_mouse_fields();
    rip_text_window(2,1,70,24,1);
    rip_rectangle(0,0,505,220);
    rip_button_style(DEFINED,7);
    rip_button(3,230,625,320,"","");
    rip_move(13,235);
    rip_font_style(0,0,0);
    rip_color(4);
    rip_text("Select");
    rip_move(283,235);
    rip_text("Bury");
    rip_button_style(STYLE1,8);
    rip_button(10, 250,0,0,"Thief",      "1^M");
    rip_button(10, 272,0,0,"Priest",     "2^M");
    rip_button(10, 294,0,0,"Wizard",     "3^M");
    rip_button(130,250,0,0,"Warrior",    "4^M");
    rip_button(130,272,0,0,"Mage",       "5^M");
    rip_button(130,294,0,0,"Redisplay",       "?^M");
    rip_button(280,250,0,0,"Bury Thief",      "bury 1^M?^M");
    rip_button(280,272,0,0,"Bury Priest",     "bury 2^M?^M");
    rip_button(280,294,0,0,"Bury Wizard",     "bury 3^M?^M");
    rip_button(400,250,0,0,"Bury Warrior",    "bury 4^M?^M");
    rip_button(400,272,0,0,"Bury Mage",       "bury 5^M");
    rip_button(400,294,0,0,"Exit",       "X^M");
}

void
riponoff(void)
{
    if (dusrnum > nterms-1) {
        return;
    }
    if (margc < 2) {
        dun_help();
        return;
    }
    if (dusrnum < nterms) {
        switch (toupper(margv[1][1])) {
            case 'N':
            riponflag[dusrnum]=1;
            rip_enter();
            break;
            
            case 'F':
            rip_reset_windows();
            prf("Type RIP ON to return to RIP MODE.\r");
            outprf(usrnum);
            riponflag[dusrnum]=0;
            break;
            
            default:
            dun_help();
        }
    }
}


BTVFILE *
m_opnbtv(
char *filename,
int size)
{
    char file[100];
    mjfmt(file,sizeof(file),"%s\\%s",path,filename);
    return(opnbtv(file,(USHORT)size));
}


char *
strip(char *buf)
{
    char b[80];
    static char retval[80];

    char *cp;

    stzcpy(b,buf,80);
    if ((cp=strchr(b,10)) != NULL) {
        *cp='\0';
    }
    if ((cp=strchr(b,13)) != NULL) {
        *cp='\0';
    }
    stzcpy(retval,b,80);
    return(retval);
}



