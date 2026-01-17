/***************************************************************************
                          datefield.h  -  description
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

#ifndef DATEFIELD_H
#define DATEFIELD_H

#include <formfield.h>

/**
  *@author Randy Hale
  */

class dateField : public formField  {
public: 
    dateField();
    dateField(string label1, string data1, int startx1, int starty1, int maxlength1);
    dateField(string label1, int startx1, int starty1, int maxlength1);
    virtual ~dateField();

    virtual string getData();
    virtual string getType();

    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void handleSelection(int sel);

    virtual void show();
    
    virtual int getInput();
    virtual char getDisplayChar(int input);

    virtual int handleInput(int input,int pos);

    virtual void handleBackspace(string tmpdata);

    void setData(string data1);

    void setDisplay(display* dis);
    display * getDisplay();

private:
    display *displayType;

    void checkData();

    int slashCount; //max 2 {min 1 for valid date}
    int slashType;  //1=-, 2=/, 3=.

    int charCount[3];   //0=month section [max 2], 1=day section [max 2], 2=year section [max 4]
};

#endif
