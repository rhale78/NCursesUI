using namespace std;
/***************************************************************************
                          colorchooser.cpp  -  description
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

#include "colorchooser.h"

class display;


colorChooser::colorChooser()
{
}

colorChooser::colorChooser(int startx1, int starty1)
{
    startx=startx1;
    starty=starty1;
}

//get selection is done here as text display can't do a colorChooser
int colorChooser::getSelection()
{
    displayType->saveScreen();
    int key;

    do
    {
        displayType->drawBox(startx,starty,COLORS+2,COLORS+1);

        //this is slow
        for(int j=0;j<COLORS;j++)
        {
            for(int k=0;k<COLORS;k++)
            {
                displayType->color(k,j);
                displayType->locate(starty+j+1,startx+k+1);
                displayType->print(k);
            }
        }

        displayType->color(7,0);
        displayType->locate(starty+selected.background+1,startx+selected.foreground+1);
        displayType->print("*");

        key=displayType->getKey();

        if(key==KEY_RIGHT)
        {
            selected.foreground=(selected.foreground+1) % COLORS;
        }
        else if(key==KEY_LEFT)
        {
            selected.foreground=(selected.foreground-1) % COLORS;
        }
        else if(key==KEY_UP)
        {
            selected.background=(selected.background-1) % COLORS;
        }
        else if(key==KEY_DOWN)
        {
            selected.background=(selected.background+1) % COLORS;
        }
        else
        {
            key=-key;
        }
    }while(key>0);

    displayType->restoreScreen();
    return key;
}

colorAttribute colorChooser::getSelectedColor()
{
    return selected;
}

int colorChooser::getSelectionVal()
{
    return 0;
}

void colorChooser::handleSelection(int sel)
{
    
}

void colorChooser::setSelection(int row, int column)
{
    selected.foreground=column;
    selected.background=row;
}

void colorChooser::setSelection(colorAttribute color1)
{
    selected=color1;
}

void colorChooser::show()
{
    getSelection();
}

void colorChooser::setDisplay(display *dis)
{
    displayType=dis;
}

display * colorChooser::getDisplay()
{
    return displayType;
}

colorChooser::~colorChooser()
{
    
}

int colorChooser::getStartX()
{
    return startx;
}

void colorChooser::setStartX(int startx1)
{
    startx=startx1;
}

int colorChooser::getStartY()
{
    return starty;
}

void colorChooser::setStartY(int starty1)
{
    starty=starty1;
}

string colorChooser::getData()
{
    return "";
}

string colorChooser::getType()
{
    return "colorChooser";
}