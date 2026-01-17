/***************************************************************************
                          colorAttribute.h  -  description
                             -------------------
    begin                : Thu Oct 30 2003
    copyright            : (C) 2003 by Randy Hale
    email                : rhale78@charter.net
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/
#ifndef COLORATTRIBUTE_H
#define COLORATTRIBUTE_H

class colorAttribute
{
    public:

    colorAttribute();
    colorAttribute(short background1, short foreground1);
    
    short background;
    short foreground;
};

#endif
