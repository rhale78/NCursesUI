using namespace std;
/***************************************************************************
                          menuentry.h  -  description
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

#ifndef MENUENTRY_H
#define MENUENTRY_H

#include <string>
/**
  *@author Randy Hale
  */

class menuEntry
{
protected:
    string entry;
    string hotkey;
    bool enabled;
public: 
	menuEntry(string entry, string hotkey, bool enabled=true);
	~menuEntry();

    void setEntry(string entry);
    string getEntry();
    void setHotkey(string hotkey);
    string getHotkey();
    void setEnabled(bool enabled);
    bool getEnabled();
};

#endif
