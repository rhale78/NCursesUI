/***************************************************************************
                          listboxentry.h  -  description
                             -------------------
    begin                : Mon Dec 1 2003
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

#ifndef LISTBOXENTRY_H
#define LISTBOXENTRY_H

#include <vector>
#include "listboxline.h"

/**
  *@author Randy Hale
  */

class listBoxEntry {
public: 
    listBoxEntry();
    listBoxEntry(vector <listBoxLine*> entryData1);
    listBoxEntry(vector <listBoxLine*> entryData1, bool selected1);
    listBoxEntry(string entryData1);
    listBoxEntry(string entryData1, bool selected1);
    ~listBoxEntry();

    bool getSelected();
    void setSelected(bool sel);

    vector <listBoxLine*> getEntryData();
    void setEntryData(vector <listBoxLine*> data);
private:
    bool selected;
    vector <listBoxLine*> entryData;

};

#endif
