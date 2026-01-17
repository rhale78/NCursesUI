using namespace std;

#include "cursesDisplay.h"

cursesDisplay::cursesDisplay()
:display()
{
    display();

    user_defined_colors=0;
    
    current.foreground=COLOR_WHITE;
    current.background=COLOR_BLACK;

    initscr();
    start_color();
    initColors();
    noecho();
    //nonl();
    meta(curscr,true);
    //intrflush(stdscr,true);
    keypad(curscr,true);
    raw();
    //turn cursor off to prevent it from interfering with screen
    curs_set(0);

    color(current);
    cls();
}

cursesDisplay::~cursesDisplay()
{
    echo();
    cls();
    endwin();
}

int cursesDisplay::color(colorAttribute colorattr)
{
    return color(colorattr.foreground,colorattr.background);
}

//foreground and background can be strings for the color names such as "black", "white", etc
//case must be all lower.
//if string not found or null it defaults to current.
int cursesDisplay::color(string foreground, string background)
{
    int fg=convertToColor(foreground);
    int bg=convertToColor(background);

    return color(fg,bg);
}

//converts color name to color integer.  Does not guarantee color will be correct
//as Curses has the ability to redefine colors and colors may appear differently on
//different terminals
int cursesDisplay::convertToColor(string colorname)
{
    if(colorname=="")
    {
        return -1;  //current color
    }
    if(colorname=="black")
    {
        return COLOR_BLACK;
    }
    if(colorname=="red")
    {
        return COLOR_RED;
    }
    if(colorname=="green")
    {
        return COLOR_GREEN;
    }
    if(colorname=="yellow")
    {
        return COLOR_YELLOW;
    }
    if(colorname=="blue")
    {
        return COLOR_BLUE;
    }
    if(colorname=="magenta")
    {
        return COLOR_MAGENTA;
    }
    if(colorname=="cyan")
    {
        return COLOR_CYAN;
    }
    if(colorname=="white")
    {
        return COLOR_WHITE;
    }
    return -1;
}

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
int cursesDisplay::color(short foreground, short background)
{
    if(has_colors()==false)
    {
        return NO_COLOR;
    }

    if(foreground==-1)
    {
        foreground=current.foreground;  //current foreground
    }
    if(background==-1)
    {
        background=current.background;     //current background
    }

    if(foreground<-1||background<-1||background>COLORS)
    {
        return INVALID_COLOR;
    }

    color_set(background*COLORS+foreground,NULL);
    
    /*if(foreground==COLOR_WHITE&&background==COLOR_BLACK)
    {
        color(COLOR_BLACK,COLOR_WHITE);
        attron(A_REVERSE);
        //color_set(0,NULL);
        current.foreground=COLOR_WHITE;
        current.background=COLOR_BLACK;
        return OK;
    }
    
   //due to limitations of Curses, this must be done or some similar implementation of such.
   //If colors were defined as normal, the formula should be background*(#Colors)+Foreground
   //but unfortunately the Curses documentation states that there is no guarantee this will
   //be the case so a lookup must be done.
   bool found=false;

   //code below didn't work correctly so having to use a non-curses way to keep track
   //of used colors
   
   for(short j=0;j<=255;j++)
   {
       short int fg=0;
       short int bg=0;

       //get the pair j and see if it matches what we're looking for
       pair_content(j,&fg,&bg);
       if(fg==foreground&&bg==background)
       {
           //it was found so set the color and get out of the loop
           found=true;
           color_set(j,NULL);
           break;
       }
       if(fg==background&&bg==foreground)
       {
           //might be possible to cheat and use reverse video here!
       }
   }

   if(found!=true)
   {
       for(int j=1;j<MAXCOLORS;j++)
       {
           colorEntry entry=colorEntries[j];
           if(entry.colorNumber==-1)
           {
               //not a valid colornumber so skip
               //continue;
           }
           if(entry.foreground==-1||entry.background==-1)
           {
               //continue;
           }
           if(entry.foreground==foreground&&entry.background==background)
           {
               found=true;
               color_set(entry.colorNumber,NULL);
               break;
           }
       }
   }
      
   //if it wasn't found, create a new pair for that color combination
   if(found==false)
   {
       //make sure we don't go over COLOR_PAIRS as that is the "technical" limit
       //of curses
       if(user_defined_colors+COLORS<COLOR_PAIRS)
       {
           int worked=init_pair(user_defined_colors+COLORS,foreground,background);
           if(worked==OK)
           {
               //activate color and advance user_defined colors
               color_set(user_defined_colors+COLORS,NULL);
               for(int j=0;j<MAXCOLORS;j++)
               {
                   colorEntry entry=colorEntries[j];
                   //find an empty entry
                   if(entry.colorNumber==-1)
                   {
                       //put the current values in the array
                       colorEntries[j].colorNumber=user_defined_colors+COLORS;
                       colorEntries[j].foreground=foreground;
                       colorEntries[j].background=background;
                       break;
                   }
               }
               user_defined_colors++;
           }
           else
           {
               //there was a curses error
               return CURSES_ERROR;
           }
       }
       else
       {
           //color limit reached
           return NOT_ENOUGH_COLORS;
       }
   }*/

   //keep track of the current fg/bg
   current.foreground=foreground;
   current.background=background;

   return OK;
}

//Similar to MS-DOS clear screen command [cls].
//Resets all colors to black excluding the basic colors.
//Sets the foreground to white and background to black and then
//clears the screen
void cursesDisplay::cls()
{
    initColors();
    color(COLOR_WHITE,COLOR_BLACK);
    clear();
}

//Position the cursor to the specified row and column.  Rows and columns start at 1, not 0.
//If position is outside limits, cursor will not reposition.
//dorefresh is optional and is default to true [force refresh].  If false, the screen doesn't
//update immediately.  Set to false if you need speed within loops.
void cursesDisplay::locate(int row, int column)
{
    locate(row,column,true);
}

void cursesDisplay::locate(int row, int column, bool dorefresh)
{
   row=row-1;
   column=column-1;
   if(row<=LINES&&row>=0)
   {
       if(column>COLS||column<0)
       {
           return;
       }
       else
       {
           move(row,column);
           if(dorefresh==true)
           {
               refresh();
           }
       }
   }
}

//fills a screen with the specified color.  Erases any text on the screen.
//relocates the cursor at 1,1 at end.
void cursesDisplay::fillScreen(short colorvar)
{
   color(-1,colorvar);
   for(int j=1;j<COLS+1;j++)
   {
       for(int k=1;k<LINES+1;k++)
       {
           locate(k,j,false);
           print(" ");
       }
   }
   refresh();
   locate(1,1);
}

void cursesDisplay::fillScreen(string color)
{
   fillScreen((short)convertToColor(color));
}

void cursesDisplay::center(char* text, int row)
{
   locate(row,COLS/2-strlen(text)/2);
   print(text);
}

void cursesDisplay::center(string text, int row)
{
    locate(row,COLS/2-text.size()/2);
    print(text.c_str());
}

int cursesDisplay::getKey()
{
    return wgetch(curscr);
}

int cursesDisplay::getSize(char *validkeys)
{
    int size=0;
    while(validkeys[size]!='\0')
    {
        size=size+1;
    }
    return size;
}

bool cursesDisplay::isValid(int key, char *validkeys, int size)
{
    for(int j=0;j<size;j++)
    {
        if(key==(int)validkeys[j])
        {
            return true;
        }
    }
    return false;
}

int cursesDisplay::getKey(char *validkeys)
{
    int size=getSize(validkeys);
    int key;
    do
    {
        key=getKey();
    }while(isValid(key,validkeys,size)==false);
    return key;
}


void cursesDisplay::print(const char *text)
{
    printw(text);
    refresh();
}

void cursesDisplay::print(char *text)
{
    printw(text);
    refresh();
}

void cursesDisplay::print(int text)
{
    printw("%d",text);
    refresh();
}

void cursesDisplay::print(char text)
{
    printw("%c",text);
    refresh();
}

char* cursesDisplay::getLine(char *defaultvalue, int maxwidth)
{
    
}

void cursesDisplay::drawUpArrow()
{
    addch(ACS_UARROW);
}
void cursesDisplay::drawDownArrow()
{
    addch(ACS_DARROW);
}

void cursesDisplay::drawBox(int x1, int y1, int x2, int y2)
{
    y2=y2+1;
    
    //first row
    locate(y1,x1);
    addch(ACS_ULCORNER);
    for(int j=1;j<x2-x1;j++)
    {
        locate(y1,x1+j);
        addch(ACS_HLINE);
        locate(y2,x1+j);
        addch(ACS_HLINE);
    }
    locate(y1,x2);
    addch(ACS_URCORNER);
    for(int j=1;j<y2-y1;j++)
    {
        locate(y1+j,x1);
        addch(ACS_VLINE);
        locate(y1+j,x2);
        addch(ACS_VLINE);
    }
    locate(y2,x1);
    addch(ACS_LLCORNER);
    locate(y2,x2);
    addch(ACS_LRCORNER);
}

int cursesDisplay::getSelection(uimenu* menuvar)
{
    vector <menuEntry> menuEntries=menuvar->getEntries();

    int key;
    unsigned int highlightPosition=menuvar->getHighlightPosition();
    int startX=menuvar->getStartX();
    int startY=menuvar->getStartY();

    int width=menuvar->getWidth();

    int selection=0;
    bool validkey=false;
            
    do
    {
        validkey=false;

        menuEntry menuentry=menuEntries[highlightPosition-1];

        //show highlighted position
        color(menuvar->getHighlightColor());
        locate(startY+highlightPosition,startX+1);
        string entry="("+menuentry.getHotkey()+")"+menuentry.getEntry();
        entry=padd(entry,width);
        const char * tmpentry=entry.c_str();
        print(tmpentry);

        do
        {
            key=getKey();
        }while(key==0);
        
        //erase highlight
        if(highlightPosition>0)
        {
            menuentry=menuEntries[highlightPosition-1];
        }
        
        color(menuvar->getTextColor());
        locate(startY+highlightPosition,startX+1);
        entry="("+menuentry.getHotkey()+")"+menuentry.getEntry();
        entry=padd(entry,width);
        const char *tmpentryb=entry.c_str();
        print(tmpentryb);
        
        if(key==KEY_UP)
        {
            highlightPosition=highlightPosition-1;
            validkey=true;
        }
        else if(key==KEY_DOWN)
        {
            highlightPosition=highlightPosition+1;
            validkey=true;
        }
        else if (key>KEY_CODE_YES)
        {
            key=-key;
            selection=highlightPosition;
            validkey=true;
        }
        else if(key<KEY_CODE_YES)       //key isn't a control key
        {
            if(char(key)==13||char(key)==10)   //enter
            {
                selection=highlightPosition;
                validkey=true;
            }
            for(unsigned int j=0;j<menuEntries.size();j++)
            {
                menuEntry entry=menuEntries[j];
                string hotkey=entry.getHotkey();
                const char* hotkeychar=hotkey.c_str();
                if((char)key==hotkeychar[0])
                {
                    highlightPosition=j+1;
                    selection=highlightPosition;
                    validkey=true;
                }
            }
            if(validkey==false)
            {
                if((char)key>' ')
                {
                    key=0;
                    selection=0;
                    beep();
                }
                else
                {
                    key=-key;
                    selection=highlightPosition;
                    validkey=true;
                }
            }
        }
        
        if(highlightPosition>menuEntries.size())
        {
            highlightPosition=1;
        }
        else if (highlightPosition<1)
        {
            highlightPosition=menuEntries.size();
        }

        if(selection>0)
        {
            highlightPosition=selection;
        }
        else
        {
            //highlightPosition=1;
        }
        menuvar->setHighlightPosition(highlightPosition);
    }
    while(!(validkey&&selection>0));

    refresh();

    if(key>0)
    {
        return selection;
    }
    else
    {
        return key;
    }
}

string cursesDisplay::padd(string incoming, unsigned int length)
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

void cursesDisplay::initColors()
{
    init_pair(0,7,0);
    for(short bg=0;bg<COLORS;bg++)
    {
        for(short fg=0;fg<COLORS;fg++)
        {
            init_pair(bg*COLORS+fg,fg,bg);
        }
    }
}

int cursesDisplay::getSelection(formField *formval)
{
    int keyvalue=0;

    string label=formval->getLabel();
    int labelsize=label.size();
    int x=formval->getStartX()+formval->getLabel().size()+1+formval->getData().size();
    int y=formval->getStartY();
    
    color(formval->getFormColor());
    locate(formval->getStartY(),formval->getStartX());
    print(formval->getLabel().c_str());

    color(formval->getTextColor());
    locate(formval->getStartY(),formval->getStartX()+labelsize+1);

    string tmpdata1=formval->getData();
    for(int j=0;j<tmpdata1.size();j++)
    {
        tmpdata1[j]=formval->getDisplayChar((unsigned int)tmpdata1[j]);
    }

    string tmpdatastring=padd(tmpdata1,formval->getMaxLength());
    const char* tmpdatachar=tmpdatastring.c_str();
    print(tmpdatachar);

    curs_set(1);
    locate(y,x);

    int input;
    int position=x;
    string tmpdata=formval->getData();
    
    do
    {
        do
        {
            input=formval->getInput();
            input=formval->handleInput(input,tmpdata.size());
            if(input>0)
            {
                if(tmpdata.size()<formval->getMaxLength())
                {
                    char key=formval->getDisplayChar(input);
                    tmpdata=tmpdata+(char)input;
                    locate(y,position);
                    print(key);
                    if(tmpdata.size()==formval->getMaxLength())
                    {
                        locate(y,position);
                    }
                    else
                    {
                        position=position+1;
                    }
                }
            }
        }while(input>=0);

        if(input==-KEY_BACKSPACE)   //backspace
        {
            if(tmpdata.size()>=formval->getMaxLength())
            {
                locate(y,position);
                print(" ");
                //position=position-1;
                locate(y,position);
                tmpdata.erase(tmpdata.size()-1,1);
                formval->handleBackspace(tmpdata);
            }
            else if(position>formval->getStartX()+formval->getLabel().size()+1&&tmpdata.size()>=1)
            {    
                position=position-1;
                locate(y,position);
                print(" ");
                locate(y,position);
                tmpdata.erase(tmpdata.size()-1,1);
                formval->handleBackspace(tmpdata);
            }
            else
            {
                locate(y,position);
            }
        }

        if(input==-27)  //escape
        {
            color(formval->getTextColor());
            locate(formval->getStartY(),formval->getStartX()+labelsize+1);
            string tmpdatastring=padd(formval->getData(),formval->getMaxLength());
            const char* tmpdatachar=tmpdatastring.c_str();
            print(tmpdatachar);

            formval->setData(formval->getData());   //force a check [for numeric, date, etc. type fields]
        }

        if(input==-10||input==-13||input==-KEY_LEFT||input==-KEY_RIGHT||input==-KEY_UP||input==-KEY_DOWN||input==-9)  //return
        {
            formval->setData(tmpdata);
        }
        if(input==-13||input==-10||input==-KEY_LEFT||input==-KEY_RIGHT||input==-KEY_UP||input==-KEY_DOWN||input==-27||input==-9)
        {
            curs_set(0);
            formval->show();
            return input;
        }
    }while(true);

    curs_set(0);

    formval->show();
    return input;
}

int cursesDisplay::getSelection(comboBox *comboval)
{
    int size1;
    if(comboval->getMaxLength()<=1)
    {
        size1=comboval->maxWidth();
    }
    else
    {
        size1=comboval->getMaxLength();
    }

    locate(comboval->getStartY(),comboval->getStartX());
    color(comboval->getLabelColor());
    print(comboval->getLabel().c_str());

    locate(comboval->getStartY(),comboval->getStartX()+comboval->getLabel().size()+1);
    color(comboval->getSelectionColor());
    string tmp=padd("",size1);
    print(tmp.c_str());
    
    locate(comboval->getStartY(),comboval->getStartX()+comboval->getLabel().size()+1);
    color(comboval->getSelectionColor());
    string *obj=new string((*comboval->getVector())[comboval->getSelectionVal()]);
    print(obj->c_str());
    
    int key;
    do
    {
        key=getKey();

        if(key==KEY_UP)
        {
            comboval->setSelection(comboval->getSelectionVal()-1);
        }
        else if(key==KEY_DOWN)
        {
            comboval->setSelection(comboval->getSelectionVal()+1);
        }
        else
        {
            key=-key;
        }

        if(comboval->getSelectionVal()<0)
        {
            comboval->setSelection(0);
        }
        if(comboval->getSelectionVal()>=comboval->getVector()->size())
        {
            comboval->setSelection(comboval->getVector()->size()-1);
        }
        
        locate(comboval->getStartY(),comboval->getStartX()+comboval->getLabel().size()+1);
        color(comboval->getSelectionColor());

        string tmp=padd("",size1);
        print(tmp.c_str());
    
        locate(comboval->getStartY(),comboval->getStartX()+comboval->getLabel().size()+1+size1+1);
        color(comboval->getArrowColor());
        
        if(comboval->getSelectionVal()>=1)
        {
            print("-");
        }
        else
        {
            print(" ");
        }

        locate(comboval->getStartY(),comboval->getStartX()+comboval->getLabel().size()+1);
        color(comboval->getSelectionColor());
        string *obj=new string((*comboval->getVector())[comboval->getSelectionVal()]);
        print(obj->c_str());

        locate(comboval->getStartY(),comboval->getStartX()+comboval->getLabel().size()+1+size1+2);
        color(comboval->getArrowColor());
        
        if(comboval->getSelectionVal()<=(comboval->getVector()->size())-2)
        {
            print("+");
        }
        else
        {
            print(" ");
        }
    }
    while(key>=0);

    comboval->show();
    return comboval->getSelectionVal();
}

int cursesDisplay::getSelection(listBox *listboxval)
{
    int width=listboxval->maxWidth()+6;

    if(listboxval->getDrawBox()==true)
    {
        color(listboxval->getBoxColor());

        drawBox(listboxval->getStartX(),listboxval->getStartY(),listboxval->getStartX()+width,listboxval->getStartY()+listboxval->getMaxHeight()+1);
    }

    if(listboxval->getLabel()!="\0")
    {
        color(listboxval->getLabelColor());
        locate(listboxval->getStartY(),listboxval->getStartX()+1);
        const char* tmplabel=listboxval->getLabel().c_str();
        print(tmplabel);
    }

    int key;
    do
    {
        if(listboxval->getSelectionVal()<0)
        {
            listboxval->setSelection(0);
        }
        if(listboxval->getSelectionVal()>=listboxval->getVector().size())
        {
            listboxval->setSelection(listboxval->getVector().size()-1);
        }
               
        color(listboxval->getTextColor());

        int totallines=0;
        bool printblank=false;
        for(int j=listboxval->getSelectionVal();totallines<listboxval->getMaxHeight()+1;j++)
        {
            if(j>=listboxval->getVector().size())
            {
                printblank=true;
                
                color(listboxval->getBoxColor());

                totallines=totallines+1;
                locate(listboxval->getStartY()+totallines,listboxval->getStartX()+1);
                print(padd(" ",width).c_str());
                
                locate(listboxval->getStartY()+listboxval->getMaxHeight()+1,listboxval->getStartX()+width);
                color(listboxval->getArrowColor());

                addch(ACS_VLINE);

                continue;
            }
            vector <listBoxLine*> lines=listboxval->getVector()[j]->getEntryData();
            for(unsigned int k=0;k<lines.size();k++)
            {
                string lineData=lines[k]->getData();
                colorAttribute color1;
                if(j==listboxval->getSelectionVal())
                {
                    color1=lines[k]->getHighlightColor();    
                }
                else
                {
                    color1=lines[k]->getTextColor();
                }
                
                totallines=totallines+1;
                if(totallines>listboxval->getMaxHeight()+1)
                {
                    continue;
                }
                color(color1);
                if(k==0)
                {
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+width-1);
                    print(" ");
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+1);
                }
                else
                {
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+1);
                    print(" ");
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+2);
                }

                print(padd(lineData.c_str(),width-1).c_str());
            }
            if(totallines>listboxval->getMaxHeight()+1)
            {
                continue;
            }
        }

        locate(listboxval->getStartY()+1,listboxval->getStartX()+width);
        color(listboxval->getArrowColor());

        if(listboxval->getSelectionVal()>=1)
        {
            print("-");
        }
        else
        {
            addch(ACS_VLINE);
        }

        locate(listboxval->getStartY()+listboxval->getMaxHeight()+1,listboxval->getStartX()+width);
        color(listboxval->getArrowColor());
        
        if(listboxval->getSelectionVal()<=listboxval->getVector().size()&&totallines>listboxval->getMaxHeight()&&printblank==false)
        {
            print("+");
        }
        else
        {
            addch(ACS_VLINE);
        }

        key=getKey();

        if(key==KEY_UP)
        {
            listboxval->setSelection(listboxval->getSelectionVal()-1);
        }
        else if(key==KEY_DOWN)
        {
            listboxval->setSelection(listboxval->getSelectionVal()+1);
        }
        else
        {
            key=-key;
        }
    }while(key>=0);

    return listboxval->getSelectionVal();
}

int cursesDisplay::getSelection(multiSelectionListBox *listboxval)
{
    int width=listboxval->maxWidth()+6;

    if(listboxval->getDrawBox()==true)
    {
        color(listboxval->getBoxColor());

        drawBox(listboxval->getStartX(),listboxval->getStartY(),listboxval->getStartX()+width,listboxval->getStartY()+listboxval->getMaxHeight()+1);
    }

    if(listboxval->getLabel()!="\0")
    {
        color(listboxval->getLabelColor());
        locate(listboxval->getStartY(),listboxval->getStartX()+1);
        const char* tmplabel=listboxval->getLabel().c_str();
        print(tmplabel);
    }

    int key;
    do
    {
        if(listboxval->getSelectionVal()<0)
        {
            listboxval->setSelection(0);
        }
        if(listboxval->getSelectionVal()>=listboxval->getVector().size())
        {
            listboxval->setSelection(listboxval->getVector().size()-1);
        }

        color(listboxval->getTextColor());

        int totallines=0;
        bool printblank=false;
        for(int j=listboxval->getSelectionVal();totallines<listboxval->getMaxHeight()+1;j++)
        {
            if(j>=listboxval->getVector().size())
            {
                printblank=true;

                color(listboxval->getBoxColor());

                totallines=totallines+1;
                locate(listboxval->getStartY()+totallines,listboxval->getStartX()+1);
                print(padd(" ",width).c_str());

                locate(listboxval->getStartY()+listboxval->getMaxHeight()+1,listboxval->getStartX()+width);
                color(listboxval->getArrowColor());

                addch(ACS_VLINE);

                continue;
            }
            vector <listBoxLine*> lines=listboxval->getVector()[j]->getEntryData();
            for(unsigned int k=0;k<lines.size();k++)
            {
                bool sel=listboxval->getVector()[j]->getSelected();
                
                string lineData=lines[k]->getData();
                colorAttribute color1;
                if(j==listboxval->getSelectionVal())
                {
                    color1=(listboxval->getSelectionColor());
                }
                else if (sel==true)
                {
                    color1=lines[k]->getHighlightColor();
                }
                else
                {
                    color1=lines[k]->getTextColor();
                }

                
                totallines=totallines+1;
                if(totallines>listboxval->getMaxHeight()+1)
                {
                    continue;
                }
                color(color1);
                if(k==0)
                {
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+width-1);
                    print(" ");
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+1);
                }
                else
                {
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+1);
                    print(" ");
                    locate(listboxval->getStartY()+totallines,listboxval->getStartX()+2);
                }

                print(padd(lineData.c_str(),width-1).c_str());
            }
            if(totallines>listboxval->getMaxHeight()+1)
            {
                continue;
            }
        }

        locate(listboxval->getStartY()+1,listboxval->getStartX()+width);
        color(listboxval->getArrowColor());

        if(listboxval->getSelectionVal()>=1)
        {
            print("-");
        }
        else
        {
            addch(ACS_VLINE);
        }

        locate(listboxval->getStartY()+listboxval->getMaxHeight()+1,listboxval->getStartX()+width);
        color(listboxval->getArrowColor());

        if(listboxval->getSelectionVal()<=listboxval->getVector().size()&&totallines>listboxval->getMaxHeight()&&printblank==false)
        {
            print("+");
        }
        else
        {
            addch(ACS_VLINE);
        }

        key=getKey();

        if(key==KEY_UP)
        {
            listboxval->setSelection(listboxval->getSelectionVal()-1);
        }
        else if(key==KEY_DOWN)
        {
            listboxval->setSelection(listboxval->getSelectionVal()+1);
        }
        else if((char)key==32)  //space
        {
            //toggle
            listboxval->getVector()[listboxval->getSelectionVal()]->setSelected(!listboxval->getVector()[listboxval->getSelectionVal()]->getSelected());
        }
        else
        {
            key=-key;
        }
    }while(key>=0);

    return listboxval->getSelectionVal();
}

void cursesDisplay::drawVerticalLine()
{
    addch(ACS_VLINE);    
}

void cursesDisplay::drawHorizonalLine()
{
    addch(ACS_HLINE);
}

void cursesDisplay::saveScreen()
{
    scr_dump("tmp12345.rst");
}

void cursesDisplay::restoreScreen()
{
    scr_restore("tmp12345.rst");
    refresh();
}
