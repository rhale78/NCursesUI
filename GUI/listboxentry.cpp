using namespace std;
/***************************************************************************
                          listboxentry.cpp  -  description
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

#include "listboxentry.h"

listBoxEntry::listBoxEntry()
{
    selected=false;
}

listBoxEntry::listBoxEntry(vector <listBoxLine*> entryData1)
{
    selected=false;
    entryData=entryData1;
}

listBoxEntry::listBoxEntry(vector <listBoxLine*> entryData1, bool selected1)
{
    selected=selected1;
    entryData=entryData1;
}

listBoxEntry::listBoxEntry(string entryData1)
{
    selected=false;
    vector <listBoxLine*> tmp;
    tmp.push_back(new listBoxLine(entryData1));
    entryData=tmp;
}

listBoxEntry::listBoxEntry(string entryData1, bool selected1)
{
    selected=selected1;
    vector <listBoxLine*> tmp;
    tmp.push_back(new listBoxLine(entryData1));
    entryData=tmp;
}

listBoxEntry::~listBoxEntry()
{
    
}

bool listBoxEntry::getSelected()
{
    return selected;
}

void listBoxEntry::setSelected(bool sel)
{
    selected=sel;
}

vector <listBoxLine*> listBoxEntry::getEntryData()
{
    return entryData;
}

void listBoxEntry::setEntryData(vector <listBoxLine*> data)
{
    entryData=data;
}
