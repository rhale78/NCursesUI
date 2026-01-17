#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>
#include "colorAttribute.h"
#include "uimenu.h"
#include "formfield.h"
#include "combobox.h"
#include "listbox.h"
#include "multiselectionlistbox.h"
#include <ncurses.h>

class display;
class uimenu;
class formField;
class comboBox;
class listBox;
class multiSelectionListBox;

class display {
    public:
        display();
        virtual ~display();

        //***function prototypes***

        //Changing colors
        //Color returns an error number -5 if no color for example or 0 if no error
        virtual int color(colorAttribute colorattr);
        virtual int color(string foreground1, string background1);
        virtual int color(short foreground1, short background1);

        //Clearing screen
        virtual void cls();

        //Locating cursor
        virtual void locate (int row, int column);
        virtual void locate (int row, int column, bool dorefresh);

        //Filling screen with a background color
        virtual void fillScreen(short color);
        virtual void fillScreen(string color);

        virtual void center(char* text, int row);
        virtual void center(string text,int row);
        
        virtual int getKey();
        virtual int getKey(char *validkeys);
        virtual void print(char *text);
        virtual void print(const char *text);

        virtual void print(char text);
        virtual void print(int text);
        virtual char* getLine(char *defaultvalue, int maxwidth);
        
        virtual int getSelection(uimenu *menuval);
        virtual int getSelection(formField *formval);
        virtual int getSelection(comboBox *comboval);
        virtual int getSelection(listBox *listboxval);
        virtual int getSelection(multiSelectionListBox *listboxval);
                
        virtual void drawBox(int x1, int y1, int x2, int y2);

        virtual string padd(string incoming, unsigned int length);

        virtual void drawUpArrow();
        virtual void drawDownArrow();

        virtual void drawVerticalLine();
        virtual void drawHorizonalLine();

        virtual void saveScreen();
        virtual void restoreScreen();       
};

#endif

