/*****************************************************************************
 * MJWLIB.H - Mutants! v4.00: data file helper prototypes                    *
 *                                                                           *
 * Originally by Eric Furrer and MajorWare Inc. (with Jacek Bochenek)        *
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

#ifndef MJWLIB_H
#define MJWLIB_H

/* formatted print that cannot run past the destination */
VOID mjfmt(CHAR *dst,UINT siz,const CHAR *fmt,...);

/* strncpy() for fixed record fields: zero fill, and always terminated */
VOID mjcpy(CHAR *dst,UINT siz,const CHAR *src,UINT num);

/* call this routine to open up btrieve DAT files to the path set in
   the MSG file using the MSG file option DATPATH                    */
BTVFILE *mjw_opnbtv(char *path,char *filename,int size);

#endif
