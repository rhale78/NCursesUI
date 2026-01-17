#include <cppunit/TestCase.h>
#include <cppunit/TestFixture.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestResult.h>
#include <cppunit/TestSuite.h>
#include <cppunit/ui/text/TestRunner.h>

// Includes needed for test
#include "date.h"
#include "foodItem.h"
#include "foodMenu.h"
#include "group.h"
#include "order.h"

class rTest : public CppUnit::TestFixture {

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


  void orderTest() {
    foodItem food_item_array1[5]; // create temporary array of food items
    int people_in_party = 5;
    string db_index = "00123";
    string entered_date = "01/01/2003";

    order customer_order(entered_date,people_in_party,db_index);

    //check correct db_index
    CPPUNIT_ASSERT(customer_order.getDbIndex()=="00123");
    
    //check correct date
    CPPUNIT_ASSERT(customer_order.getDate()=="01/01/2003");

    //check people in party
    CPPUNIT_ASSERT(customer_order.getPartySize()==5);

    //check set date
    customer_order.setDate("02/03/2003");
    CPPUNIT_ASSERT(customer_order.getDate()=="02/03/2003");

    //check set people in party
    customer_order.setPartySize(6);
    CPPUNIT_ASSERT(customer_order.getPartySize()==6);

    //check add food items and get food items
    customer_order.addFoodItem(&food_item_array1[0]);
    customer_order.addFoodItem(&food_item_array1[1]);
    customer_order.addFoodItem(&food_item_array1[2]);
    customer_order.addFoodItem(&food_item_array1[3]);
    customer_order.addFoodItem(&food_item_array1[4]);
    CPPUNIT_ASSERT(customer_order.getNumFoodItems()==5);

    //should be returning correct memory address
    for(int i=0;i<customer_order.getNumFoodItems();i++)
        CPPUNIT_ASSERT(customer_order.getFoodItem(i)==&food_item_array1[i]);

    //check add tables (table that someone sits at) and get tables
    customer_order.addTable(1);
    customer_order.addTable(2);
    CPPUNIT_ASSERT(customer_order.getNumTables()==2);

    //should return tables 1 and 2
    for(int i=0;i<customer_order.getNumTables();i++)
        CPPUNIT_ASSERT(customer_order.getTable(i));

    //check special instructions for order
    customer_order.setInstructions("Don't forget Ketchup");
    CPPUNIT_ASSERT(customer_order.getInstructions()=="Don't forget Ketchup");

    //check copy constructor to make sure everything gets copied
    order copy_order = customer_order;
    CPPUNIT_ASSERT(copy_order.getDbIndex()=="00123");
    CPPUNIT_ASSERT(copy_order.getDate()=="02/03/2003");
    CPPUNIT_ASSERT(copy_order.getPartySize()==6);
    for(int i=0;i<copy_order.getNumTables();i++)
        CPPUNIT_ASSERT(copy_order.getTable(i));
    for(int i=0;i<copy_order.getNumFoodItems();i++)
        CPPUNIT_ASSERT(copy_order.getFoodItem(i)==&food_item_array1[i]);
    CPPUNIT_ASSERT(copy_order.getInstructions()=="Don't forget Ketchup");
    
    //test removing a fooditem
    foodItem* food = new foodItem();
    int num_food_items_before_add = customer_order.getNumFoodItems();
    int food_added_index = customer_order.addFoodItem(food);
    CPPUNIT_ASSERT(customer_order.getNumFoodItems()==num_food_items_before_add+1);
    CPPUNIT_ASSERT(customer_order.removeFoodItem(food_added_index)==true);
    CPPUNIT_ASSERT(customer_order.getNumFoodItems()==num_food_items_before_add);
  }


  
  // Food Menu Test
  void foodMenuTest() {
    //test constructor without parameters
    foodMenu menu1;
    CPPUNIT_ASSERT(menu1.getDate()=="00/00/0000");
    CPPUNIT_ASSERT(menu1.getDescription()=="");
    CPPUNIT_ASSERT(menu1.getNumGroups()==0);
    CPPUNIT_ASSERT(menu1.getDbIndex()=="");
    //test constructor with database index
    foodMenu database_created_menu("000123");
    CPPUNIT_ASSERT(database_created_menu.getDate()=="00/00/0000");
    CPPUNIT_ASSERT(database_created_menu.getDescription()=="");
    CPPUNIT_ASSERT(database_created_menu.getNumGroups()==0);
    CPPUNIT_ASSERT(database_created_menu.getDbIndex()=="000123");
    //test of set functions
    menu1.setDescription("yummmmm");
    CPPUNIT_ASSERT(menu1.getDescription()=="yummmmm");
    menu1.setDate("01/01/2001");
    CPPUNIT_ASSERT(menu1.getDate()=="01/01/2001");
    //test copy constructor
    foodMenu menu2=menu1; 
    CPPUNIT_ASSERT(menu2.getDescription()=="yummmmm");
    CPPUNIT_ASSERT(menu2.getDate()=="01/01/2001");
    CPPUNIT_ASSERT(menu1.getNumGroups()==0);
    //test adding group
    int testGroupIndex = menu1.addGroup("breakfast");
    CPPUNIT_ASSERT(menu1.getNumGroups()==1);
    //test adding fooditem to group 1
    foodItem *testFood = new foodItem;
    int testFoodItemIndex = menu1.addFoodItem(testGroupIndex,testFood);
    CPPUNIT_ASSERT(menu1.getFoodItem(testGroupIndex,testFoodItemIndex)==testFood);
    //test removing food item
    CPPUNIT_ASSERT(menu1.removeFoodItem(testGroupIndex,testFoodItemIndex)==true);
    //test removing group
    menu1.removeGroup(testGroupIndex);
    CPPUNIT_ASSERT(menu1.getNumGroups()==0);

    delete testFood;
  }

  // Tests begin here
  // Tests for foodItem
  void foodItemTest() {
        foodItem dish1("Cheeseburger Platter","Tasty Cheeseburger w/ Fries",7.95,"00123");

        //test constructor w/ parameters
        CPPUNIT_ASSERT(dish1.getName()=="Cheeseburger Platter");
        CPPUNIT_ASSERT(dish1.getDescription()=="Tasty Cheeseburger w/ Fries");
        CPPUNIT_ASSERT(dish1.getPrice()==7.95);
        CPPUNIT_ASSERT(dish1.getDbIndex()=="00123");

        //test constructor w/o parameters
        foodItem dish2;
        CPPUNIT_ASSERT(dish2.getName()=="");
        CPPUNIT_ASSERT(dish2.getDescription()=="");
        CPPUNIT_ASSERT(dish2.getPrice()==0.0);
        CPPUNIT_ASSERT(dish2.getDbIndex()=="");
        
        //test copy constructor
        foodItem dish3=dish1;
        CPPUNIT_ASSERT(dish3.getName()=="Cheeseburger Platter");
        CPPUNIT_ASSERT(dish3.getDescription()=="Tasty Cheeseburger w/ Fries");
        CPPUNIT_ASSERT(dish3.getPrice()==7.95);
        CPPUNIT_ASSERT(dish3.getDbIndex()=="00123");

        //test set accessors
        dish1.setName("Healthy Cheeseburger Platter");
        dish1.setDescription("Tasty Healthy Cheeseburger w/ Fries");
        dish1.setPrice(8.50);

        CPPUNIT_ASSERT(dish1.getName()=="Healthy Cheeseburger Platter");
        CPPUNIT_ASSERT(dish1.getDescription()=="Tasty Healthy Cheeseburger w/ Fries");
        CPPUNIT_ASSERT(dish1.getPrice()==8.50);

  }


  // Tests for group
  void groupConstructorTest()
  {
    group grp;
    group grp2("appetizers");
    CPPUNIT_ASSERT(grp2.getName() == "appetizers");
    CPPUNIT_ASSERT(grp.getName() == "");
  }

  void groupTestFunctions()
  {
    group grp;
    foodItem* testItem = new foodItem;
    int location = grp.addFoodItem(testItem); // passes back index for group
    CPPUNIT_ASSERT(grp.getFoodItem(location)==testItem);
    delete testItem;
  }

  // Tests for date
  void dateTest()
  {
    //date works CHANGE IT AND DIE!
    string beginning   = "00/00/0000";
    string christmas   = "12/25/2003";
    string april_fools = "04/01/2003";
    date a;
    date b(christmas);
    date c(4,1,2003);
    //test constructor and function
    CPPUNIT_ASSERT(a.getDate()==beginning);
    CPPUNIT_ASSERT(b.getDate()==christmas);
    CPPUNIT_ASSERT(c.getDate()==april_fools);
  }

  // Combine the tests into a suite
  static CppUnit::Test *suite() {
    CppUnit::TestSuite *suiteOfTests = 
      new CppUnit::TestSuite("rTestSuite");

    // For each test above, add it to suite
    suiteOfTests->addTest(new CppUnit::TestCaller<rTest>("orderTest",
							 &rTest::orderTest));
    suiteOfTests->addTest(new CppUnit::TestCaller<rTest>("foodMenuTest",
							 &rTest::foodMenuTest));
    suiteOfTests->addTest(new CppUnit::TestCaller<rTest>("foodItemTest",
							 &rTest::foodItemTest));
    suiteOfTests->addTest(new CppUnit::TestCaller<rTest>("groupConstructorTest",
                                                         &rTest::groupConstructorTest));
    suiteOfTests->addTest(new CppUnit::TestCaller<rTest>("groupTestFunctions",
                                                         &rTest::groupTestFunctions));
    suiteOfTests->addTest(new CppUnit::TestCaller<rTest>("dateTest",
                                                         &rTest::dateTest));

    return suiteOfTests;
  }
};

// run the suite
int main()
{
  CppUnit::TextUi::TestRunner runner;
  runner.addTest(rTest::suite());
  runner.run();
  return 0;
}
