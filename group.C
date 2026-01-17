
#include "group.h"

int group::addFoodItem(foodItem *temp)
{
  items.push_back(temp);
  return items.size()-1;
}

bool group::removeFoodItem(int index)
{
    items.erase(items.begin()+index);
    return true;
}
