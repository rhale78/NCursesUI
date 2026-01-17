using namespace std;

#ifndef GROUP_H
#define GROUP_H

#include <string>
#include <vector>
#include "date.h"
#include "foodItem.h"

class group
{

 public:

  //Constructors, paramaterized
  group()                           { name = ""; }
  group(string new_name)            { name = new_name; }

  //Member Functions
  void setName(string name)         { this->name = name; }
  string getName()                  { return name; }

  foodItem* getFoodItem(int index)  { return items[index];}

  int addFoodItem(foodItem *temp);
  bool removeFoodItem(int index);
  int getSize()                     { return items.size(); }

 private:
  string name;
  vector <foodItem*> items;

};

#endif
