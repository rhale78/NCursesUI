
############################
MYSQL_INC=-I/usr/local/mysql/include
MYSQL_LIB=-L/usr/local/mysql/lib
DB_CC=/usr/bin/g++296
DB_INC=-I/u/csd/jbf/Pub/4667/mysql++-linux/include 
DB_LIB=/u/csd/jbf/Pub/4667/mysql++-linux/lib/libsqlplus.a
DB_OBJECTS=date.o foodItem.o group.o foodMenu.o order.o database.o db_demo.o
DB_FILES=date.C foodItem.C group.C foodMenu.C order.C database.C db_demo.C
########################
CS_CC=g++
CPPUNIT_ROOT=/u/csd/jbf/Pub/4667/CppUnit/cppunit-1.8.0
CPPUNIT_INCLUDES=$(CPPUNIT_ROOT)/include
CPPUNIT_LIBS=$(CPPUNIT_ROOT)/lib/libcppunit.a
########################

# TEST PROJECT IN DB
demo: $(DB_OBJECTS) 
	$(DB_CC) -g -o demo.exe $(DB_OBJECTS) $(DB_LIB) $(MYSQL_LIB) -lz -lmysqlclient

db_demo.o: db_demo.C
	$(DB_CC) $(DB_INC) $(MYSQL_INC) -g -c db_demo.C 

date.o:	date.C 
	$(DB_CC) -g -c date.C
	
foodItem.o: foodItem.C
	$(DB_CC) -g -c foodItem.C
	
group.o: group.C
	$(DB_CC) -g -c group.C

foodMenu.o: foodMenu.C 
	$(DB_CC) -g -c foodMenu.C

order.o: order.C 
	$(DB_CC) -g -c order.C

database.o: database.C
	$(DB_CC) $(DB_INC) $(MYSQL_INC) -g -c database.C 

clean: 
	rm demo.exe $(DB_OBJECTS)

# TEST PROJECT CLASSES IN CS 
rTest:
	$(CS_CC) -I$(CPPUNIT_INCLUDES) -g foodItem.C group.C foodMenu.C \
	order.C date.C rTest.C $(CPPUNIT_LIBS) -o rTest.out \

# NOW RUN CPPUNIT TESTS 
	./rTest.out

