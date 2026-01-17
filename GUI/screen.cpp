/***************************************************************************
                          screen.cpp  -  description
                             -------------------
    begin                : Mon Nov 3 2003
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

#include "screen.h"

screen::screen(vector <guiElement*> elementsa)
{
    elements=elementsa;
}
screen::~screen()
{
}

void screen::displayScreen()
{
    displayType->center(title.c_str(),1);

    for(unsigned int j=0;j<elements.size();j++)
    {
        guiElement *element=elements[j];
        element->show();
    }
}

void screen::setDisplay(display* dis)
{
    displayType=dis;

    for(unsigned int j=0;j<elements.size();j++)
    {
        guiElement *element=elements[j];
        //element.setDisplay(dis);
    }
}

display* screen::getDisplay()
{
    return displayType;
}

int screen::handleScreen()
{
    if(elements.size()==0)
    {
        return 0;
    }
    
    int j=0;

    int key;
    do
    {
        guiElement *element=elements[j];
        if(element->getType()=="label")
        {
            j=j+1;
            continue;
        }
        key=element->getSelection();
        if(key<0)
        {
            if(key==-9)     //tab
            {
                j=j+1;
            }
            else if(key==-KEY_RIGHT)
            {
                j=j+1;
            }
            else if(key==-KEY_LEFT)
            {
                j=j-1;
            }
            /* else if(key==-SHIFT_TAB) //unknown key
            {
                j=j-1;
            }*/
        }
        else
        {
            element->handleSelection(key);
        }

        if((unsigned int)j+1>elements.size())
        {
            j=0;
        }
        else if(j<0)
        {
            j=elements.size()-1;
        }
    }while((char)key!=27&&key!=KEY_F(10));
}
