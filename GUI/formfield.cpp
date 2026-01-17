using namespace std;
/***************************************************************************
                          formfield.cpp  -  description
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

#include "formfield.h"

formField::formField()
:guiElement()
{
    label="";
    startx=0;
    starty=0;
    maxLength=0;
    labelColor=colorAttribute(COLOR_WHITE,COLOR_BLACK);
    textColor=colorAttribute(COLOR_WHITE,COLOR_BLACK);
    formColor=colorAttribute(COLOR_BLACK,COLOR_WHITE);
}

formField::formField(string label1, int startx1, int starty1, int maxlength1)
:guiElement()
{
    label=label1;
    startx=startx1;
    starty=starty1;
    maxLength=maxlength1;
    labelColor=colorAttribute(COLOR_WHITE,COLOR_BLACK);
    textColor=colorAttribute(COLOR_WHITE,COLOR_BLACK);
    formColor=colorAttribute(COLOR_BLACK,COLOR_WHITE);
}

formField::formField(string label1, string data1, int startx1, int starty1, int maxlength1)
:guiElement()
{
    label=label1;
    data=data1;
    startx=startx1;
    starty=starty1;
    maxLength=maxlength1;
    labelColor=colorAttribute(COLOR_WHITE,COLOR_BLACK);
    textColor=colorAttribute(COLOR_WHITE,COLOR_BLACK);
    formColor=colorAttribute(COLOR_BLACK,COLOR_WHITE);
}

formField::~formField()
{
}

string formField::getLabel()
{
    return label;
}

void formField::setLabel(string lab)
{
    label = lab;
}

int formField::getMaxLength()
{
    return maxLength;
}

void formField::setMaxLength(int len)
{
    maxLength = len;
}

int formField::getStartX()
{
    return startx;
}

void formField::setStartX(int x)
{startx=x;}

int formField::getStartY()
{
    return starty;
}

void formField::setStartY(int y)
{
    starty=y;
}

string formField::getType()
{
    return "formField";
}

string formField::getData()
{
    return data;
}

void formField::setData(string data1)
{
    data = data1;
}

colorAttribute formField::getLabelColor()
{
    return labelColor;
}

void formField::setLabelColor(colorAttribute hue)
{
    labelColor=hue;
}

colorAttribute formField::getFormColor()
{
    return formColor;
}

void formField::setFormColor(colorAttribute hue)
{
    formColor=hue;
}

colorAttribute formField::getTextColor()
{
    return textColor;
}

void formField::setTextColor(colorAttribute hue)
{
    textColor=hue;
}

void formField::setDisplay(display *dis)
{
    displayType=dis;
}

display* formField::getDisplay()
{
    return displayType;
}

void formField::show()
{
    displayType->color(labelColor);
    displayType->locate(starty,startx);
    const char* tmplabel=label.c_str();
    displayType->print(tmplabel);
    int size=label.size();
    
    displayType->color(formColor);
    
    displayType->locate(starty,startx+size+1);

    string tmpdata1=data;
    for(unsigned int j=0;j<tmpdata1.size();j++)
    {
        tmpdata1[j]=getDisplayChar((unsigned int)tmpdata1[j]);
    }

    string tmp=displayType->padd(tmpdata1,maxLength);
    const char* tmpdata=tmp.c_str();
    displayType->print(tmpdata);    
}

void formField::handleSelection(int sel)
{
    
}

int formField::getSelection()
{
    return displayType->getSelection(this);
}

int formField::getInput()
{
    int key=displayType->getKey();
    if(key>KEY_CODE_YES||key<32)
    {
        key=-key;
    }
    return key;       
}

char formField::getDisplayChar(int input)
{
    return (char)input;    
}

int formField::handleInput(int input, int pos)
{
    return input;
}

void formField::handleBackspace(string tmpdata)
{   
}

int formField::getSelectionVal()
{
    
}