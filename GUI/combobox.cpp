/***************************************************************************
                          combobox.cpp  -  description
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

#include "combobox.h"

comboBox::comboBox()
:guiElement()
{
    selection=0;
}

comboBox::comboBox(string label1, vector <string*> data1,int startx1, int starty1)
:guiElement()
{
    label=label1;
    data=data1;
    startx=startx1;
    starty=starty1;
    selection=0;
    arrowColor.background=0;
    arrowColor.foreground=7;
    selectionColor.background=7;
    selectionColor.foreground=0;
}

comboBox::comboBox(string label1, vector <string*> data1, int startx1, int starty1, int maxlength1)
:guiElement()
{
    label=label1;
    data=data1;
    startx=startx1;
    starty=starty1;
    maxLength=maxlength1;
    selection=0;
    arrowColor.background=0;
    arrowColor.foreground=7;
    selectionColor.background=7;
    selectionColor.foreground=0;


}

comboBox::~comboBox()
{}

string comboBox::getLabel()
{
    return label;
}

void comboBox::setLabel(string lab)
{
    label=lab;
}

int comboBox::getMaxLength()
{
    return maxLength;
}

void comboBox::setMaxLength(int len)
{
    maxLength=len;
}

int comboBox::getStartX()
{
    return startx;
}

void comboBox::setStartX(int x)
{
    startx=x;
}

int comboBox::getStartY()
{
    return starty;
}

void comboBox::setStartY(int y)
{
    starty=y;
}

colorAttribute comboBox::getLabelColor()
{
    return labelColor;
}

void comboBox::setLabelColor(colorAttribute hue)
{
    labelColor=hue;
}

colorAttribute comboBox::getFormColor()
{
    return formColor;
}

void comboBox::setFormColor(colorAttribute hue)
{
    formColor=hue;
}

colorAttribute comboBox::getTextColor()
{
    return textColor;
}

void comboBox::setTextColor(colorAttribute hue)
{
    textColor=hue;
}

colorAttribute comboBox::getArrowColor()
{
    return arrowColor;
}

void comboBox::setArrowColor(colorAttribute hue)
{
    arrowColor=hue;
}

colorAttribute comboBox::getSelectionColor()
{
    return selectionColor;
}

void comboBox::setSelectionColor(colorAttribute hue)
{
    selectionColor=hue;
}

void comboBox::setDisplay(display *dis)
{
    displayType=dis;
}

display *comboBox::getDisplay()
{
    return displayType;
}

string comboBox::getData()
{
    //return new string(data[selection]);
}

string comboBox::getType()
{
    return "combo";
}

int comboBox::maxWidth()
{
    int size=1;
    for(unsigned int j=0;j<data.size();j++)
    {
        int tmpsize=data.size();
        if(tmpsize>size)
        {
            size=tmpsize;
        }
    }
    return size;
}

void comboBox::show()
{
    displayType->locate(starty,startx);
    displayType->color(labelColor);
    displayType->print(label.c_str());

    displayType->locate(starty,startx+label.size()+1);
    displayType->color(formColor);

    int size1;
    if(maxLength<=1)
    {
        size1=maxWidth();
    }
    else
    {
        size1=maxLength;
    }

    string tmp=displayType->padd("",size1);
    displayType->print(tmp.c_str());    

    displayType->locate(starty,startx+label.size()+1+size1+1);
    displayType->color(arrowColor);

    displayType->locate(starty,startx+label.size()+1);
    string *obj=data[selection];
    displayType->print(obj->c_str());
    
    if(selection>=1)
    {
        displayType->print("-");
    }

    displayType->locate(starty,startx+label.size()+1+size1+2);
    displayType->color(arrowColor);

    if(selection<=data.size())
    {
        displayType->print("+");
    }
}

int comboBox::getSelection()
{
    return displayType->getSelection(this);
}

void comboBox::handleSelection(int sel)
{
    
}

vector <string*> comboBox::getVector()
{
    return data;
}

void comboBox::setSelection(int sel)
{
    selection=sel;
}

int comboBox::getSelectionVal()
{
    return selection;
}