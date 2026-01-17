using namespace std;
 
#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <fstream>
#include <iostream>
#include <vector>
#include <iostream>
#include <stdlib.h>
#include "menuentry.h"
#include "uimenu.h"
#include "cursesDisplay.h"
#include "screen.h"
#include "passwordfield.h"
#include "formfield.h"
#include "numericfield.h"
#include "datefield.h"
#include "dialogbox.h"
#include "label.h"
#include "colorchooser.h"
#include "mainchefmenu.h"


void setupDefaultsFile();
void loadDefaults();
int authenticate();
int checkAuthentication(string user, string password);

void chefScreen();
void waitorScreen();
void rootScreen();

//GLOBAL
display* displayType;

int main(int argc, char *argv[])
{
    displayType=new cursesDisplay();

    loadDefaults();

    int usertype;
    do
    {
        usertype=authenticate();

        if(usertype==1)
        {
            //chef screen
            chefScreen();
        }
        else if(usertype==2)
        {
            //waitor/waitress screen
            waitorScreen();
        }
        else if(usertype==3)
        {
            //root screen
            rootScreen();
        }
    }while(usertype>=0);
    
    displayType->cls();
    delete displayType;
    
    return EXIT_SUCCESS;
}

void loadDefaults()
{
    ifstream input("defaults.rst");
    if(input.fail())
    {
        setupDefaultsFile();
    }

    //load defaults
    
    input.close();
}

void setupDefaultsFile()
{
    ofstream output("defaults.rst");
    if(output.fail())
    {
        displayType->locate(1,1);
        displayType->print("Error.  Could not save to defaults file.  Program aborting.");
        displayType->locate(3,1);
        displayType->print("Press Enter to Exit.");
        displayType->getKey();
        exit(0);
    }
    //save defaults
}

int authenticate()
{
    displayType->cls();

    int failcount=0;

    do
    {
        vector <guiElement*> e;

        label *l=new label("Please enter username and password.",40-20+1,12-5+1);
        l->setDisplay(displayType);
        e.push_back(l);

        formField *ff=new formField("Username:",40-20+1,12-5+3,12);
        ff->setDisplay(displayType);
        e.push_back(ff);

        passwordField *pf=new passwordField("Password:",40-20+1,12-5+4,12);
        pf->setDisplay(displayType);
        e.push_back(pf);

        dialogBox *db=new dialogBox("Authentication", 40-20, 12-5,40,8,e);
        db->setDisplay(displayType);
        db->show();
        int sel=db->getSelection();
        db->hide();

        if(sel==-1||sel==2)
        {
            return -1;
        }
        if(sel==1)
        {
            int auth=checkAuthentication(ff->getData(),pf->getData());
            if(auth!=0) return auth;
        }

        failcount=failcount+1;

        vector <guiElement*> f;
        label * fl=new label("Invalid username or password.",40-15+1,8);
        fl->setDisplay(displayType);
        f.push_back(fl);

        dialogBox *db1=new dialogBox("Authentication Failed", 40-15, 12-5,30,4,f);
        db1->setDisplay(displayType);
        db1->show();
        db1->hide();
    }while(failcount<3);

    displayType->cls();
    displayType->locate(1,1);
    displayType->print("Authentication Failed.  Program Aborted.");
    displayType->locate(3,1);
    displayType->print("Press Enter to quit.");
    displayType->getKey();
    delete displayType;
    exit(0);
}

int checkAuthentication(string user, string password)
{
/*    ifstream input("users.rst");
    if(input.fail())
    {
        createUser(user, password);
        return true;
    }
    else*/
    {
        //replace with file-based username/password code
        if(user=="chef"&&password=="chef")
        {
            return 1;
        }
        else if(user=="waitress"&&password=="waitress")
        {
            return 2;
        }
        else if(user=="waitor"&&password=="waitor")
        {
            return 2;
        }
        else if(user=="root"&&password=="root")
        {
            return 3;
        }
        else
        {
            return 0;
        }
    }
}

void createUser(string user, string password)
{
    
}

void chefScreen()
{
    mainChefMenu *m=new mainChefMenu(30,8,displayType);
    //m->setDisplay(displayType);
    m->show();
    int sel;
    do
    {
        sel=m->getSelection();
        if(sel<0)
        {
            break;
        }

        m->handleSelection(sel);
    }while(sel>0);
}

void waitorScreen()
{
    
}

void rootScreen()
{
    
}

void tests()
{
/*    colorChooser *cc=new colorChooser(1,1);
    cc->setDisplay(displayType);
    cc->show();
    displayType->getKey();*/
/*    label *l=new label("This is a test",7,8);
    l->setDisplay(displayType);
    vector<guiElement*> tmp;
    tmp.push_back(l);

    dialogBox *d=new dialogBox("Test",6,7,17,7,tmp);
    d->setDisplay(displayType);
    displayType->locate(7,7);
    displayType->print("************");
    d->show();
    d->hide();
    displayType->getKey();*/
/*          vector <listBoxEntry> lbe;
        vector <listBoxLine> lbl1;
        vector <listBoxLine> lbl2;

        lbl1.push_back(string("Ok"));
        lbl2.push_back(string("Cancel"));

        lbe.push_back(listBoxEntry(&lbl1));
        lbe.push_back(listBoxEntry(&lbl2));
        listBox *lb=new listBox("Test",&lbe,1,1,2);
        lb->setDisplay(displayType);

        lb->show();
            displayType->getKey();*/
    /*vector <listBoxEntry> e;
    vector<listBoxLine> d;
    d.push_back(string("test"));
    d.push_back(string("here"));
    d.push_back(string("there"));
    vector <listBoxLine> f;
    f.push_back(string("Randy"));
    f.push_back(string("Rachel"));
    vector <listBoxLine> g;
    g.push_back(string("November"));
    g.push_back(string("December"));
    vector <listBoxLine> h;
    h.push_back(string("January"));
    h.push_back(string("February"));
    vector <listBoxLine> i;
    i.push_back(string("March"));
    i.push_back(string("April"));
    vector <listBoxLine> j;
    j.push_back(string("May"));
    j.push_back(string("June"));
    vector <listBoxLine> k;
    k.push_back(string("July"));
    k.push_back(string("August"));
    vector <listBoxLine> l;
    l.push_back(string("September"));
    l.push_back(string("Oct"));

    e.push_back(listBoxEntry(&d));
    e.push_back(listBoxEntry(&f));
    e.push_back(listBoxEntry(&g));
    e.push_back(listBoxEntry(&h));
    e.push_back(listBoxEntry(&i));
    e.push_back(listBoxEntry(&j));
    e.push_back(listBoxEntry(&k));
    e.push_back(listBoxEntry(&l));

    //listBox *lb=new listBox("Test",&e,1,1,10);
    multiSelectionListBox *lb=new multiSelectionListBox("Test",&e,1,1,10);
    lb->setDisplay(displayType);
    lb->show();
    //lb->getSelection();
    displayType->getKey();
    comboBox *ff=new comboBox("Test",&d,1,1,20);
    ff->setDisplay(displayType);

    ff->show();
    ff->getSelection();
    //ff->getSelectionVal();
    displayType->getKey();

    displayType->print(ff->getSelectionVal());
    displayType->getKey();

    //vector <guiElement*> g;
    vector <menuEntry> e;
    vector <menuEntry> e2;

    e.push_back(menuEntry("edit","e"));
    e.push_back(menuEntry("View","v"));
    e.push_back(menuEntry("Create","c"));
    e.push_back(menuEntry("Edit","E"));
    e.push_back(menuEntry("View","V"));

    e2.push_back(menuEntry("Food","F"));
    e2.push_back(menuEntry("Item","I"));
    e2.push_back(menuEntry("Chef","C"));
    e2.push_back(menuEntry("Order","O"));
    e2.push_back(menuEntry("Client","c"));

    uimenu *m=new uimenu("Chef",e2,40,5,true,displayType);
    m->setDisplay(displayType);
    m->show();
    g.push_back(new uimenu("Chef",e,5,5,true,displayType));
    g.push_back(new uimenu("Junk",e2,40,5,true,displayType));
    g.push_back(m);
    screen *s=new screen(&g);
    s->setDisplay(displayType);
    s->displayScreen();

    //s->handleScreen();
    //m->setDisplay(displayType);
    //m->show();
    //m->getSelection();
    //displayType->getKey();
    */
    //delete m;
   
}