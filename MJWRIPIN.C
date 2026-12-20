/*****************************************************************************
 * MJWRIPIN.C - Mutants! v4.00: RIP graphics                                 *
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

int  riponflag[256];
int  initrip=0;
char meganum[1300][3];

int boxctr=0;

int buttonx[]={510,510,510,510,510,510,510,510,510,510};
int buttony[]={0, 20, 40, 60, 80,100,120,140,160,180};

void
sendrip(char *what)
{
    char *cp;

    if (initrip == 0) {
        catastro("RIP NOT INITIALIZED! USE INITRIP!");
    }
    if (ifitsrip()) {
        cp=spr("%s\r",what);
        btuxmt(usrnum,cp);
    }
}

// modify this later looking for a flag
int
ifitsrip(void)
{
    return(riponflag[usrnum]);
}

void
isusrrip(void)
{
    //  int ctr=0;
    //    char *cp;
    riponflag[usrnum]=0;
    /*
    if (btuver[0] < 'L') {
        return;
    }
    for (cp=languages[clingo]->name; *cp; cp++) {
        switch (ctr) {
            case 0:
            if (*cp == 'r' || *cp == 'R') {
                ctr=1;
            }
            break;
            
            case 1:
            if (*cp == 'i' || *cp == 'I') {
                ctr=2;
            }
            else {
                ctr=0;
            }
            break;
            
            case 2:
            if (*cp == 'p' || *cp == 'P') {
                riponflag[usrnum]=1;
            }
        }
    } */
}

void
rip_initialize(void)
{
    char *symbol="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int ctr,sym1,sym2;
    if (initrip == 1) {
        catastro("RIP INITIALIZED MORE THAN ONCE!");
    }
    setmem(meganum,3900,0);
    sym1=sym2=0;
    for (ctr=0; ctr < 1296; ctr++) {
        meganum[ctr][0]=symbol[sym1];
        meganum[ctr][1]=symbol[sym2];
        meganum[ctr][2]='\0';
        sym2++;
        if (sym2 > 35) {
            sym2=0;
            sym1++;
        }
    }
    initrip=1;
    for (ctr=0; ctr < 256; ctr++) {
        riponflag[ctr]=0;
    }
}

// rip decoding funtions are here

void
rip_reset_windows(void)
{
    sendrip("!|*");
}

void
rip_text_window(
int x1,int y1,int x2,int y2,int size)
{
    char buffer[50];
    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|w%s%s%s%s1%s",meganum[x1],meganum[y1],meganum[x2],meganum[y2],spr("%d",size));
    sendrip(buffer);
}

void
rip_viewport(
int x1,int y1,int x2,int y2)
{
    char buffer[50];
    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|v%s%s%s%s",meganum[x1],meganum[y1],meganum[x2],meganum[y2]);
    sendrip(buffer);
}

void
rip_kill_mouse_fields(void)
{
    sendrip("!|1K");
}

void
rip_button(
int x1,int y1,int x2,int y2,
char *text,char *hostcmd)
{
    char buffer[256];
    setmem(buffer,256,0);
    mjfmt(buffer,sizeof(buffer),"!|1U%s%s%s%s0000<>%s<>%s",meganum[x1],meganum[y1],
    meganum[x2],meganum[y2],text,hostcmd);
    sendrip(buffer);
}


void
rip_button_style(int which,int rcolor)
{
    char buffer[120];

    setmem(buffer,120,0);
    switch (which) {
        case STYLE1:
        mjfmt(buffer,sizeof(buffer),"!|1B3C0K02010Q030E000F08%s0000000000003C|Y00000100",meganum[rcolor]);
        break;
        
        case DEFINED:
        mjfmt(buffer,sizeof(buffer),"!|1B00000200LC030F000F08%s00000F07000000",meganum[rcolor]);
        break;
        
        case STYLE2:
        mjfmt(buffer,sizeof(buffer),"!|1B0A0A020302020E000F08%s00000000000008",meganum[rcolor]);
    }
    sendrip(buffer);
}

void
rip_bar(
int x1,int y1,int x2,int y2)
{
    char buffer[50];
    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|B%s%s%s%s",meganum[x1],meganum[y1],meganum[x2],meganum[y2]);
    sendrip(buffer);
}

void
rip_rectangle(
int x1,int y1,int x2,int y2)
{
    char buffer[50];
    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|R%s%s%s%s",meganum[x1],meganum[y1],meganum[x2],meganum[y2]);
    sendrip(buffer);
}

void
rip_move(int x1,int y1)
{
    char buffer[50];

    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|m%s%s",meganum[x1],meganum[y1]);
    sendrip(buffer);
}

void
rip_text(char *what)
{
    char buffer[120];

    setmem(buffer,120,0);
    mjfmt(buffer,sizeof(buffer),"!|T%s",what);
    sendrip(buffer);
}

void
rip_font_style(int font,int dir,int size)
{
    char buffer[50];

    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|Y%s%s%s00",meganum[font],meganum[dir],meganum[size]);
    sendrip(buffer);
}

void
rip_color(int rcolor)
{
    char buffer[50];
    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|c%s",meganum[rcolor]);
    sendrip(buffer);
}

void
rip_cbutton(char *what)
{
    char buffer[30];

    setmem(buffer,30,0);
    mjfmt(buffer,sizeof(buffer),"%s^M",what);
    rip_button(buttonx[boxctr],buttony[boxctr],0,0,what,buffer);
    boxctr++;
    if (boxctr > 9) {
        boxctr=0;
    }
}

void
rip_resetboxes(void)
{
    rip_kill_mouse_fields();
    rip_query("$RMF$");
    boxctr=0;
}

void
rip_clrboxes(void)
{
    int ctr;
    for (ctr=boxctr; ctr < 10; ctr++) {
        rip_cbutton("");
    }
}

void
rip_query(char *query)
{
    char buffer[50];

    setmem(buffer,50,0);
    mjfmt(buffer,sizeof(buffer),"!|1%c0000%s",27,query);
    sendrip(buffer);
}

