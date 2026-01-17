#ifndef FOOD_MENU_H
#define FOOD_MENU_H

#include <string>
#include <vector>
#include "foodItem.h"
#include "date.h"
#include "group.h"

using namespace std;

class foodMenu{
    public:

        //Constructors
        foodMenu();
        foodMenu(string database_index);    // index is used for removal/updates into database (this is handled by database object)
        foodMenu(const foodMenu& copy);
        ~foodMenu();

        //Accessors
        string getDate();
        string getDescription();
        string getDbIndex()      { return db_index; }
        
        foodItem* getFoodItem(int groupIndex, int foodItemIndex);   // retrieves fooditem from existing group (not from database)
        
        int getNumGroups()      { return menuGroups.size(); }       // retrive number of groups in existing menu
        
        void setDate(string inputDate);                             // set date for menu (see date class for details)
        void setDescription(string desc);                           // set description for menu (i.e. "Christmas Day Menu")
       
        //Add/Remove Functiosn
        int  addGroup(string name);                                 // add group to menu - i.e. "Appetizers" (returns index to group)
        bool removeGroup(int index);                                // removes existing group's index (not removal from database)
        int  addFoodItem(int groupIndex, foodItem* food);           // add food item to existing group (returns index into group) 
        bool removeFoodItem(int groupIndex, int foodItemIndex);     // remove fooditem from existing group (not removal from database)

        
    private:
        vector<group> menuGroups; // stores menu groups (appetizers, etc)
        string db_index;          // stores string of index into database
        date menuDate;
        string desc;
};

#endif
