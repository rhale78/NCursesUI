#include "database.h"


#define DATABASE    "4667-034-t2"
#define LOCATION    "student.cs.appstate.edu"
#define LOGIN       "jbf"
#define PASSWORD    "jbf123"

database::database(){
    //constructor
}

database::~database(){
    //destructor
}

/////////////////////////////////////////////////////////////////////////
//
//  FOODMENU DATABASE FUNCTIONS
//
/////////////////////////////////////////////////////////////////////////

vector<foodMenu> database::searchFoodMenu(date searchDate, string keyword){
    
    vector<foodMenu> search_results; // store results to pass back
   
    try {
        
        //establish connnection to database (has to happen each function)
        Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);
        
        //create query object attached to connection
        Query query = con.query();    
       
        //perform search in database
       
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
        
    return search_results;
}

bool database::addFoodMenu(foodMenu menuToAdd){
    
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //add foodMenu to database
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

bool database::removeFoodMenu(foodMenu menuToRemove){
    //table key embedded within foodMenu object   
    
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //do removal query to take foodMenu from database
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

bool database::updateFoodMenu(foodMenu menuToUpdate){
    //table key embedded within foodMenu object   
    
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //do update of foodMenu in database
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

/////////////////////////////////////////////////////////////////////////
//
//  FOODITEM DATABASE FUNCTIONS
//
/////////////////////////////////////////////////////////////////////////

vector<foodItem> database::searchFoodItem(string keyword){
    vector<foodItem> search_results;
    
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);
   
    //create query object attached to connection
    Query query = con.query();    
   
    //build up query
    query << "select * from Food_Item where Food_Name like \"%" << keyword 
          << "%\" or Description like \"%" << keyword << "%\"";

    //perform database search for foodItem(s)
    Result res = query.store();

    //store results in return vector
    Row row;
    for(Result::iterator i=res.begin();i!=res.end();i++){
        row = *i;
        string name(row[2].c_str());
        string desc(row[3].c_str());
        string db_index(row[0].c_str());
        int price = atoi(row[4].c_str()); 
        foodItem temp(name,desc,price,db_index);
        search_results.push_back(temp);
    }
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return search_results;
}

bool database::addFoodItem(foodItem foodToAdd){
    
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //build query
    query << "insert into Food_Item (Food_Name,Description,Price) values ('"
          << foodToAdd.getName() << "','" << foodToAdd.getDescription() << "','"
          << foodToAdd.getPrice() << "')";
   
    //add foodItem to database
    query.store();
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

bool database::removeFoodItem(foodItem foodToRemove){
    //table key embedded within foodItem object   
 
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //remove foodItem from database
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

bool database::updateFoodItem(foodItem foodToUpdate){
    //table key embedded within foodItem object   
    
    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //update foodItem in database
    
    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

/////////////////////////////////////////////////////////////////////////
//
//  ORDER DATABASE FUNCTIONS (won't be implemented this iteration) 
//
/////////////////////////////////////////////////////////////////////////

vector<order> database::searchOrder(date searchDate, string keyword){
    vector<order> search_results;

    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //do database search for foodItem(s)

    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return search_results;
}

bool database::addOrder(order orderToAdd){

    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //add foodItem to database

    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

bool database::removeOrder(order orderToRemove){
    //table key embedded within order object   

    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //remove foodItem from database

    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

bool database::updateOrder(order orderToUpdate){
    //table key embedded within order object   

    try {
        
    //establish connnection to database (has to happen each function)
    Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

    //create query object attached to connection
    Query query = con.query();    
    
    //update foodItem in database (perform update query)

    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    } 
    
    return true;
}

void database::clearForTesting(){

    try {

        //establish connnection to database (has to happen each function)
        Connection con(DATABASE,LOCATION,LOGIN,PASSWORD);

        //create query object attached to connection
        Query query = con.query();

        //clear out database
        query << "delete from Food_Item where 1=1";    //clear out fooditems
        query.store();

    } catch (BadQuery &er) {        // connection or query errors
      handleBadQuery(er);
    } catch (BadConversion &er) {   // handle bad conversions
      handleBadConversion(er);
    } catch (exception &er) {       // handle other exceptions
      handleException(er);
    }
}



void database::handleBadQuery(BadQuery &er){

    #ifdef USE_STANDARD_EXCEPTION
        cerr << "Error: " << er.what() << endl;
    #else
        cerr << "Error: " << er.error << endl;
    #endif
}

void database::handleBadConversion(BadConversion &er){
    #ifdef USE_STANDARD_EXCEPTION
        cerr << "Error: " << er.what() << "\"." << endl
             << "retrieved data size: " << er.retrieved
             << " actual data size: " << er.actual_size << endl;
    #else
        cerr << "Error: Tried to convert \"" << er.data << "\" to a \""
             << er.type_name << "\"." << endl;
    #endif
}

void database::handleException(exception &er){
    #ifdef USE_STANDARD_EXCEPTION
        cerr << "Error: " << er.what() << endl;
    #endif
}
