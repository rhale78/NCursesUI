/***************************************************************************
                          databaseconnector.h  -  description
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

#ifndef DATABASECONNECTOR_H
#define DATABASECONNECTOR_H

#include <string>
#include <vector>
/**
  *@author Randy Hale
  */

class databaseConnector {
public: 
    databaseConnector();
    ~databaseConnector();

    /*vector <Group*> getAllGroups();
    Group *getGroup(int index);

    vector <Menu*> getAllMenus();
    Menu *getMenu(int index);

    vector <MenuItem*> getAllMenuItems();
    MenuItem *getMenuItem(int index);

    vector <Order*> getAllOrders();
    Order *getOrder(int index);

    vector <OrderItem*> getAllOrderItems();
    OrderItem *getOrderItem(int index);

    void saveGroup(Group* group);
    void saveMenu(Menu* menu);
    void saveMenuItem(MenuItem* menuitem);
    void saveOrder(Order* order);
    void saveOrderItem(OrderItem* orderitem);

    vector <Group*> findGroups(Group* group);
    vector <Menu*> findMenus(Menu* menu);
    vector <MenuItem*> findMenuItems(MenuItem* menuitem);
    vector <Order*> findOrders(Order* order);
    vector <OrderItem*> findOrderItems(OrderItem* orderitem);*/
};

#endif
