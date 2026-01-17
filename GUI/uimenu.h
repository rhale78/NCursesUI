//using namespace std;

/***************************************************************************
                          uimenu.h  -  description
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
#ifndef uimenu_H
#define uimenu_H

class display;
class guiElement;
class uimenu;

#include <vector>
#include <string>

#include "menuentry.h"
#include "colorAttribute.h"
#include <string>
#include "display.h"
#include "guielement.h"

//extern display displayType;

/**
  *@author Randy Hale
  */
  
class uimenu:public guiElement
{
public:
    uimenu();
    uimenu(const char* titleval, vector<menuEntry> menuEntriesval, int startxval=1, int startyval=1, bool drawBoxval=true);
    uimenu(const char*titleval, vector<menuEntry> menuEntriesval,display *dis);
    uimenu(const char* titleval, vector<menuEntry> menuEntriesval, int startxval, int startyval, bool drawBoxval, display* dis);

    virtual ~uimenu();

    virtual void show();

    virtual int getSelection();
    virtual int getSelectionVal();

    virtual void handleSelection(int selection);

    void setDisplay (display* dis);

    void setBorderColor(colorAttribute border);
    void setTextColor(colorAttribute text);
    void setHighlightColor(colorAttribute highlight);
    void setTitleColor(colorAttribute titlevar);

    colorAttribute getBorderColor();
    colorAttribute getTextColor();
    colorAttribute getHighlightColor();
    colorAttribute getTitleColor();

    void setHighlightPosition(int pos);
    int getHighlightPosition();

    vector <menuEntry> getEntries();

    int getStartX();
    int getStartY();

    int getWidth();

    string getType();
    string getData();
protected:
     colorAttribute borderColor, highlightColor, textColor, titleColor;
     display* displayType;
     bool drawBox;
     vector<menuEntry> menuEntries;
     int highlightPosition;
     int startX;
     int startY;
     string title;
     int length;
     int width;
private:
    int maxWidth();

};

#endif
