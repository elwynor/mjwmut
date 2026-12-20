/*****************************************************************************
 * MJWLIB.C - Mutants! v4.00: data file helpers                              *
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

#include "gcomm.h"
#include "majorbbs.h"
#include "layer.h"
#include "mjwlib.h"
#include <stdarg.h>
#include "string.h"


/* call this routine to open up btrieve DAT files to the path set in
   the MSG file using the MSG file option DATPATH
   ie:   mjw_opnbtv(getmsg(MJWPATH),"FILENAME.DAT",sizeof(structure));     */


BTVFILE *
mjw_opnbtv(
char *path,
char *filename,
int size)
{
    char buffer[100];
    mjfmt(buffer,sizeof(buffer),"%s\\%s",path,filename);
    return(opnbtv(buffer,(USHORT)size));
}


/* formatted print that cannot run past the destination */

VOID
mjfmt(
CHAR *dst,
UINT siz,
const CHAR *fmt,...)
{
    va_list ap;
#ifndef __BUILDV10MODULE
    static CHAR work[2048];
#endif

    va_start(ap,fmt);
#ifdef __BUILDV10MODULE
    vsnprintf(dst,siz,fmt,ap);
#else
    vsprintf(work,fmt,ap);
    stlcpy(dst,work,siz);
#endif
    va_end(ap);
}

/* strncpy() for fixed record fields: zero fill, and always terminated */

VOID
mjcpy(
CHAR *dst,
UINT siz,
const CHAR *src,
UINT num)
{
    UINT lim;

    lim=(num < siz) ? num+1 : siz;
    setmem(dst,lim,0);
    stlcpy(dst,src,lim);
}
