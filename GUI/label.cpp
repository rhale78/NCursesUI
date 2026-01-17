using namespace std;
/***************************************************************************
                          label.cpp  -  description
                             -------------------
    begin                : Sat Dec 6 2003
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

#include "label.h"

label::label()
{
}

label::label(string text1, int startx1, int starty1)
{
    text=text1;
    startx=startx1;
    starty=starty1;
}

label::~label()
{
}

colorAttribute label::getTextColor()
{
    return textColor;
}

void label::setTextColor(colorAttribute hue)
{
    textColor=hue;
}

string label::getText()
{
    return text;
}

void label::setText(string text1)
{
    text=text1;
}

string label::getType()
{
    return "label";
}

string label::getData()
{
    return text;
}

void label::show()
{
    displayType->color(textColor);
    displayType->locate(starty,startx);
    displayType->print(text.c_str());
}

void label::setDisplay(display * dis)
{
    displayType=dis;
}

int label::getSelection()
{
    return 0;
}

int label::getSelectionVal()
{
    return 0;
}

void label::handleSelection(int sel)
{
    
}