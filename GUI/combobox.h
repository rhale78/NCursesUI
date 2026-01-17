/***************************************************************************
                          combobox.h  -  description
                             -------------------
    begin                : Sat Nov 29 2003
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

#ifndef COMBOBOX_H
#define COMBOBOX_H

#include <vector>
#include "display.h"
#include "guielement.h"

/**
  *@author Randy Hale
  */

class comboBox : public guiElement  {
public: 
    comboBox();
    comboBox(string label1, vector <string*> data, int startx1, int starty1);
    comboBox(string label1, vector <string*> data, int startx1, int starty1, int maxlength1);
    virtual ~comboBox();

    string getLabel();
    void setLabel(string lab);

    int getMaxLength();
    void setMaxLength(int len);

    int getStartX();
    void setStartX(int x);
    int getStartY();
    void setStartY(int y);

    colorAttribute getLabelColor();
    void setLabelColor(colorAttribute hue);

    colorAttribute getFormColor();
    void setFormColor(colorAttribute hue);

    colorAttribute getTextColor();
    void setTextColor(colorAttribute hue);

    colorAttribute getArrowColor();
    void setArrowColor(colorAttribute hue);

    colorAttribute getSelectionColor();
    void setSelectionColor(colorAttribute hue);
    
    void setDisplay(display *dis);
    display *getDisplay();

    vector <string*> getVector();
    
    //virtual string getData();
    //virtual string getType();

    //virtual void show();
    //virtual int getSelection();
    //virtual int getSelectionVal();
    virtual void setSelection(int sel);
    //virtual void handleSelection(int sel);

    int maxWidth();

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
    colorAttribute arrowColor;
    colorAttribute selectionColor;
    
    int startx;
    int starty;

    int maxLength;

    int selection;
private:
    vector <string*> data;
};

#endif
