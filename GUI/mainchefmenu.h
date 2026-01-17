/***************************************************************************
                          mainchefmenu.h  -  description
                             -------------------
    begin                : Sat Dec 6 2003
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

#ifndef MAINCHEFMENU_H
#define MAINCHEFMENU_H

#include "uimenu.h"
#include "label.h"
#include "dialogbox.h"

class foodItem;
class foodMenu;
/**
  *@author Randy Hale
  */

class mainChefMenu : public uimenu  {
public: 
    mainChefMenu(int startx1, int starty1, display *dis);

    virtual ~mainChefMenu();

    //virtual void handleSelection(int selection);

    void createMenu();
    void modifyMenu();
    void modifyMenu(int index);
    //void modifyMenu(menu *menuval);
    int searchMenu();
    void createMenuItem();
    void modifyMenuItem(int index);
    void modifyMenuItem();
    
    virtual string getType();
    virtual string getData();

    virtual void handleSelection(int select);
    virtual int getSelection();
    virtual int getSelectionVal();
    virtual void show();

    void createMenuScreen();
    void createMenuItemScreen();
    int searchMenuScreen();
    void modifyMenuScreen();
    void modifyMenuItemScreen();
    void modifyMenuScreen(int index);
    void modifyMenuItemScreen(int index);
    void modifyMenuItemScreen(foodItem* m);
    void modifyMenuScreen(foodMenu* m);
};

#endif
