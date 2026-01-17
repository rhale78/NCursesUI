#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include "date.h"
#include "foodItem.h"

using namespace std;

class order{
    
    public:
        order(string new_date, int new_party_size, string database_index);
        ~order();
        order(const order& copy);
        
        void setDate(string new_date);
        void setPartySize(int new_party_size);
        void setInstructions(string new_instruc);
        
        int  addTable(int new_table);
        int  addFoodItem(foodItem* new_item);
        bool removeFoodItem(int index);
        bool removeTable(int index);

        int  getNumFoodItems()  { return food_items.size(); }
        int  getNumTables()     { return tables.size();     }
       
        string getDate()                 { return order_date.getDate(); } 
        string getInstructions()         { return instructions;         }
        int getPartySize()               { return party_size;           }
        string getDbIndex()              { return db_index;             }
        foodItem* getFoodItem(int index) { return food_items[index];    }
        int getTable(int index)          { return tables[index];        }

    private:
        int party_size;
        string db_index;
        string instructions;
        date order_date;
        vector<int> tables;
        vector<foodItem*> food_items;        
};

#endif
