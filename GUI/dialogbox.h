/***************************************************************************
                          dialogbox.h  -  description
                             -------------------
    begin                : Fri Dec 5 2003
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

#ifndef DIALOGBOX_H
#define DIALOGBOX_H

#include <vector>
#include <string>
#include "screen.h"
#include "display.h"
#include "guielement.h"
#include "listbox.h"

/**
  *@author Randy Hale
  */

class dialogBox {
public: 
    dialogBox();

    dialogBox(string title1,int startx1,int starty1,int width1,int height1);
    dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1);

    dialogBox(string title1,int startx1,int starty1,int width1,int height1, bool drawBox1);
    dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1, bool drawBox1);

    dialogBox(string title1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1);
    dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1);

    dialogBox(string title1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1, bool drawBox1);
    dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1, bool drawBox1);

    string getTitle();
    void setTitle(string title1);

    int getStartX();
    void setStartX(int startx1);

    int getStartY();
    void setStartY(int starty1);

    int getWidth();
    void setWidth(int width1);

    int getHeight();
    void setHeight(int height1);

    int getType();
    void setType(int type1);
    
    int getSelection();

    ~dialogBox();

    display* getDisplay();
    void setDisplay(display* dis);

    void show();
    void hide();

    colorAttribute getBoxColor();
    void setBoxColor(colorAttribute hue);

    colorAttribute getTitleColor();
    void setTitleColor(colorAttribute hue);

    colorAttribute getSelectionColor();
    void setSelectionColor(colorAttribute hue);
    
private:
    uimenu * selectType();

    display * displayType;

    string title;
        
    int startx;
    int starty;

    int width;
    int height;

    int selection;

    int type;
    
    bool drawBox;

    vector <guiElement*> elements;

    colorAttribute boxColor;
    colorAttribute titleColor;
    colorAttribute selectionColor;
};

#endif
