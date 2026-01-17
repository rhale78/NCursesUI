/***************************************************************************
                          listboxline.h  -  description
                             -------------------
    begin                : Thu Dec 4 2003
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

#ifndef LISTBOXLINE_H
#define LISTBOXLINE_H

#include <string>
#include "colorAttribute.h"


/**
  *@author Randy Hale
  */

class listBoxLine {
public: 
    listBoxLine();
    listBoxLine(string data1);
    listBoxLine(string data1, colorAttribute color1);
    listBoxLine(string data1, colorAttribute textcolor1, colorAttribute highlightcolor1);
    
    ~listBoxLine();

    string getData();
    void setData(string data1);

    colorAttribute getTextColor();
    void setTextColor(colorAttribute color1);

    colorAttribute getHighlightColor();
    void setHighlightColor(colorAttribute color1);
private:
    string data;
    colorAttribute textcolor;
    colorAttribute highlightcolor;
};

#endif
