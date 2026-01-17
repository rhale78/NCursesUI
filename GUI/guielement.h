using namespace std;
/***************************************************************************
                          guielement.h  -  description
                             -------------------
    begin                : Mon Nov 3 2003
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

#ifndef GUIELEMENT_H
#define GUIELEMENT_H

//class display;
#include <string>


/**
  *@author Randy Hale
  */

//class guiElement;

class guiElement {
public: 
	guiElement();
	virtual ~guiElement();

    virtual string getType();
    virtual string getData();
    
    virtual void handleSelection(int select);
    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void show();
    //virtual void setDisplay(display * dis);
protected:
    string type;
    string data;
private:
    //display displayType;
};

#endif
