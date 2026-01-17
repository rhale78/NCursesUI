#ifndef CURSESDISPLAY_H
#define CURSESDISPLAY_H

#include "display.h"
#include "menuentry.h"

class cursesDisplay : public display  {
public:
    //***Constants***
    static const int INVALID_COLOR=-2;
    static const int NOT_ENOUGH_COLORS=-3;
    static const int CURSES_ERROR=-4;
    static const int NO_COLOR=-5;

    //assuming SimpleCurses is used to set the colors,
    //these variables will keep the current assigned colors as
    //curses does make this information available with a
    //simple function call.  Any print type commands
    //will use the current.Foreground and current.Background
    colorAttribute current;//={COLOR_BLACK,COLOR_WHITE};

    //Since Curses does not keep track of how many user defined colors the user
    //has created, this will help keep track of any SimpleCurses has to define.
    //This is limited by the value of COLOR_PAIRS.
    short user_defined_colors;

    cursesDisplay();
    virtual ~cursesDisplay();
    
    //Color change functions
    //Precondition: start_color() MUST be called first before using these functions
    //Note: functions will return without changing colors on invalid colors [below
    //      negative 1] or if terminal does not have color capability.
    
    //allows use of a colorattribute to change colors.
    virtual int color(colorAttribute colorattr);
    
    //foreground and background can be strings for the color names such as "black", "white", etc
    //case must be all lower.
    //if string not found or null it defaults to current.
    virtual int color(string foreground, string background);

    //converts color name to color integer.  Does not guarantee color will be correct
    //as Curses has the ability to redefine colors and colors may appear differently on
    //different terminals
    virtual int convertToColor(string colorname);

    //Allows setting of foreground or background or both.  Put -1 in for the parameter
    //that does not need to be set.
    //ex: Color(-1,7) will use the current foreground color and 7 for the background
    //    Color(7,-1) will use the current background and 7 for the foreground
    // Returns:
    //          OK [curses defined]
    //          NO_COLOR [if monochrome screen or no color capability]
    //          INVALID_COLOR [negative color besides -1]
    //          NOT_ENOUGH_COLORS [too many colors defined]
    //          CURSES_ERROR [curses related error]
    virtual int color(short foreground, short background);

   //Similar to MS-DOS clear screen command [cls].
   //Resets all colors to black excluding the basic colors.
   //Sets the foreground to white and background to black and then
   //clears the screen
   virtual void cls();

   //Position the cursor to the specified row and column.  Rows and columns start at 1, not 0.
   //If position is outside limits, cursor will not reposition.
   //dorefresh is optional and is default to true [force refresh].  If false, the screen doesn't
   //update immediately.  Set to false if you need speed within loops.
   virtual void locate(int row, int column);
   virtual void locate(int row, int column, bool dorefresh);

   //fills a screen with the specified color.  Erases any text on the screen.
   //relocates the cursor at 1,1 at end.
   virtual void fillScreen(short color);

   virtual void fillScreen(string color);

   virtual void center(char* text, int row);
   virtual void center(string text, int row);
   
   virtual int getKey();
   virtual int getKey(char *validkeys);
   virtual void print(char *text);
   virtual void print(const char *text);
   virtual void print(int text);
   virtual void print(char text);

   virtual char* getLine(char *defaultvalue, int maxwidth);

   virtual void drawBox(int x1, int y1, int x2, int y2);

   //get selection for menu
   virtual int getSelection(uimenu* menuvar);
   virtual int getSelection(formField *formval);
   virtual int getSelection(comboBox *comboval);   
   virtual int getSelection(listBox *listboxval);
   virtual int getSelection(multiSelectionListBox *listboxval);
   
   virtual string padd(string incoming, unsigned int length);

   virtual void drawUpArrow();
   virtual void drawDownArrow();

   virtual void drawVerticalLine();
   virtual void drawHorizonalLine();

   virtual void saveScreen();
   virtual void restoreScreen();       
private:
    int getSize(char *validkeys);
    bool isValid(int key, char *validkeys, int size);
    
    void initColors();
};

#endif
