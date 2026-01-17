/***************************************************************************
                          passwordfield.cpp  -  description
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

#include "passwordfield.h"

passwordField::passwordField()
:formField()
{
    setPasswordChar('*');
}

passwordField::passwordField(string label1, string data1, int startx1, int starty1, int maxlength1)
:formField(label1,data1,startx1,starty1,maxlength1)
{
    setPasswordChar('*');
}

passwordField::passwordField(string label1, int startx1, int starty1, int maxlength1)
:formField(label1,startx1,starty1,maxlength1)
{
    setPasswordChar('*');
}

passwordField::passwordField(string label1, char character, string data1, int startx1, int starty1, int maxlength1)
:formField(label1,data1,startx1,starty1,maxlength1)
{
    setPasswordChar(character);   
}

passwordField::passwordField(string label1, char character, int startx1, int starty1, int maxlength1)
:formField(label1,startx1,starty1,maxlength1)
{
    setPasswordChar(character);
}

passwordField::passwordField(char character)
:formField()
{
    setPasswordChar(character);
}

passwordField::~passwordField()
{
}

char passwordField::getPasswordChar()
{
    return passwordChar;   
}

void passwordField::setPasswordChar(char character)
{
    passwordChar=character;
}

int passwordField::getInput()
{
    int key=displayType->getKey();
    if(key>KEY_CODE_YES||key<32)
    {
        key=-key;
    }
    return key;           
}

char passwordField::getDisplayChar(int input)
{
    return passwordChar;    
}

string passwordField::getData()
{
    return formField::getData();
}

string passwordField::getType()
{
    return formField::getType();
}

void passwordField::show()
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

int passwordField::getSelection()
{
    return displayType->getSelection(this);
}

void passwordField::handleSelection(int sel)
{
    formField::handleSelection(sel);
}

void passwordField::setDisplay(display *dis)
{
    displayType=dis;
}

display* passwordField::getDisplay()
{
    return displayType;
}

int passwordField::handleInput(int input,int pos)
{
    return input;
}

void passwordField::handleBackspace(string tmpdata)
{
}

int passwordField::getSelectionVal()
{
    return 0;
}