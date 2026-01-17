/***************************************************************************
                          mainchefmenu.cpp  -  description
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

#include "databaseconnector.h"
#include "mainchefmenu.h"
#include "numericfield.h"
#include "formfield.h"
#include "foodMenu.h"
#include "foodItem.h"

mainChefMenu::mainChefMenu(int startx1, int starty1, display *dis)
:uimenu()
{
    vector <menuEntry> me;
    me.push_back(menuEntry("Create Menu","C"));
    me.push_back(menuEntry("Modify Menu","M"));
    me.push_back(menuEntry("Search Previous Menus","S"));
    me.push_back(menuEntry("Create Menu Item","I"));
    me.push_back(menuEntry("Modify Menu Item","O"));    

    title="Main Menu";
    displayType=dis;
    drawBox=true;
    highlightColor.background=7;
    highlightColor.foreground=0;
    highlightPosition=1;
    menuEntries=me;
    startX=startx1;
    startY=starty1;
}

mainChefMenu::~mainChefMenu()
{
    
}

void mainChefMenu::handleSelection(int selection)
{
    if(selection==1)
    {
        createMenu();
    }
    else if(selection==2)
    {
        modifyMenu();
    }
    else if(selection==3)
    {
        searchMenu();
    }
    else if(selection==4)
    {
        createMenuItem();
    }
    else if(selection==5)
    {
        modifyMenuItem();
    }
}

void mainChefMenu::createMenu()
{
    vector <guiElement*> e;

    label *l=new label("Create from a previous menu?",40-20+1,12-5+1);
    l->setDisplay(displayType);
    e.push_back(l);

    dialogBox *db=new dialogBox("Create from Previous", 3,40-20, 12-5,40,3,e);
    db->setDisplay(displayType);
    db->show();
    int sel=db->getSelection();
    if(sel==-1)
    {
        return;
    }
    if(sel==1)
    {
        int index=searchMenu();
        modifyMenu(index);
    }
    else if (sel==2)
    {
        createMenuScreen();
    }
}

void mainChefMenu::modifyMenu()
{
    int index=searchMenu();
    if(index>0)
    {
        modifyMenu(index);
    }
}

void mainChefMenu::modifyMenu(int index)
{
    modifyMenuScreen(index);
}

int mainChefMenu::searchMenu()
{
    return searchMenuScreen();
}

void mainChefMenu::createMenuItem()
{
    createMenuItemScreen();
}

void mainChefMenu::modifyMenuItem(int index)
{
    modifyMenuItemScreen(index);
}

void mainChefMenu::modifyMenuItem()
{
    int index;
    
    modifyMenuItemScreen(index);
}

void mainChefMenu::createMenuScreen()
{
    //databaseConnector *db=new databaseConnector();
    
    int sx=40;
    int sy=12;
    
    vector <guiElement*> e;

    formField *df=new formField("Creation Date:",sx-10,sy, 11);
    df->setDisplay(displayType);
    e.push_back(df);

    formField *uf=new formField("First use Date:",sx-10,sy+1,11);
    uf->setDisplay(displayType);
    e.push_back(uf);

    /*vector <string*> groups=db->getAllGroups();
    comboBox *cb=new comboBox("Current Group:",groups,1,6);

    vector <menuItem*> items=db->getAllMenuItems();
    vector <listBoxEntry*> lbe;
    
    for(int j=0;j<items.size();j++)
    {
        lbe.push_back(new listBoxEntry(items[j].getName()));    
    }
    multiSelectionListBox *lb=new multiSelectionListBox("Food Items",lbe,1,8);
    lb->setDisplay(displayType);
    e.push_back(lb);
    */
}

void mainChefMenu::createMenuItemScreen()
{
    int sx=40;
    int sy=7;

    vector <guiElement*> e;

    formField *nf=new formField("Name:",sx-20,sy,20);
    nf->setDisplay(displayType);
    e.push_back(nf);

    formField *df=new formField("Description:",sx-20,sy+1,30);
    df->setDisplay(displayType);
    e.push_back(df);
    
    numericField *numf=new numericField("Price:",true,sx-20,sy+2,7);
    numf->setDisplay(displayType);
    e.push_back(numf);

    dialogBox *db=new dialogBox("Create Food Item",sx-21,sy-1,44,6,e);
    db->setDisplay(displayType);
    db->show();
    int sel=db->getSelection();
    db->hide();

    if(sel==-1)
    {
        return;
    }
    else
    {
        //menuItem *mi=new menuItem(nf->getData(),df->getData(),numf->getData());
        //database.saveMenuItem(mi);
    }
}

int mainChefMenu::searchMenuScreen()
{
    int sx=40;
    int sy=7;

    vector <guiElement*> e;

    formField *nf=new formField("Keyword:",sx-16,sy,20);
    nf->setDisplay(displayType);
    e.push_back(nf);

    formField *df=new formField("Date created/served:",sx-16,sy+1,11);
    df->setDisplay(displayType);
    e.push_back(df);

    dialogBox *db=new dialogBox("Search for Menu Item",sx-17,sy-1,34,5,e);
    db->setDisplay(displayType);
    db->show();
    int sel=db->getSelection();
    db->hide();

    if(sel==-1)
    {
        return 0;
    }
    else
    {
        //vector <menuItem*> items=database.findMenuItems(nf->getData(),df->getData());
        //***show menu items and allow selection and modification
        //return listbox->getSelection();
    }
}

void mainChefMenu::modifyMenuScreen()
{
    foodMenu* m=new foodMenu();
    modifyMenuScreen(m);
}

void mainChefMenu::modifyMenuScreen(int index)
{
    //menu* m=database->findMenu(index);
    //modifyMenuScreen(m);
}

void mainChefMenu::modifyMenuScreen(foodMenu* m)
{
    //databaseConnector *db=new databaseConnector();

    int sx=40;
    int sy=12;

    vector <guiElement*> e;

    formField *df=new formField("Creation Date:",sx-10,sy, 11);
    df->setDisplay(displayType);
    e.push_back(df);

    formField *uf=new formField("First use Date:",sx-10,sy+1,11);
    uf->setDisplay(displayType);
    e.push_back(uf);

    /*vector <string*> groups=db->getAllGroups();
    comboBox *cb=new comboBox("Current Group:",groups,1,6);

    vector <menuItem*> items=db->getAllMenuItems();
    vector <listBoxEntry*> lbe;

    for(int j=0;j<items.size();j++)
    {
        lbe.push_back(new listBoxEntry(items[j].getName()));
    }
    multiSelectionListBox *lb=new multiSelectionListBox("Food Items",lbe,1,8);
    lb->setDisplay(displayType);
    e.push_back(lb);
    */    
}

void mainChefMenu::modifyMenuItemScreen()
{
    foodItem* m=new foodItem();
    modifyMenuItemScreen(m);
}

void mainChefMenu::modifyMenuItemScreen(int index)
{
    //menuItem* m=database->findMenuItem(index);
    //modifyMenuItemScreen(m);
}

void mainChefMenu::modifyMenuItemScreen(foodItem* m)
{
    int sx=40;
    int sy=7;

    vector <guiElement*> e;

    formField *nf=new formField("Name:",m->getName(),sx-20,sy,20);
    nf->setDisplay(displayType);
    e.push_back(nf);

    formField *df=new formField("Description:",m->getDescription(),sx-20,sy+1,30);
    df->setDisplay(displayType);
    e.push_back(df);

    numericField *numf=new numericField("Price:",m->getPrice(),sx-20,sy+2,7);
    numf->setUseDecimal(true);
    numf->setDisplay(displayType);
    e.push_back(numf);

    dialogBox *db=new dialogBox("Modify Food Item",sx-21,sy-1,44,6,e);
    db->setDisplay(displayType);
    db->show();
    int sel=db->getSelection();
    db->hide();

    if(sel==-1)
    {
        return;
    }
    else
    {
        //menuItem *mi=new menuItem(nf->getData(),df->getData(),numf->getData());
        //database.updateMenuItem(mi);
    }
}

string mainChefMenu::getType()
{
    return "menu";
}
string mainChefMenu::getData()
{
    return "";
}

int mainChefMenu::getSelection()
{
    return uimenu::getSelection();
}
int mainChefMenu::getSelectionVal()
{
    return uimenu::getSelectionVal();
}
void mainChefMenu::show()
{
    uimenu::show();
}