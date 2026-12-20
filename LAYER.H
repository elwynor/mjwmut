/*****************************************************************************
 * LAYER.H - Mutants! v4.00: DFA compatibility layer                         *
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

#define BTVFILE         DFAFILE
#define MSGFILE         HMCVFILE

#define opnbtv(n,s)     dfaOpen(n,s,NULL)
#define setbtv(x)       dfaSetBlk(x)
#define rstbtv()        dfaRstBlk()
#define absbtv()        dfaAbs()
#define aabbtv(a,b,c)   dfaAcqAbs(a,b,c)
#define updbtv(x)       dfaUpdate(x)
#define insbtv(x)       dfaInsert(x)
#define delbtv()        dfaDelete()
#define clsbtv(x)       dfaClose(x)
#define qeqbtv(a,b)     dfaQueryEQ(a,b)
#define qnxbtv()        dfaQueryNX()
#define qprbtv()        dfaQueryPR()
#define qlobtv(a)       dfaQueryLO(a)
#define qhibtv(a)       dfaQueryHI(a)
#define gcrbtv(a,b)     dfaAbsRec(a,b)
#define upvbtv(a,b)     dfaUpdateV(a,b)
#define invbtv(a,b)     dfaInsertV(a,b)
#define acqbtv(a,b,c)   dfaAcqEQ(a,b,c)
#define geqbtv(a,b,c)   dfaGetEQ(a,b,c)
#define gabbtv(a,b,c)   dfaGetAbs(a,b,c)
#define acqbtv(a,b,c)   dfaAcqEQ(a,b,c)
#define aqnbtv(a)       dfaAcqNX(a)
#define gltbtv(a,b,c)   dfaGetLT(a,b,c)
#define qltbtv(a,b)     dfaQueryLT(a,b)
