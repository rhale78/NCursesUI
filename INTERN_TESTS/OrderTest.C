
using namespace std;

#include <cppunit/TestCase.h>
#include <cppunit/TestFixture.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestResult.h>
#include <cppunit/TestSuite.h>
#include <cppunit/ui/text/TestRunner.h>

// Includes needed for test
#include <iostream>
#include <fstream>
#include "../Order.h" // which contains FoodItem.h

class OrderTest : public CppUnit::TestFixture {

private:
  // If need test objects to retain state between tests,
  // put them here


public:
  void setUp() {
    // Construct the test objects here



  }
  void tearDown() {
    // De-allocate test objects here



  }

  // Tests begin here
  void testClass() {
    
    foodItem food_item_array1[5]; // create temporary array of food items
    int people_in_party = 5;
    
    Order customer_order("20030101",people_in_party);
   
    //check correct date
    CPPUNIT_ASSERT(customer_order.getDate()=="20030101");
    
    //check people in party
    CPPUNIT_ASSERT(customer_order.getPeopleInParty()==5);

    //check set date
    customer_order.setDate("20030203");
    CPPUNIT_ASSERT(customer_order.getDate()=="20030203");

    //check set people in party
    customer_order.setPeopleInPart(6);
    CPPUNIT_ASSERT(customer_order.getPeopleInParty()==6);
    
    //check add food items and get food items
    customer_order.addFoodItem(&food_item_array1[0]);
    customer_order.addFoodItem(&food_item_array1[1]);
    customer_order.addFoodItem(&food_item_array1[2]);
    customer_order.addFoodItem(&food_item_array1[3]);
    customer_order.addFoodItem(&food_item_array1[4]);
   
    //should be returning correct memory address
    for(int i=0;i<customer_order.getNumFoodItems();i++)
        CPPUNIT_ASSERT(customer_order.getFoodItem(i)==&food_item_array1[i]); 
    
    //check add tables (table that someone sits at) and get tables
    customer_order.addTable(1);
    customer_order.addTable(2);
  
    //should return tables 1 and 2 
    for(int i=0;i<customer_order.getNumTables();i++)
        CPPUNIT_ASSERT(customer_order.getTable(i)); 
    
    //check special instructions for order
    customer_order.setInstructions("Don't forget Ketchup");
    CPPUNIT_ASSERT(customer_order.getInstructions()=="Don't forget Ketchup");
    
  }
  





  // Combine the tests into a suite
  static CppUnit::Test *suite() {
    CppUnit::TestSuite *suiteOfTests = 
      new CppUnit::TestSuite("OrderTestSuite");

    // For each test above, add it to suite
    suiteOfTests->addTest(new CppUnit::TestCaller<OrderTest>("testClass",
                          &OrderTest::testClass));



    return suiteOfTests;
  }
};

// run the suite
int main()
{
  CppUnit::TextUi::TestRunner runner;
  runner.addTest(OrderTest::suite());
  runner.run();
  return 0;
}
