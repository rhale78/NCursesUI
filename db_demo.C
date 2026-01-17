
#include "date.h"
#include "foodItem.h"
#include "group.h"
#include "foodMenu.h"
#include "order.h"
#include "database.h"

using namespace std;


int main(){
    
    database db;
   
    cout << "\n\n**********************************\nDatabase Test for Food_Item\n**********************************\n\n";    
    
    db.clearForTesting(); // clears out database for testing
    cout << "Erased all items from Food_Item table\n";
   
    //do search to confirm clear
    vector<foodItem> results = db.searchFoodItem("Cheese"); 
    cout << "Found " << results.size() << " results for \"Cheese\"\n";
   
    // add this new food item 
    foodItem food("Cheeseburger","Tasty",2.23,"");
    db.addFoodItem(food); 
    cout << "Added (\"Cheeseburger\",\"Tasty\",2.23,\"\") to Food_Item table\n";
   
    //do search to confirm food item was added 
    results = db.searchFoodItem("Cheese");
    cout << "Found " << results.size() << " results for \"Cheese\"\n";
    
    // display results
    if(results.size()>0)
        cout << "Results: \n\n";
    for(int i=0;i<results.size();i++)
        cout << "\"" << results[i].getDbIndex() << "\"\t\t"
             << "\"" << results[i].getName() << "\"\t\t"
             << "\"" << results[i].getPrice() << "\"\t\t"
             << "\"" << results[i].getDescription() << "\"\n";

    cout << "\n\nWhat a cheesy demo.\n\n";
    return 0;
}
