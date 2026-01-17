/***************************************************************************
                          passwordfield.h  -  description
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

#ifndef PASSWORDFIELD_H
#define PASSWORDFIELD_H

#include <formfield.h>

/**
  *@author Randy Hale
  */

class passwordField : public formField  {
public: 
    passwordField();
    passwordField(string label1, string data1, int startx1, int starty1, int maxlength1);
    passwordField(string label1, int startx1, int starty1, int maxlength1);
    passwordField(string label1, char character, string data1, int startx1, int starty1, int maxlength1);
    passwordField(string label1, char character, int startx1, int starty1, int maxlength1);
    passwordField(char character);
    virtual ~passwordField();

    virtual string getData();
    virtual string getType();

    virtual void show();

    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void handleSelection(int sel);

    virtual int getInput();
    virtual char getDisplayChar(int input);

    virtual int handleInput(int input,int pos);

    char getPasswordChar();
    void setPasswordChar(char character);

    void setDisplay(display* dis);
    display * getDisplay();

    virtual void handleBackspace(string tmpdata);
private:
    char passwordChar;

    display *displayType;
};

#endif
