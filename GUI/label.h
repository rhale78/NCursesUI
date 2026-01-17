/***************************************************************************
                          label.h  -  description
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

#ifndef LABEL_H
#define LABEL_H

#include "colorAttribute.h"
#include "display.h"
#include "guielement.h"

/**
  *@author Randy Hale
  */

class label : public guiElement  {
public: 
    label();
    label(string text1, int startx1, int starty1);
    virtual ~label();
    
    colorAttribute getTextColor();
    void setTextColor(colorAttribute hue);

    string getText();
    void setText(string text1);

    //string getType();
    //string getData();

    //void show();

    void setDisplay(display * dis);

    virtual string getType();
    virtual string getData();

    virtual void handleSelection(int select);
    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void show();
    
private:
    display * displayType;
    
    colorAttribute textColor;

    string text;

    int startx;
    int starty;
};

#endif
