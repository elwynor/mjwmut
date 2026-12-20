/*****************************************************************************
 * MJWRIPH.H - Mutants! v4.00: RIP prototypes                                *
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

int  mrpmain(void);
void sendrip(char *what);
int  ifitsrip(void);

void rip_initialize(void);
void rip_reset_windows(void);
void rip_text_window(int x1, int y1, int x2, int y2, int size);
void rip_viewport(int x1, int y1, int x2, int y2);
void rip_kill_mouse_fields(void);
void rip_button(int x1, int y1, int x2, int y2, char *test, char *hostcmd);
void rip_button_style(int which, int color);
void rip_bar(int x1, int y1, int x2, int y2);
void rip_rectangle(int x1, int y1, int x2, int y2);
void rip_move(int x1, int y1);
void rip_text(char *text);
void rip_font_style(int font, int dir, int size);
void rip_color(int color);
void rip_cbutton(char *what);
void rip_resetboxes(void);
void rip_clrboxes(void);
void rip_query(char *query);
void isusrrip(void);

#define STYLE1   0
#define DEFINED  1
#define STYLE2   2

extern int riponflag[256];
