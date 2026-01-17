/***************************************************************************
                          multiselectionlistbox.cpp  -  description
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

#include "multiselectionlistbox.h"

multiSelectionListBox::multiSelectionListBox()
:guiElement()
{
    selection=0;
}

multiSelectionListBox::multiSelectionListBox(string label1, vector <listBoxEntry*> data1,int startX1, int startY1)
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

multiSelectionListBox::multiSelectionListBox(string label1, vector <listBoxEntry*> data1,int startX1, int startY1, bool drawBox1)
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

multiSelectionListBox::multiSelectionListBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, int maxlength1)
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

multiSelectionListBox::multiSelectionListBox(string label1, vector <listBoxEntry*> data1, int startx1, int starty1, int maxlength1, bool drawBox1)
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

multiSelectionListBox::~multiSelectionListBox()
{}

string multiSelectionListBox::getLabel()
{
    return label;
}

void multiSelectionListBox::setLabel(string lab)
{
    label=lab;
}

int multiSelectionListBox::getMaxLength()
{
    return maxLength;
}

void multiSelectionListBox::setMaxLength(int len)
{
    maxLength=len;
}

int multiSelectionListBox::getStartX()
{
    return startX;
}

void multiSelectionListBox::setStartX(int x)
{
    startX=x;
}

int multiSelectionListBox::getStartY()
{
    return startY;
}

void multiSelectionListBox::setStartY(int y)
{
    startY=y;
}

colorAttribute multiSelectionListBox::getLabelColor()
{
    return labelColor;
}

void multiSelectionListBox::setLabelColor(colorAttribute hue)
{
    labelColor=hue;
}

colorAttribute multiSelectionListBox::getBoxColor()
{
    return boxColor;
}

void multiSelectionListBox::setBoxColor(colorAttribute hue)
{
    boxColor=hue;
}

colorAttribute multiSelectionListBox::getTextColor()
{
    return textColor;
}

void multiSelectionListBox::setTextColor(colorAttribute hue)
{
    textColor=hue;
}

colorAttribute multiSelectionListBox::getArrowColor()
{
    return arrowColor;
}

void multiSelectionListBox::setArrowColor(colorAttribute hue)
{
    arrowColor=hue;
}

colorAttribute multiSelectionListBox::getSelectionColor()
{
    return selectionColor;
}

void multiSelectionListBox::setSelectionColor(colorAttribute hue)
{
    selectionColor=hue;
}

void multiSelectionListBox::setDisplay(display *dis)
{
    displayType=dis;
}

display *multiSelectionListBox::getDisplay()
{
    return displayType;
}

string multiSelectionListBox::getData()
{
    //return new string(data[selection]);
}

string multiSelectionListBox::getType()
{
    return "list";
}

int multiSelectionListBox::maxWidth()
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

void multiSelectionListBox::show()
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
        vector <listBoxLine*> lines=(data)[j]->getEntryData();
        for(int k=0;k<lines.size();k++)
        {
            string lineData=((lines)[k])->getData();
            colorAttribute color1;
            if(j==getSelectionVal())
            {
                color1=((lines)[k])->getHighlightColor();
            }
            else
            {
                color1=((lines)[k])->getTextColor();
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

int multiSelectionListBox::getSelection()
{
    return displayType->getSelection(this);
}

void multiSelectionListBox::handleSelection(int sel)
{

}

vector <listBoxEntry*> multiSelectionListBox::getVector()
{
    return data;
}

void multiSelectionListBox::setSelection(int sel)
{
    selection=sel;
}

int multiSelectionListBox::getSelectionVal()
{
    return selection;
}

int multiSelectionListBox::getMaxHeight()
{
    return maxHeight;
}

void multiSelectionListBox::setMaxHeight(int high)
{
    maxHeight=high;
}

bool multiSelectionListBox::getDrawBox()
{
    return drawBox;
}

void multiSelectionListBox::setDrawBox(bool drawBox1)
{
    drawBox=drawBox1;
}
