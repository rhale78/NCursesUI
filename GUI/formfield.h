/***************************************************************************
                          formfield.h  -  description
                             -------------------
    begin                : Tue Nov 4 2003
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

#ifndef FORMFIELD_H
#define FORMFIELD_H

#include <string>
#include "guielement.h"
#include "colorAttribute.h"
#include "display.h"

/**
  *@author Randy Hale
  */

class formField : public guiElement  {
public:
	formField();
    formField(string label1, int startx1, int starty1, int maxlength1);
    formField(string label1, string data1, int startx1, int starty1, int maxlength1);
	virtual ~formField();

    string getLabel();
    void setLabel(string lab);
    int getMaxLength();
    void setMaxLength(int len);
    int getStartX();
    void setStartX(int x);
    int getStartY();
    void setStartY(int y);
    void setData(string data1);
    colorAttribute getLabelColor();
    void setLabelColor(colorAttribute hue);
    colorAttribute getFormColor();
    void setFormColor(colorAttribute hue);
    colorAttribute getTextColor();
    void setTextColor(colorAttribute hue);

    void setDisplay(display *dis);
    display *getDisplay();

    //virtual string getData();
    //virtual string getType();
    
    //virtual void show();
    //virtual int getSelection();
    //virtual int getSelectionVal();
    //virtual void handleSelection(int sel);

    virtual int handleInput(int input, int pos);
    
    virtual int getInput();
    virtual char getDisplayChar(int input);

    virtual void handleBackspace(string tmpdata);

    virtual string getType();
    virtual string getData();

    virtual void handleSelection(int select);
    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void show();

protected:
    display *displayType;

    string label;
    
    colorAttribute labelColor;
    colorAttribute formColor;
    colorAttribute textColor;

    int startx;
    int starty;

    int maxLength;    
};

#endif
