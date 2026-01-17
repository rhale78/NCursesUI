/***************************************************************************
                          colorAttribute.cpp  -  description
                             -------------------
    begin                : Thu Nov 6 2003
    copyright            : (C) 2003 by Randy Hale
    email                : rhale78@charter.net
 ***************************************************************************/
#include "colorAttribute.h"
/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/
colorAttribute::colorAttribute()
{
    
}

colorAttribute::colorAttribute(short foreground1, short background1)
{
    foreground=foreground1;
    background=background1;
}