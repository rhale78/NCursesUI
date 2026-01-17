/***************************************************************************
                          numericfield.cpp  -  description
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

#include "numericfield.h"

numericField::numericField()
:formField()
{
    setUseDecimal(false);
    setUseSign(false);
    decimalUsed=false;
    signUsed=false;
}

numericField::~numericField()
{
}

numericField::numericField(string label1, string data1, int startx1, int starty1, int maxlength1)
:formField(label1,data1,startx1,starty1,maxlength1)
{
    setUseDecimal(false);
    setUseSign(false);
    checkData();
}

numericField::numericField(string label1, int startx1, int starty1, int maxlength1)
:formField(label1,startx1,starty1,maxlength1)
{
    setUseDecimal(false);
    setUseSign(false);
    checkData();
}

numericField::numericField(string label1, bool useDecimal1, bool useSign1, string data1, int startx1, int starty1, int maxlength1)
:formField(label1,data1,startx1,starty1,maxlength1)
{
    setUseDecimal(useDecimal1);
    setUseSign(useSign1);
    checkData();
}

numericField::numericField(string label1, bool useDecimal1, int startx1, int starty1, int maxlength1)
:formField(label1,startx1,starty1,maxlength1)
{
    setUseDecimal(useDecimal1);
    setUseSign(false);
    checkData();
}

void numericField::setUseDecimal(bool useDecimal1)
{
    useDecimal=useDecimal1;
}

void numericField::setUseSign(bool useSign1)
{
    useSign=useSign1;
}

bool numericField::getUseDecimal()
{
    return useDecimal;
}

bool numericField::getUseSign()
{
    return useSign;
}

string numericField::getData()
{
    return formField::getData();
}

string numericField::getType()
{
    return formField::getType();
}

int numericField::getSelection()
{
    return displayType->getSelection(this);
}

void numericField::handleSelection(int sel)
{
    formField::handleSelection(sel);
}

int numericField::getInput()
{
    int key=displayType->getKey();
    if(key>KEY_CODE_YES||key<43||key>57)
    {
        key=-key;
    }
    if(key==43&&useSign==false||key==45&&useSign==false)
    {
        key=-key;    
    }
    if(key==46&&useDecimal==false)
    {
        key=-key;
    }
    return key;
}

char numericField::getDisplayChar(int input)
{
    return (char)input;
}

int numericField::handleInput(int input,int pos)
{
    if((useDecimal==false||decimalUsed==true)&&input==46)
    {
        return 0;
    }
    if((useSign==false||signUsed==true||pos>=1)&&(input==43||input==45))
    {
        return 0;
    }
    if(useDecimal==true&&decimalUsed==false&&input==46)
    {
        decimalUsed=true;
    }
    if(useSign==true&&signUsed==false&&pos<1&&(input==43||input==45))
    {
        signUsed=true;
    }
    return input;
}

bool numericField::getSignUsed()
{
    return signUsed;
}

bool numericField::getDecimalUsed()
{
    return decimalUsed;
}

void numericField::setDisplay(display* dis)
{
    displayType=dis;
}

display * numericField::getDisplay()
{
    return displayType;
}

void numericField::setData(string data1)
{
    data=data1;
    checkData();
}

void numericField::handleBackspace(string tmpdata)
{
    //cheat :)
    string tmp=data;
    data=tmpdata;
    checkData();
    data=tmp;
}

void numericField::checkData()
{
    bool s=false;
    bool d=false;
    for(unsigned int j=0;j<data.size();j++)
    {
        if((char)data[j]=='-'||(char)data[j]=='+')
        {
            signUsed=true;
            s=true;
        }
        if((char)data[j]=='.')
        {
            decimalUsed=true;
            d=true;
        }
    }
    if(s==false)
    {
        signUsed=false;
    }
    if(d==false)
    {
        decimalUsed=false;
    }
}

void numericField::show()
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

