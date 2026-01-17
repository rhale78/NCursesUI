#ifndef REST_H
#define REST_H

using namespace std;
#include<vector>
#include<string>
#include "foodMenu.h"

class restaurant
{	
public:
	restaurant();
	void copyMenu(string);
	void copyMenu(int);
	void removeMenu(string);
	void removeMenu(int);
	void findMenu(string name, string descp, string date);

private:
	vector<foodMenu*> menus;

};


#endif
