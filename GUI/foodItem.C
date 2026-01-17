//////////////////////////////////////////////////////////////////
//File:     Food.C                                              //
//Author:   Robert Marts                                        //
//Date:     11/16/2003                                          //
//Purpose:  Implement the foodItem class.                       //
//////////////////////////////////////////////////////////////////

#include "foodItem.h"

using namespace std;

//CONSTRUCTOR W/O PARAMETERS
foodItem::foodItem()
{
    name = description = db_index = "";
    price = "0.0"; 
}

//CONSTRUCTOR W/ PARAMETERS
foodItem::foodItem(string new_name,  string new_desc,
                   string new_price, string database_index)
{
    name = new_name;
    description = new_desc;
    price = new_price;
    db_index = database_index;    
}

//COPY CONSTRUCTOR
foodItem::foodItem(const foodItem& copy){
    this->name = copy.name;
    this->description = copy.description;
    this->price = copy.price;
    this->db_index = copy.db_index;    
}

//string setName(new_name)
//Sets the object's name to the new name given.
void foodItem::setName(const string new_name)
{
    this->name = new_name;
}

//string setDescription(new_desc)
//Sets the object's description to the new one given.
void foodItem::setDescription(const string new_desc)
{
    this->description = new_desc;
}

//double setPrice(new_price)
//Sets the object's price to the new price given.
void foodItem::setPrice(string new_price)
{
    this->price = new_price;
}
