using namespace std;
/***************************************************************************
                          menuentry.cpp  -  description
                             -------------------
    begin                : Fri Oct 31 2003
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

#include "menuentry.h"

menuEntry::menuEntry(string entryval, string hotkeyval, bool enabledval)
{
    entry=entryval;
    hotkey=hotkeyval;
    enabled=enabledval;
}

menuEntry::~menuEntry()
{
}

void menuEntry::setEntry(string entryval)
{
    entry=entryval;
}

string menuEntry::getEntry()
{
    return entry;
}

void menuEntry::setHotkey(string hotkeyval)
{
    hotkey=hotkeyval;
}

string menuEntry::getHotkey()
{
    return hotkey;
}

void menuEntry::setEnabled(bool enabledval)
{
    enabled=enabledval;
}

bool menuEntry::getEnabled()
{
    return enabled;
}
