/***************************************************************************
                          screen.h  -  description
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

#ifndef SCREEN_H
#define SCREEN_H
#include <vector>
#include "display.h"
#include "guielement.h"

/**
  *@author Randy Hale
  */

class guiElement;
    
class screen {
public:
    screen(vector <guiElement*> elementsa);
    virtual void displayScreen();
    int handleScreen();
    void setDisplay(display *dis);
    display* getDisplay();
    screen();
    virtual ~screen();
    
private:
    display* displayType;
protected:
    string title;
    vector <guiElement*> elements;
};

#endif
