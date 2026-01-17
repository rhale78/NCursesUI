using namespace std;

#include "display.h"

display::display()
{
}

display::~display()
{
}

int display::color(colorAttribute colorattr)
{   
}

int display::color(string foreground1, string background1)
{   
}

int display::color(short foreground1, short background1)
{
}

//Clearing screen
void display::cls()
{   
}

//Locating cursor
void display::locate (int row, int column)
{
    
}

void display::locate (int row, int column, bool dorefresh)
{   
}

//Filling screen with a background color
void display::fillScreen(short color)
{   
}

void display::fillScreen(string color)
{    
}

void display::center(char* text, int row)
{    
}

void display::center(string text,int row)
{
    
}

int display::getKey()
{   
}

int display::getKey(char *validkeys)
{   
}
void display::print(const char* text)
{
    
}
void display::print(char *text)
{    
}
void display::print(int text)
{
    
}
void display::print(char text)
{
    
}

char* display::getLine(char *defaultvalue, int maxwidth)
{    
}

void display::drawBox(int x1, int y1, int x2, int y2)
{
}

//get selection for menu
int display::getSelection(uimenu* menuval)
{
    return 0;
}

string display::padd(string incoming, unsigned int length)
{
    if(incoming.size()<length)
    {
        string tmp;
        for(unsigned int j=0;j<length-incoming.size()-1;j++)
        {
            tmp=tmp+" ";
        }
        return incoming+tmp;
    }
    return incoming;
}

int display::getSelection(formField *formval)
{
    return 0;
}

int display::getSelection(comboBox *comboval)
{
    return 0;
}

int display::getSelection(listBox *listboxval)
{
    return 0;
}

int display::getSelection(multiSelectionListBox *listboxval)
{
    return 0;
}

void display::drawUpArrow()
{
    
}

void display::drawDownArrow()
{
    
}

void display::drawVerticalLine()
{

}

void display::drawHorizonalLine()
{

}

void display::saveScreen()
{

}

void display::restoreScreen()
{

}
