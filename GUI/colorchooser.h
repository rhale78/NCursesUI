/***************************************************************************
                          colorchooser.h  -  description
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

#ifndef COLORCHOOSER_H
#define COLORCHOOSER_H

#include "guielement.h"
#include "colorAttribute.h"
#include "display.h"

/**
  *@author Randy Hale
  */

class colorChooser : public guiElement  {
public: 
    colorChooser();
    colorChooser(int startx1, int starty1);

    //int getSelection();
    colorAttribute getSelectedColor();

    void setSelection(int row, int column);
    void setSelection(colorAttribute color1);

    //void show();

    void setDisplay(display *dis);
    display * getDisplay();

    virtual ~colorChooser();

    int getStartX();
    void setStartX(int startx1);

    int getStartY();
    void setStartY(int starty1);

    virtual string getType();
    virtual string getData();

    virtual void handleSelection(int select);
    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void show();
private:
    int startx;
    int starty;

    colorAttribute selected;

    display * displayType;
};

#endif
