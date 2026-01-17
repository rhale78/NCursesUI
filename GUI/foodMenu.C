#include "foodMenu.h"

using namespace std;

foodMenu::foodMenu(){
    //constructor
    this->desc="";
    this->menuGroups.clear();
    this->db_index="";
}

foodMenu::foodMenu(string database_index){
    //constructor with database index
    this->desc="";
    this->menuGroups.clear();
    this->db_index=database_index;
}

foodMenu::foodMenu(const foodMenu& copy){
    //copy constructor
    this->menuDate=copy.menuDate;
    this->desc=copy.desc;
    this->menuGroups=copy.menuGroups;
    this->db_index=copy.db_index;
}

foodMenu::~foodMenu(){
    //destructor
    for(int i=0;i<menuGroups.size();i++){
        menuGroups.erase(menuGroups.begin()+i);
    }
}

string foodMenu::getDate(){
    return this->menuDate.getDate();
}

string foodMenu::getDescription(){
    return this->desc;
}

void foodMenu::setDate(string inputDate){
    date temp(inputDate); 
    menuDate=temp;
}

void foodMenu::setDescription(string desc){
    this->desc=desc;
}

int foodMenu::addFoodItem(int groupIndex, foodItem* food){
   //add food item to indexed group
   return menuGroups[groupIndex].addFoodItem(food);
}

bool foodMenu::removeFoodItem(int groupIndex, int foodItemIndex){
    //remove food item from proper group at proper index
    return this->menuGroups[groupIndex].removeFoodItem(foodItemIndex);
}

foodItem* foodMenu::getFoodItem(int groupIndex, int foodItemIndex){
    return menuGroups[foodItemIndex].getFoodItem(foodItemIndex);
}

int foodMenu::addGroup(string name){
    group temp;
    temp.setName(name);
    this->menuGroups.push_back(temp);
    return menuGroups.size()-1;
}

bool foodMenu::removeGroup(int index){
    menuGroups.erase(menuGroups.begin()+index);
    return true;
}
