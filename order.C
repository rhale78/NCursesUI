
#include "order.h"

using namespace std;

//CONSTRUCTOR
order::order(string new_date, int new_party_size, string database_index)
{
    setDate(new_date);  
    party_size   = new_party_size;
    instructions = "";
    db_index = database_index;
    tables.clear();
    food_items.clear();
}

//DESTRUCTOR
order::~order()
{
}

//COPY CONSTRUCTOR
order::order(const order& copy)
{
    this->order_date=copy.order_date;
    this->party_size=copy.party_size;
    this->instructions=copy.instructions;
    this->db_index=copy.db_index;
    this->tables=copy.tables;
    this->food_items=copy.food_items;
}

//void setDate(new_date)
//Sets the object's date to the new date given.
void order::setDate(string new_date)
{
    date temp_date(new_date);
    this->order_date = temp_date;
}

//void setPeopleInPart(new_party_size)
//Sets the object's party size to the new size given.
void order::setPartySize(int new_party_size)
{
    party_size = new_party_size;
}

//void setInstructions(new_instruc)
//Sets the object's instructions to the new ones given.
void order::setInstructions(string new_instruc)
{
    instructions = new_instruc;
}

//void addTable(new_table)
int order::addTable(int new_table)
{
   this->tables.push_back(new_table);
   return tables.size()-1;
}

//void addFoodItem(new_item)
int order::addFoodItem(foodItem* new_item)
{
   this->food_items.push_back(new_item);
   return food_items.size()-1;
}

//bool removeFoodItem
bool order::removeFoodItem(int index)
{
    food_items.erase(food_items.begin()+index);
    return true;
}

bool order::removeTable(int index)
{
    tables.erase(tables.begin()+index);
    return true;
}
