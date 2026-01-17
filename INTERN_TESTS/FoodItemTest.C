#include <cppunit/TestCase.h>
#include <cppunit/TestFixture.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestResult.h>
#include <cppunit/TestSuite.h>
#include <cppunit/ui/text/TestRunner.h>

// Includes needed for test
#include <iostream>
#include <fstream>
#include "../foodItem.h"

using namespace std;

class foodItemTest : public CppUnit::TestFixture {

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
        foodItem dish1("Cheeseburger Platter","Tasty Cheeseburger w/ Fries",7.95);
       
        //test constructor
        CPPUNIT_ASSERT(dish1.getName()=="Cheeseburger Platter");
        CPPUNIT_ASSERT(dish1.getDescription()=="Tasty Cheeseburger w/ Fries");
        CPPUNIT_ASSERT(dish1.getPrice()==7.95); 
        
        //test set accessors
        dish1.setName("Healthy Cheeseburger Platter");
        dish1.setDescription("Tasty Healthy Cheeseburger w/ Fries");
        dish1.setPrice(8.50);

        CPPUNIT_ASSERT(dish1.getName()=="Healthy Cheeseburger Platter");
        CPPUNIT_ASSERT(dish1.getDescription()=="Tasty Healthy Cheeseburger w/ Fries");
        CPPUNIT_ASSERT(dish1.getPrice()==8.50); 
    
  }
  
  // Combine the tests into a suite
  static CppUnit::Test *suite() {
    CppUnit::TestSuite *suiteOfTests = 
      new CppUnit::TestSuite("foodItemTestSuite");

    // For each test above, add it to suite
    suiteOfTests->addTest(new CppUnit::TestCaller<foodItemTest>("testClass",
                          &foodItemTest::testClass));



    return suiteOfTests;
  }
};

// run the suite
int main()
{
  CppUnit::TextUi::TestRunner runner;
  runner.addTest(foodItemTest::suite());
  runner.run();
  return 0;
}
