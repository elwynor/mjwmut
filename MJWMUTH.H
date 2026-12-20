/*****************************************************************************
 * MJWMUTH.H - Mutants! v4.00: structures and globals                        *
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

 
/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                                DEFINE'S                                 *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
#define HOSTILE doptions.aggress

#define EGG       -5    /* monster is an egg         */
#define HATCH     -4    /* monster is hatching       */
#define ENTERED   0     /* entered the game substate */
#define INMENUS   1     /* in the menu's substate    */ 
#define PLAYING   2     /* playing substate          */
#define SELCLASS  3     /* select class substate     */
#define KILLED    4     /* player is dead - reset    */
#define SCRKILL   8     // script killing

#define BAIT 265        /* monster bait              */

#define PLYROOM dun_getrm(dunwho->dunxc, dunwho->dunyc, dunwho->dunzc)                      /* players room                */
#define OTHROOM dun_getrm(dunoth->dunxc, dunoth->dunyc, dunoth->dunzc)
#define PLYCORD dunwho->dunxc, dunwho->dunyc, dunwho->dunzc                              /* player co-ordinates         */        
#define PLYNDIR dun_getrm(dunwho->dunxc+genx[dir], dunwho->dunyc+geny[dir], dunwho->dunzc+genz[dir])  /* player cord + direction */

#define SEX (dunwho->dunaptr.plysex == 0 ? "his" : "her")  /* what sex is player? */
#define SEX2 (dunwho->dunaptr.plysex == 0 ? "he" : "she")  /* he or her?          */

#define ITEMSCAN pitemptr[dunwho->dunite[i]]      /* search item  */

#define DUNTIME2 10   /* rtkick routine 1 in seconds */
#define DUNTIMER 5    /* rtkick routine 2 in seconds */
#define MONTIME 2     /* rtkick routine 3 in seconds */
#define DUNTIME3 5    /* rtkick routine 4 in seconds */
#define DUNTIME4 10   /* rtkick routine 5 in seconds */

#define MAXPLEVL 10   /* maximum player levels defined */

#define MAXCLASS 5    /* maximum player classes */

#define MAXSTR (dunwho->dunstr * 5)     /* maximum strength - player gets   */

#define SATAN   166                       /* the power monster              */
#define SATSWD  266                       /* power weapon                   */
#define SATARM  267                       /* power armor                    */                    

#define MAXSPELL 20                     /* maximum spells a player carries */

#define SWORD 0                         /* item = sword  */
#define SKULL 1                         /* item = skull  */
#define ARMOR 2                         /* item = armor  */
#define STAFF 3                         /* item = staff  */
#define KEY 4                           /* item = key    */
#define SCROLL 5                        /* item = scroll */
#define POTION 6                        /* item = potion */
#define MISC 7                          /* item = misc   */

#define VERSION mutants_version         /* mutants active version         */
#define BUFFER  sprint_buffer           /* buffer to hold text to sprintf */

#define YELLOW "[1;33m"
#define CYAN   "[1;36m"
#define WHITE  "[1;37m"
#define BLUE   "[1;34m"
#define GREEN  "[1;32m"
#define RED    "[1;31m"
#define GREY   "[0m"

#define NAMSIZ 30                      /* max name size of alias           */

#define WALK   0x00000001L             // walking through walls flag
#define LIGHT  0x00000002L             // player has light source
#define INVIS  0x00000004L             // player invisible
#define HIDDEN 0x00000008L             // player is hidden
#define DEAF   0x00000010L             // player deaf option
#define BLURB  0x00000020L             // player blurb option
#define ENCUMD 0x00000040L             // player encumbered


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                            PLAYER STRUCTURE                             *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

struct player {
  CHAR   dunname[30];          /* user id              */
  SHORT  duncla;               /* player/monster class */
  SHORT  dunxc;                /* x location           */
  SHORT  dunyc;                /* y location           */
  SHORT  dunzc;                /* z location           */
  SHORT  dunhp;                /* hit poSHORTs           */
  SHORT  maxhp;                /* max hp's             */
  SHORT  dunlev;               /* level                */
  LONG   dunscr;               /* experience           */
  SHORT  dunint;               /* intelegence          */
  SHORT  dunstr;               /* strength             */
  SHORT  dunwis;               /* wisdom               */
  SHORT  duncha;               /* charisma             */
  SHORT  duncon;               /* constitution         */
  SHORT  dundex;               /* dexterity            */
  SHORT  dunite[10];           /* items in sac         */
  SHORT  dunist[10];           /* item statistics      */
  SHORT  dunspe[20];           /* spells on hand       */
  SHORT  dunarm;               /* wearing armour       */
  SHORT  dunast;               /* armour stat          */
  LONG   dungold;              /* gold pieces          */
  LONG   spcomp;               /* spell components     */
  SHORT  dundead;              /* player dead flag     */
  SHORT  poison;      /* player poisoned      */
  char dunfre[200-156];
  
  struct dunarec {
    int plysex;              /* sex of player            */
    int exhaust;             /* exaustion level          */
    int totwt;               /* total wieght of items    */
    int lespe;               /* length of spell duration */
    int dunrsp;              /* readied spell            */
    int dunmsp;              /* is spell memorized       */
    int summon;              /* monster summoning        */
    int stt;                 /* player status            */
    int combat;              /* player cant exit->combat */
    int lstt;                /* reserved (unused)        */
    int pcomba;              /* who is player combatting */
    int displink;            // reserved (unused)
    unsigned long mutflags;  // general purpose flags
    long btvpos;             // current btrieve file position
    char dlmargv[3][20];     // last command issued
    int  dlmargc;            // number of args in dlmargv
    char scrans[10];         // answer for script
    char scrque[40];         // question to ask
    int tries;               // tries
    int main;                // from main?
  } dunaptr;
};

#define PLAYER struct player

typedef struct maprec {
  char play_map[10][10];
} PLAYMAP;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                            ROOM STRUCTURE                               *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
typedef struct proomrec {
  CHAR prmin[10];           /* room index (x)+(y)+(z)       */
  SHORT z;                  /* Z co-ordinate                */
  SHORT  numrmz;            /* number of rooms in Z         */
  SHORT  prmdir[4];         /* room direction               */
  SHORT  prmst;             /* room stat - fall etc         */
  SHORT  trade;             /* trading allowed here?        */
  SHORT  maint;             /* weopon maintenace allowed?   */
  SHORT  dark;              /* dark in room?                */
  SHORT  pitem[6];          /* items                        */
  SHORT  pitst[6];          /* item statistics              */
  CHAR portal[10];          /* portal to another section    */
  CHAR bared[30];           /* barred player from this room */
  CHAR sign[50];            /* a sign in an area            */
  CHAR prmfre[150-144];

} ROOMS;

typedef struct key4rec {
    SHORT z;
    SHORT maxz;
} KEY4;


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                        PLAYER CLASS STRUCTURE                           *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
typedef struct classrec { 
  char clanam[26];         /* class name */
  int  cminstr;            /* min str */
  int  cminint;            /* min int */
  int  cminwis;            /* min wis */
  int  cmindex;            /* min dex */
  int  cmincon;            /* min con */
  int  cmincha;            /* min cha */
  int  maxchp;             /* max hp's for class */
  int  plheal;             /* healing cost per level */
  int  ioncon;             /* ion consumption/10 secs */
  int  cansteal;           /* can user steal ? 3.10 -1 = NO otherwise what lev */
  int  killexempt;         /* exempt from killing rule ? 3.10 */
  long resscharge;         /* charge for ressurecting    3.10 */
} CLASS;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                        PLAYER LEVEL STRUCTURE                           *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
typedef struct levelrec {
  long reqexp[10];        /* required experience for that level */
  int  strinc[10];        /* strength incrementor               */
  int  intinc[10];        /* intellegence incrementor           */
  int  wisinc[10];        /* wisdom incrementor                 */
  int  dexinc[10];        /* dexterity incrementor              */
  int  coninc[10];        /* constitution incrementor           */
  int  chainc[10];        /* charisma incrementor               */
  int  mhpinc[10];        /* maximum hp incrementor             */
  int  mspell[10];        /* spell incrementor                  */
} LEVEL;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                            ITEM STRUCTURE                               *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
typedef struct pitemrec {
  LONG itemind;             /* item index           */
  CHAR pitnam[20];         /* item name            */
  SHORT  pddam;            /* damage item will do  */
  SHORT  pdspe;            /* special item + or -  */
  SHORT  pitty;            /* item type            */
  SHORT  pdsta;            /* item statistic       */
  LONG value;               /* value of item in gld */
  LONG fixval;              /* charge for repair    */
  SHORT  wieght;           /* item wieght          */
  SHORT  itmpad;           /* keeps the 44 byte record     */
} ITEMS;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                           SPELL STRUCTURE                               *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct pspelrec {
  char spenam[30];       /* spell name                      */
  int  spemem;           /* memorize time                   */
  int  hwords;           /* how many words needed to cast   */
  void (*spout)(void);   /* item routine call               */
  void (*dispel)(void);  /* dispelled call                  */
  long castcost;         /* casting cost in ion comps       */
  long durcost;          /* cost*level / sec to maint       */
  int  speitem;          /* item required for casting spell */
  int  hlpspell;         /* help for spells                 */
} SPELLS;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                         MONSTER CLASS STRUCTURE                         *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
typedef struct pmonsrec {
  LONG monind;                /* monster record number                  */
  CHAR monnam[20];           /* monster name                           */
  CHAR montal[20];           /* monster way of talking                 */
  CHAR monbat[30];           /* battle phrase                          */
  SHORT  monite[3];          /* what 3 items can a monster have?       */
  SHORT  monarm;             /* what armor can the monster wear?       */
  SHORT  monlev;             /* what level is this monster?            */
  CHAR monspe[30];           /* special attack phrase                  */
  SHORT  monatdm;            /* special attack damage                  */
  SHORT  monattu;            /* special attacks (higher = less freq)   */
  SHORT  monspell;           /* what spell does it have                */
  SHORT  spebon;             /* bonus + to items                       */
  SHORT  inc;                /* level incrementor                      */
} MONSTER;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                             STORES STRUCTURE                            *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct psalerec {
  CHAR rmind[10];          /* room index                    */
  CHAR namind[30];         /* player index                  */
  SHORT itsale[20];        /* items for sale                */
  SHORT itstat[20];        /* item stats                    */
  LONG markup;             /* markup of items when sold     */
  LONG markdown;           /* markdown of items when bought */
  LONG cash;               /* how much cash does store have */
  LONG taxrate;            /* taxed rate of store / night   */
  LONG sellval;            /* selling value                 */
  LONG security;           /* security of store             */
} SALES;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                         EVENT LOGS STRUCTURE                            *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct logrec {
  CHAR logind[30];         /* log index                     */
  CHAR logdes[100];        /* description of log            */
  SHORT logpad;            /* keeps the 136 byte record     */
  LONG logstat;            /* stat for functions            */
} LOGS;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                         HIGH SCORE STRUCTURE                            *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct dhghrec {
  CHAR hghnam[30];         /* name index          */
  SHORT hghpad;            /* keeps the 48 byte record      */
  LONG hghscr;             /* score index         */
  LONG hghwrth;            /* player worth        */
  SHORT highflag;          /* flag for high score */
  CHAR reserved[6];        /* reserved 4 byte ctr */
} DUNHGH;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                         KEYWORD HANDLER STRUCTURE                       *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct duncmd {
  char duncom[20];
  void (*dunout)(void);
  int  liveonly;
  int  sysonly;
  int  cmdhlp;
} COMMAND;


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                           SYSOP OPTIONS STRUCTURE                       *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
typedef struct syscorec {
    int  keyreq;                   // key required to do routine
    char syscom[10];               // sysop command
    void (*sysrout)(void);         // sysop routine
    int  syshelp;                  // sysop help message
} SYSOP;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                           CNF OPTIONS STRUCTURE                         *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct dunsyso {
  int maxmonst;
  int cachesize;
  long inisell;
  long startax;
  int stormu;
  int stormd;
  int dunclean;
  int range;
  int maxmove;
  int comtime;
  int monexp;
  int aggress;
  int mxwgt;
  long resthf;           // cost of ress. thief
  long resbar;           // cost of ress. barb.
  long reswiz;           // cost of ress. wizard
  long reswar;           // cost of ress. warrior
  long resmag;           // cost of ress. mage
  long crdrte;           // riblets needed for 1 credit
  long ionrte;           // riblets needed for 1 ion
  int  dsplog;           // display logon message
  int  dspcrd;           // display credit purchasing to console
  int  maxyr;            // maximum year a player can travel to
  int  penpl;            // penalize players if carrier dropped
  long maxplp;           // max points awarded for killing other user
  int  surcharge;        // credit surcharge
  int  monpollr;         // monster polling rate
  int  dsphead;          // show the monster head at start up?
  long booster;          // booster for monsters
  int levkill;           // difference in level to kill other players
  int satret;            // hit points left before retreat
  int scrkil;            // using script killing?
  int scrkiltm;          // time in between questions
} SYSOPT;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                           USER TABLE STRUCTURE                          *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
typedef struct temp_tab {
  int table;
} TABLE;

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                        REGENERATED ITEMS STRUCTURE                      *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/
 
 typedef struct regenrec {
   int regen_ptr[100];
   int regen_stat[100];
   int regen_size;
} REGEN;


typedef struct tabrec {           /* player hashing v3.0 */
    int x[200];
    int y[200];
    int who[200];
    int ctr;
} MONHASH;

extern int *comhash,            /* monster combat hashing for boosting 3.0 */
            comhctr;


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                                GLOBALS                                  *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

typedef struct ixxrec {
    int *x;
    int *y;
    int siz;
} IXX;


extern IXX ixx[80];

extern
int dusrnum, 
    dmargc, 
    plybas,
    monstart, 
    maxcreat, 
    nextmon, 
    monturn, 
    moncltu, 
    genx[], 
    geny[], 
    genz[], 
    hlpmsg, 
    dunsiz, 
    syssiz,
    qpollctr,
    sizspell, 
    gloflag, 
    maxtypes, 
    itemsiz,
    gpoll,
    gpollctr,
    mutstt;          // mutants module substate

extern 
int activate;

extern
char dmargv[20][200], 
     *gendir[],
     BUFFER[255],
     VERSION[],
     message[60];

extern PLAYER *dunwho,
               dunglb;

extern PLAYMAP *mutmap;

extern ROOMS proomptr,rooms;
	    
extern ITEMS *pitemptr;
extern CLASS classptr[];
extern SPELLS pspelptr[];
extern MONSTER *pmonsptr;
extern LEVEL levelptr[];
extern SALES psaleptr;
extern LOGS mlogptr;
extern DUNHGH dhghptr;
extern COMMAND dunarr[];
extern SYSOPT doptions;
extern REGEN regenptr;
extern TABLE *tableptr;
extern SYSOP sysop[];

extern BTVFILE *pplybb,
               *proombb,
               *psalebb,
               *plogbb,
               *dhghbb,
               *monsbb,
               *itembb;

extern MSGFILE dunmb;

extern int     gpolling,
               selfpoll;     // 2.31d

extern int unsigned each;
extern char **memheap;

extern int unsigned eachmh;
extern char **memheapmh;

extern int maxrooms[100];
extern KEY4 key4;

extern int satyr,
           satx,
           saty;

extern int seggctr;

extern int hcctr;   /* 3.0 */

extern long hcpollctr;

extern int merr; /* error trapping ; 3.0 */
extern int initz;


extern char *path;

// This is from V10 and VS2022, string literal const char * is a no-no - putting this here for WG32 compatibility
#ifndef CHAR_BUFFER
#define CHAR_BUFFER(name, size, lit)     CHAR name[size] = lit
#endif 

