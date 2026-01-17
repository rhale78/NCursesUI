///////////////////////////////////////////////////////////////
//File:     foodItem.h                                       //
//Author:   Robert Marts                                     //
//Date:     11/16/2003                                       //
//Purpose:  Define the foodItem class                        //
///////////////////////////////////////////////////////////////

#include <string>

using namespace std;

#ifndef FOODITEM_CLASS
#define FOODITEM_CLASS

class foodItem
{

    public:

        //CONSTRUCTORS
        foodItem();                             
        foodItem(string new_name,
                 string new_desc,
                 string new_price,
                 string database_index);
        foodItem(const foodItem& copy);

        //Modifying Member Functions
        void setName(const string new_name);
        void setDescription(const string new_desc);
        void setPrice(string new_price);

        //Constant Member Functions
        string getName()        { return name;        }
        string getDescription() { return description; }
        string getPrice()       { return price;       }
        string getDbIndex()     { return db_index;    }

    private:
        string db_index;
        string name;
        string description;
        string price;
};

#endif
