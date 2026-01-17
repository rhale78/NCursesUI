/***************************************************************************
                          numericfield.h  -  description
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

#ifndef NUMERICFIELD_H
#define NUMERICFIELD_H

#include <formfield.h>

/**
  *@author Randy Hale
  */

class numericField : public formField  {
public: 
    numericField();
    numericField(string label1, string data1, int startx1, int starty1, int maxlength1);
    numericField(string label1, int startx1, int starty1, int maxlength1);
    numericField(string label1, bool useDecimal, bool useSign, string data1, int startx1, int starty1, int maxlength1);
    numericField(string label1, bool useDecimal, int startx1, int starty1, int maxlength1);
    virtual ~numericField();

    void setUseDecimal(bool useDecimal1);
    void setUseSign(bool useSign);

    bool getUseDecimal();
    bool getUseSign();

    virtual string getData();
    virtual string getType();

    virtual void show();

    virtual int getSelection();
    virtual void handleSelection(int sel);

    virtual int getInput();
    virtual char getDisplayChar(int input);

    virtual int handleInput(int input,int pos);

    virtual void handleBackspace(string tmpdata);

    void setData(string data1);
    
    void setDisplay(display* dis);
    display * getDisplay();

    bool getDecimalUsed();
    bool getSignUsed();
private:
    display * displayType;

    bool useDecimal;
    bool useSign;

    bool decimalUsed;
    bool signUsed;

    void checkData();
};

#endif
