using namespace std;
/***************************************************************************
                          listboxline.cpp  -  description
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

#include "listboxline.h"

class colorAttribute;

listBoxLine::listBoxLine()
{
    data="";
    textcolor.foreground=7;
    textcolor.background=0;
    highlightcolor.foreground=textcolor.background;
    highlightcolor.background=textcolor.foreground;
}

listBoxLine::listBoxLine(string data1)
{
    data=data1;
    textcolor.foreground=7;
    textcolor.background=0;
    highlightcolor.foreground=textcolor.background;
    highlightcolor.background=textcolor.foreground;
}

listBoxLine::listBoxLine(string data1, colorAttribute textcolor1)
{
    data=data1;
    textcolor=textcolor1;
    highlightcolor.foreground=textcolor.background;
    highlightcolor.background=textcolor.foreground;
}

listBoxLine::listBoxLine(string data1, colorAttribute textcolor1, colorAttribute highlightcolor1)
{
    data=data1;
    textcolor=textcolor1;
    highlightcolor=highlightcolor1;
}

listBoxLine::~listBoxLine()
{}

string listBoxLine::getData()
{
    return data;
}

void listBoxLine::setData(string data1)
{
    data=data1;
}

colorAttribute listBoxLine::getTextColor()
{
    return textcolor;
}

void listBoxLine::setTextColor(colorAttribute color1)
{
    textcolor=color1;    
}

colorAttribute listBoxLine::getHighlightColor()
{
    return highlightcolor;
}

void listBoxLine::setHighlightColor(colorAttribute color1)
{
    highlightcolor=color1;
}
