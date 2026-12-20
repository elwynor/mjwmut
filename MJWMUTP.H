/*****************************************************************************
 * MJWMUTP.H - Mutants! v4.00: prototypes                                    *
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
 *                           MUTANTS.C PROTOTYPING                         *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

struct player *getply(int who);

struct tabrec *gethash(int who);

void dun_info(void),
     dun_game(void),
     dun_surcharge(void),
     dun_power(void),
     dun_killp(void),
     chk_staff(void),
     dun_barr(void),
     dun_aspe(void),
     dun_trade(void),
     dun_maint(void),
     dun_sdark(void),
     dun_sitem(void),
     dun_port(void),
     dun_door(void),
     dun_resetw(void),
     dun_desc(void),
     dun_dirh(void),
     dun_sys(void),
     dun_mapw(void),
     dun_gbye(void),
     dun_look(void),
     dun_who(void),
     dun_mrkd(void),
     dun_stat(void),
     dun_inv(void),
     dun_deaf(void),
     dun_blurb(void),
     dun_item(void),
     dun_drop(void),
     dun_get(void),
     dun_thro(void),
     dun_sign(void),
     dun_comb(void),
     dun_attk(void),
     dun_wiel(void),
     dun_lspe(void),
     dun_wear(void),
     dun_remo(void),
     dun_unst(void),
     dun_sell(void),
     dun_appr(void),
     dun_cost(void),
     dun_fix(void),
     dun_score(void),
     dun_buy(void),
     dun_repo(void),
     dun_stok(void),
     dun_inst(void),
     dun_mrku(void),
     dun_with(void),
     dun_depo(void),
     whatsnew(void),
     dun_bury(void),
     dun_talk(void),
     dun_ress(void),
     dun_open(void),
     dun_clos(void),
     dun_lock(void),
     dun_unlo(void),
     dun_conv(void),
     dun_heal(void),
     dun_adis(void),
     dun_drnk(void),
     dun_trav(void),
     dun_stea(void),
     dun_telp(void),
     dun_secr(void),
     dun_strs(void),
     dun_high(void),
     dun_cmds(void),
     dun_syssale(void),
     dun_help(void),
     doreset(void),
     dun_walk(void),
     dun_copy(char file_read[], char file_write[]);

int  drawit(void),
     buyions(void);

int buycreds(void);
     
int pasearch(char *command);
     
     

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                            MUTUTILS.C PROTOTYPING                       *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/



char *dun_aoran(char parm1[], int parm2),
     *dun_form(int dunm1),
     *dun_getrm(int dunx, int duny, int dunz),
     *dun_ing(char *dunm1);
     
void dispclass(void),
     prf_msg(int who,...),
     dun_msg(int who,...),
     dun_hlp(void),
     updcas(void),
     dun_sply(char pid[], char proom[], int which),
     dun_dam(int pusat, int pusdef, int itemcl),
     dun_dam2(int pusat, int pusdef, int howmuch, int special),
     dun_kill(int pwhod, int pwhok),
     dun_levinv(int pwho),
     dun_outply(int dunm),
     dun_outdun(char dunroom[], int exp1, int exp2, int noise),
     dun_noise(char dunroom[], int noise),
     dun_regni(void),
     dun_spre(void),
     fade2blk(int parm1),
     dun_log(char *who, char *log, long stat),
     dun_flulog(void),
     dun_levinc(int pwho),
     dun_creusr(void),
     dun_resply(int wclass),
     dun_chknlig(void),
     dun_crm(int dunx, int duny, int dunz),
     dun_iniply(void),
     dun_saveply(void),
     dun_sale(char area[]),
     dun_plyrem(int who),
     dun_punusr(void),
     dun_telm(char *what),
     dun_clrmap(void),
     dun_mapit(int x, int y);

long dun_worth(int stat, int itptr),
     dun_howgood(int itptr, int itsta);
     

void  dun_timer(void),
      dun_timer2(void),
      dun_monbait(void),
      dun_montime(void);
 
int  dun_load(char *pldrm),
     dun_isply(char *pid),
     dun_ispel(char *parm1),
     dun_rand(int number),
     dun_chkhit(int who, int itmem),
     dun_chklight(int who),
     dun_getdir(char dir[]),
     dun_armor(int plynum),
     dun_ifloor(char *dunx, int which),
     dun_ihand(char *dunx, int num),
     dun_areaok(int retval),
     dun_mark(int which),
     sys_hlp(void),
     dun_dark(int where);

VOID initrnd(VOID);
INT getrnd(INT lo, INT hi);
#ifdef __BUILDV10MODULE
INT random(INT hi);
#endif

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                          MUTSPELL.C PROTOTYPING                         *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void dun_memo(void),
     dun_cast(void),
     dun_ench(void),
     dun_ligs(void),
     dun_dismag(void),
     dun_darks(void),
     dun_invi(void),
     dun_ices(void),
     dun_forc(void),
     dun_write(void),
     dun_clone(void),
     dun_summ(void),
     dun_comm(void),
     dun_clai(void),
     dun_mdex(void),
     dun_hstr(void),
     dun_lich(void),
     dun_mesw(void),
     dun_searc(void),
     dun_find(void),
     dun_hide(void),
     dun_pois(void),
     dun_dispell(void),
     dun_dislig(void),
     dun_disin(void),
     dun_nodex(void),
     dun_nostr(void),
     dun_nhide(void),
     dun_rdsc(void);
     

/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                           MUTSTAFF.C PROTOTYPING                        *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void  dun_staf(void),
      dun_stcre(int dir);
          


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                          MUTDEF.C PROTOTYPING                           *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void dungdef(void);     


/*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*
 *                            MUTMONS.C PROTOTYPING                        *
 *~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*/

void dun_inimon(char *ptemp, int which),
     dun_genmo(int which,int level),
     dun_monat(int duid),
     dun_monpick(void),
     dun_mondrop(void),
     dun_monroam(void),
     dun_monfol(int dwho),
     dun_monret(int dwho),
     dun_monatt(void),
     dun_monrem(void),
     dun_monwear(void),
     dun_monconv(void),
     dun_moncast(void),
     dun_monconf(int who),
     dun_mondumb(void),
     dun_monheal(void),
     dun_reposys(void);
     
     
void dun_scan(void);
void monspoll(void);
void rip_enter(void);
void rip_class(void);
void riponoff(void);
void polladjust(void);

void dun_unsec(void);

// 2.40
void mons2egg(int who);
void updmons(void);
void dun_give(void);
void dun_cure(void);
void dun_cp(void);
void dun_sysdesc(void);
void dun_renew(void);
void dun_pl(void);
void sendemail(void);


/* v 3.00 */

int newhash(int level);
void remhash(int who);
void addcomhash(int who);
void remcomhash(int who);
void plyexits(int who);
void remcomhash(int who);
void remchhash(int who);
void dun_boost(void);
void hypercombat(void);

long getamount(int p1,int p2);

/* v3.01e */

void chksat(void);
void warpmon(int wply);
void scrkill(void);
void proscan(void);
void showscqu(int who);
void scrkill2(int who);


BTVFILE *m_opnbtv(char *filename,int size);

#include "mjwlib.h"
