#ifndef DATA_BASE
#define DATA_BASE


#include <string>
#include <sqlplus.hh>
#include "foodItem.h"   //for list of food Items
#include "foodMenu.h"   //for list of food Menus
#include "order.h"      //for list of food Orders

using namespace std;

class database{

    public:
        database();
        ~database();
        
        //description is some substring to search for in existing menu

        
        vector<foodMenu> searchFoodMenu(date searchDate, string keyword);
        
        bool addFoodMenu(foodMenu menuToAdd);     
        bool removeFoodMenu(foodMenu menuToRemove);   
        bool updateFoodMenu(foodMenu menuToUpdate);
       
        vector<foodItem> searchFoodItem(string keyword);
        
        bool addFoodItem(foodItem foodToAdd);             
        bool removeFoodItem(foodItem foodToRemove);
        bool updateFoodItem(foodItem foodToUpdate);
       
        vector<order> searchOrder(date searchDate, string keyword);

        bool addOrder(order orderToAdd);
        bool removeOrder(order orderToRemove);
        bool updateOrder(order orderToUpdate);
       
        void clearForTesting();
         
    private: 

        void handleBadQuery(BadQuery &er);
        void handleBadConversion(BadConversion &er);
        void handleException(exception &er);
};

#endif
