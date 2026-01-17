using namespace std;
/***************************************************************************
                          dialogbox.cpp  -  description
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

#include "dialogbox.h"
#include "uimenu.h"

class display;
class guiElement;

dialogBox::dialogBox()
{
}

dialogBox::dialogBox(string title1,int startx1,int starty1,int width1,int height1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    drawBox=true;
    type=0;
}

dialogBox::dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    type=type1;    
    drawBox=true;
}

dialogBox::dialogBox(string title1,int startx1,int starty1,int width1,int height1, bool drawBox1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    drawBox=drawBox1;
    type=0;
}

dialogBox::dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1, bool drawBox1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    drawBox=drawBox1;
    type=type1;    
}

dialogBox::dialogBox(string title1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    elements=elements1;    
    drawBox=true;
    type=0;
}

dialogBox::dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    type=type1;
    elements=elements1;
    drawBox=true;
}

dialogBox::dialogBox(string title1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1, bool drawBox1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    drawBox=drawBox1;
    elements=elements1;    
    type=0;
}

dialogBox::dialogBox(string title1,int type1,int startx1,int starty1,int width1,int height1, vector <guiElement*> elements1, bool drawBox1)
{
    title=title1;
    startx=startx1;
    starty=starty1;
    width=width1;
    height=height1;
    drawBox=drawBox1;
    elements=elements1;
    type=type1;    
}

dialogBox::~dialogBox()
{    
}

string dialogBox::getTitle()
{
    return title;
}
void dialogBox::setTitle(string title1)
{
    title=title1;
}

int dialogBox::getStartX()
{
    return startx;
}
void dialogBox::setStartX(int startx1)
{
    startx=startx1;
}

int dialogBox::getStartY()
{
    return starty;
}
void dialogBox::setStartY(int starty1)
{
    starty=starty1;
}

int dialogBox::getWidth()
{
    return width;
}
void dialogBox::setWidth(int width1)
{
    width=width1;
}

int dialogBox::getHeight()
{
    return height;
}
void dialogBox::setHeight(int height1)
{
    height=height1;
}

int dialogBox::getType()
{
    return type;
}
void dialogBox::setType(int type1)
{
    type=type1;
}

int dialogBox::getSelection()
{
    return selection;
}

display* dialogBox::getDisplay()
{
    return displayType;
}

void dialogBox::setDisplay(display* dis)
{
    displayType=dis;
}

colorAttribute dialogBox::getBoxColor()
{
    return boxColor;
}

void dialogBox::setBoxColor(colorAttribute hue)
{
    boxColor=hue;
}

colorAttribute dialogBox::getTitleColor()
{
    return titleColor;
}

void dialogBox::setTitleColor(colorAttribute hue)
{
    titleColor=hue;
}

colorAttribute dialogBox::getSelectionColor()
{
    return selectionColor;
}

void dialogBox::setSelectionColor(colorAttribute hue)
{
    selectionColor=hue;
}

void dialogBox::show()
{
    displayType->saveScreen();
    displayType->cls();
    
    if(drawBox==true)
    {
        displayType->color(boxColor);

        displayType->drawBox(startx,starty,startx+width,starty+height+1);
    }

    if(title!="\0")
    {
        displayType->color(titleColor);
        displayType->locate(starty,startx+1);
        const char* tmplabel=title.c_str();
        displayType->print(tmplabel);
    }

    uimenu *lb=selectType();

    elements.push_back(lb);

    for(unsigned int j=0;j<elements.size();j++)
    {
        guiElement *element=elements[j];
        element->show();
    }

    if(elements.size()==0)
    {
        return;
    }

    int j=0;

    int key;
    do
    {
        guiElement *element=elements[j];
        if(element->getType()=="label")
        {
            key=0;
            j=j+1;
            continue;
        }
        key=element->getSelection();
        if(key<0)
        {
            if(key==-9)     //tab
            {
                j=j+1;
            }
            else if(key==-KEY_RIGHT||key==-KEY_DOWN)
            {
                j=j+1;
            }
            else if(key==-KEY_LEFT||key==-KEY_UP)
            {
                j=j-1;
            }
            /* else if(key==-SHIFT_TAB) //unknown key
            {
                j=j-1;
            }*/
        }
        else
        {
            element->handleSelection(key);
        }

        if((unsigned int)j+1>elements.size())
        {
            j=0;
        }
        else if(j<0)
        {
            j=elements.size()-1;
        }
    }while((char)key!=-27&&key<=0);

    if(key==-27)
    {
        selection=-1;    
    }
    else
    {
        selection=elements[elements.size()-1]->getSelectionVal();
    }

    return;
}

void dialogBox::hide()
{
    displayType->restoreScreen();
}

uimenu * dialogBox::selectType()
{
    if(type==0)
    {
        vector <menuEntry> m;
        m.push_back(menuEntry("Ok","O"));
        m.push_back(menuEntry("Cancel","C"));
        uimenu *menu=new uimenu("",m,startx+width/2-5,starty+height-2,true,displayType);
        return menu;
    }
    if(type==1)
    {
        vector <menuEntry> m;
        m.push_back(menuEntry("Yes","Y"));
        m.push_back(menuEntry("No","N"));
        uimenu *menu=new uimenu("",m,startx+width/2-4,starty+height-2,true,displayType);
        return menu;
    }
    if(type==2)
    {
        vector <menuEntry> m;
        m.push_back(menuEntry("Yes","Y"));
        m.push_back(menuEntry("No","N"));
        m.push_back(menuEntry("Cancel","C"));
        uimenu *menu=new uimenu("",m,startx+width/2-5,starty+height-3,true,displayType);
        return menu;
    }
}
