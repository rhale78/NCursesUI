using namespace std;

/***************************************************************************
                          uimenu.cpp  -  description
                             -------------------
    begin                : Fri Oct 31 2003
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
using namespace std;
#include "uimenu.h"
#include "guielement.h"

uimenu::uimenu()
:guiElement()
{
    borderColor.background=COLOR_BLACK;
    borderColor.foreground=COLOR_WHITE;
    textColor.background=COLOR_BLACK;
    textColor.foreground=COLOR_WHITE;
    highlightColor.background=COLOR_WHITE;
    highlightColor.foreground=COLOR_BLACK;
    titleColor.background=COLOR_BLACK;
    titleColor.foreground=COLOR_WHITE;
    highlightPosition=1;    
}

uimenu::uimenu(const char* titleval, vector<menuEntry> menuEntriesval, int startxval, int startyval, bool drawBoxval)
:guiElement()
{
    //guiElement();
    borderColor.background=COLOR_BLACK;
    borderColor.foreground=COLOR_WHITE;
    textColor.background=COLOR_BLACK;
    textColor.foreground=COLOR_WHITE;
    highlightColor.background=COLOR_WHITE;
    highlightColor.foreground=COLOR_BLACK;
    titleColor.background=COLOR_BLACK;
    titleColor.foreground=COLOR_WHITE;

    title=titleval;
    menuEntries=menuEntriesval;
    startX=startxval;
    startY=startyval;
    drawBox=drawBoxval;
    highlightPosition=1;
}

uimenu::uimenu(const char* titleval, vector<menuEntry> menuEntriesval, int startxval, int startyval, bool drawBoxval, display* dis)
:guiElement()
{
    //guiElement();
    borderColor.background=COLOR_BLACK;
    borderColor.foreground=COLOR_WHITE;
    textColor.background=COLOR_BLACK;
    textColor.foreground=COLOR_WHITE;
    highlightColor.background=COLOR_WHITE;
    highlightColor.foreground=COLOR_BLACK;
    titleColor.background=COLOR_BLACK;
    titleColor.foreground=COLOR_WHITE;

    title=titleval;
    menuEntries=menuEntriesval;
    startX=startxval;
    startY=startyval;
    drawBox=drawBoxval;
    highlightPosition=1;

    displayType=dis;
    //setDisplay(dis);
}

uimenu::uimenu(const char*titleval, vector<menuEntry> menuEntriesval,display *dis)
:guiElement()
{
    //guiElement();
    uimenu(titleval,menuEntriesval,1,1,true,dis);
}

uimenu::~uimenu()
{
}

int uimenu::maxWidth()
{
    int size=title.length();
    for(unsigned int j=0;j<menuEntries.size();j++)
    {
        int tmpsize=menuEntries[j].getEntry().length();
        if(tmpsize>size)
        {
            size=tmpsize;
        }
    }
    return size;
}

void uimenu::show()
{
    width=maxWidth()+5;

    if(drawBox==true)
    {
        displayType->color(borderColor);
        displayType->drawBox(startX,startY,startX+width,startY+menuEntries.size());
    }

    if(title!="\0")
    {
        displayType->color(titleColor);
        displayType->locate(startY,startX+1);
        const char* tmptitle=title.c_str();
        displayType->print(tmptitle);
    }

    for(unsigned int j=0;j<menuEntries.size();j++)
    {
        if(j!=highlightPosition-1)
        {
            displayType->color(textColor);
        }
        else
        {
            displayType->color(highlightColor);                
        }
        string text="("+menuEntries[j].getHotkey()+")";

        string tmp=menuEntries[j].getHotkey();
        text="("+tmp+")"+menuEntries[j].getEntry();

        displayType->locate(startY+1+j,startX+1);

        //text=padd(text,width);
        const char* texttmp=text.c_str();
        displayType->print(displayType->padd(texttmp,width).c_str());
    }
}

void uimenu::handleSelection(int selection)
{

}

void uimenu::setBorderColor(colorAttribute border)
{
    borderColor=border;
}

void uimenu::setTextColor(colorAttribute text)
{
    textColor=text;
}

void uimenu::setHighlightColor(colorAttribute highlight)
{
    highlightColor=highlight;
}

void uimenu::setTitleColor(colorAttribute titlevar)
{
    titleColor=titlevar;
}

colorAttribute uimenu::getBorderColor()
{
    return borderColor;
}

colorAttribute uimenu::getTextColor()
{
    return textColor;
}

colorAttribute uimenu::getHighlightColor()
{
    return highlightColor;
}

colorAttribute uimenu::getTitleColor()
{
    return titleColor;
}

void uimenu::setHighlightPosition(int pos)
{
    highlightPosition=pos;
}

int uimenu::getHighlightPosition()
{
    return highlightPosition;
}

vector <menuEntry> uimenu::getEntries()
{
    return menuEntries;
}

int uimenu::getStartX()
{
    return startX;
}

int uimenu::getStartY()
{
    return startY;
}

int uimenu::getWidth()
{
    return width;
}

int uimenu::getSelection()
{
    displayType->getSelection(this);
}

int uimenu::getSelectionVal()
{
    return highlightPosition;
}

void uimenu::setDisplay(display* dis)
{
    displayType=dis;
}

string uimenu::getType()
{
    return string("uiMenu");
}

string uimenu::getData()
{
    return string("");    
}