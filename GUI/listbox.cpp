using namespace std;
/***************************************************************************
                          listbox.cpp  -  description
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

#include "listbox.h"


listBox::listBox()
:guiElement()
{
    selection=0;
}

listBox::listBox(string label1, vector <listBoxEntry*> data1,int startX1, int startY1)
:guiElement()
{
    label=label1;
    data=data1;
    startX=startX1;
    startY=startY1;
    selection=0;
    arrowColor.background=0;
    arrowColor.foreground=7;
    selectionColor.background=7;
    selectionColor.foreground=0;
    boxColor.background=0;
    boxColor.foreground=7;
    drawBox=true;
}

listBox::listBox(string label1, vector <listBoxEntry*> data1,int startX1, int startY1, bool drawBox1)
:guiElement()
{
    label=label1;
    data=data1;
    startX=startX1;
    startY=startY1;
    selection=0;
    arrowColor.background=0;
    arrowColor.foreground=7;
    selectionColor.background=7;
    selectionColor.foreground=0;
    boxColor.background=0;
    boxColor.foreground=7;

    drawBox=drawBox1;
}

listBox::listBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, int maxlength1)
:guiElement()
{
    label=label1;
    data=data1;
    startX=startx1;
    startY=starty1;
    maxLength=maxlength1;
    selection=0;
    arrowColor.background=0;
    arrowColor.foreground=7;
    selectionColor.background=7;
    selectionColor.foreground=0;
    boxColor.background=0;
    boxColor.foreground=7;

    drawBox=true;
}

listBox::listBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, int maxlength1, bool drawBox1)
:guiElement()
{
    label=label1;
    data=data1;
    startX=startx1;
    startY=starty1;
    maxLength=maxlength1;
    selection=0;
    arrowColor.background=0;
    arrowColor.foreground=7;
    selectionColor.background=7;
    selectionColor.foreground=0;
    boxColor.background=0;
    boxColor.foreground=7;

    drawBox=drawBox1;
}

listBox::~listBox()
{}

string listBox::getLabel()
{
    return label;
}

void listBox::setLabel(string lab)
{
    label=lab;
}

int listBox::getMaxLength()
{
    return maxLength;
}

void listBox::setMaxLength(int len)
{
    maxLength=len;
}

int listBox::getStartX()
{
    return startX;
}

void listBox::setStartX(int x)
{
    startX=x;
}

int listBox::getStartY()
{
    return startY;
}

void listBox::setStartY(int y)
{
    startY=y;
}

colorAttribute listBox::getLabelColor()
{
    return labelColor;
}

void listBox::setLabelColor(colorAttribute hue)
{
    labelColor=hue;
}

colorAttribute listBox::getBoxColor()
{
    return boxColor;
}

void listBox::setBoxColor(colorAttribute hue)
{
    boxColor=hue;
}

colorAttribute listBox::getTextColor()
{
    return textColor;
}

void listBox::setTextColor(colorAttribute hue)
{
    textColor=hue;
}

colorAttribute listBox::getArrowColor()
{
    return arrowColor;
}

void listBox::setArrowColor(colorAttribute hue)
{
    arrowColor=hue;
}

colorAttribute listBox::getSelectionColor()
{
    return selectionColor;
}

void listBox::setSelectionColor(colorAttribute hue)
{
    selectionColor=hue;
}

void listBox::setDisplay(display *dis)
{
    displayType=dis;
}

display *listBox::getDisplay()
{
    return displayType;
}

string listBox::getData()
{
    //return new string(data[selection]);
}

string listBox::getType()
{
    return "list";
}

int listBox::maxWidth()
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

void listBox::show()
{
    width=maxWidth()+6;

    if(maxHeight==0)
    {
        maxHeight=10;
    }
    if(maxHeight>=LINES)
    {
        maxHeight=LINES-1;
    }

    if(drawBox==true)
    {
        displayType->color(boxColor);

        displayType->drawBox(startX,startY,startX+width,startY+maxHeight+1);
    }

    if(label!="\0")
    {
        displayType->color(labelColor);
        displayType->locate(startY,startX+1);
        const char* tmplabel=label.c_str();
        displayType->print(tmplabel);
    }

    displayType->color(textColor);

    int totallines=0;
    for(int j=selection;totallines<maxHeight;j++)
    {
        if(j>=data.size())
        {
            break;
        }
        vector <listBoxLine*> lines=data[j]->getEntryData();
        for(int k=0;k<lines.size();k++)
        {
            string lineData=lines[k]->getData();
            colorAttribute color1;
            if(j==getSelectionVal())
            {
                color1=lines[k]->getHighlightColor();
            }
            else
            {
                color1=lines[k]->getTextColor();
            }
            totallines=totallines+1;
            if(totallines>maxHeight+1)
            {
                continue;
            }
            displayType->color(color1);
            if(k==0)
            {
                displayType->locate(getStartY()+totallines,getStartX()+width-1);
                displayType->print(" ");
                displayType->locate(startY+totallines,startX+1);
            }
            else
            {
                displayType->locate(getStartY()+totallines,getStartX()+1);
                displayType->print(" ");
                displayType->locate(startY+totallines,startX+2);
            }
            displayType->print(displayType->padd(lineData.c_str(),width-1).c_str());
        }
        if(totallines>maxHeight+1)
        {
            continue;
        }
    }

    displayType->locate(startY+1,startX+width);
    displayType->color(arrowColor);

    if(selection>=1)
    {
        displayType->print("-");
    }

    displayType->locate(startY+maxHeight+1,startX+width);
    displayType->color(arrowColor);

    if(selection<=data.size()&&totallines>maxHeight)
    {
        displayType->print("+");
    }
}

int listBox::getSelection()
{
    return displayType->getSelection(this);
}

void listBox::handleSelection(int sel)
{

}

vector <listBoxEntry*> listBox::getVector()
{
    return data;
}

void listBox::setSelection(int sel)
{
    selection=sel;
}

int listBox::getSelectionVal()
{
    return selection;
}

int listBox::getMaxHeight()
{
    return maxHeight;
}

void listBox::setMaxHeight(int high)
{
    maxHeight=high;
}

bool listBox::getDrawBox()
{
    return drawBox;
}

void listBox::setDrawBox(bool drawBox1)
{
    drawBox=drawBox1;
}
