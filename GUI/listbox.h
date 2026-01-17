/***************************************************************************
                          listbox.h  -  description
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

#ifndef LISTBOX_H
#define LISTBOX_H

//class colorAttribute;

#include "display.h"
#include "guielement.h"
#include "listboxentry.h"
#include <vector>
#include <string>
/**
  *@author Randy Hale
  */

class listBox : public guiElement  {
public: 
    listBox();
    listBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1);
    listBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, bool drawBox1);
    listBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, int maxlength1);
    listBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, int maxlength1, bool drawBox1);

    virtual ~listBox();
    string getLabel();
    void setLabel(string lab);

    int getMaxLength();
    void setMaxLength(int len);

    int getMaxHeight();
    void setMaxHeight(int high);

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

    colorAttribute getBoxColor();
    void setBoxColor(colorAttribute hue);

    void setDisplay(display *dis);
    display *getDisplay();

    vector <listBoxEntry*> getVector();

    //virtual string getData();
    //virtual string getType();

    //virtual void show();
    //virtual int getSelection();
    //virtual int getSelectionVal();
    virtual void setSelection(int sel);
    //virtual void handleSelection(int sel);

    int maxWidth();

    bool getDrawBox();
    void setDrawBox(bool drawBox1);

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
    colorAttribute boxColor;

    int startX;
    int startY;

    int width;

    int maxLength;
    int maxHeight;

    int selection;

    bool drawBox;
private:
    vector <listBoxEntry*> data;
};

#endif
