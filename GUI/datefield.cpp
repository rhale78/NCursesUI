/***************************************************************************
                          datefield.cpp  -  description
                             -------------------
    begin                : Fri Nov 28 2003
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

#include "datefield.h"

dateField::dateField()
:formField()
{
    checkData();
}

dateField::dateField(string label1, string data1, int startx1, int starty1, int maxlength1)
:formField(label1,data1,startx1,starty1,maxlength1)
{
    checkData();
}

dateField::dateField(string label1, int startx1, int starty1, int maxlength1)
:formField(label1,startx1,starty1,maxlength1)
{
    checkData();
}

dateField::~dateField()
{
}

string dateField::getData()
{
    return formField::getData();
}

string dateField::getType()
{
    return formField::getType();
}

int dateField::getSelection()
{
    displayType->getSelection(this);
}

int dateField::getSelectionVal()
{
    return 0;
}

void dateField::handleSelection(int sel)
{
    formField::handleSelection(sel);
}

int dateField::getInput()
{
    int key=displayType->getKey();
    if(key<45||key>57)
    {
        key=-key;
    }
    return key;
}

char dateField::getDisplayChar(int input)
{
    return (char)input;
}

int dateField::handleInput(int input,int pos)
{
    int tmpcharCount;
    if(slashCount>=1)
    {
        tmpcharCount=pos-charCount[slashCount-1]; //calculate count from previous
    }
    else
    {
        tmpcharCount=pos;
    }
    
    if(slashCount==0&&pos>=2&&(input<45||input>47)) //attempting 3 digits at beginning
    {
        return 0;
    }

    if(slashCount==2&&(input>=45&&input<=47))   //attempting 3 slashes
    {
        return 0;
    }
    
    if(pos<1&&(input>=45&&input<=47))  //slash at beginning of date
    {
        return 0;
    }

    if(slashCount==2)   //year size > 4
    {
        //int tmpcharPosition=pos-charCount[1]+1;
        if(charCount[2]-charCount[1]>3)
        {
            //return 0;
        }
    }
    
    if(pos>=1&&(input>=45&&input<=47))   //legal slash
    {
        if(slashCount==0)
        {
            if(input==45)   // -
            {
                slashType=1;
            }
            if(input==46)   // .
            {
                slashType=3;
            }
            if(input==47)   // /
            {
                slashType=2;
            }
            charCount[slashCount]=pos-1;
            slashCount=slashCount+1;
        }
        else if(slashCount>=1)  //check slashes after first
        {
            if(slashCount>2)   //too many slashes
            {
                return 0;
            }
            
            if(slashType==1&&input!=45)
            {
                return 0;
            }
            if(slashType==2&&input!=47)
            {
                return 0;
            }
            if(slashType==3&&input!=46)
            {
                return 0;
            }
            //legal slash

            if(tmpcharCount<=1&&tmpcharCount!=pos)
            {
                return 0;
            }
            
            charCount[slashCount]=tmpcharCount-1;
            slashCount=slashCount+1;
        }
    }
    else
    {
        displayType->locate(2,1);
        displayType->print(tmpcharCount);
        displayType->locate(3,1);
        displayType->print(slashCount);
        
        if(tmpcharCount>2&&slashCount==1)
        {
            return 0;
        }
        if(tmpcharCount>4&&slashCount==2)
        {
            return 0;
        }
        
        
    }


    return input;
    /*if((useDecimal==false||decimalUsed==true)&&input==46)
    {
        return 0;
    }
    if((useSign==false||signUsed==true||pos>1)&&(input==43||input==45))
    {
        return 0;
    }
    return input;*/
}

void dateField::handleBackspace(string tmpdata)
{
    
}

void dateField::setData(string data1)
{
    data=data1;
    checkData();
}

void dateField::checkData()
{
    
}

void dateField::setDisplay(display* dis)
{
    displayType=dis;
}

display * dateField::getDisplay()
{
    return displayType;
}

void dateField::show()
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
