using namespace std;

#include "textDisplay.h"

textDisplay::textDisplay():display()
{
	display();
	cls();
}
	



void textDisplay::cls();
{
	for (int i=0; i<24; i++)
		cout << endl;
}

int textDisplay::getKey()	//FIX LATER FOR IMMEDIATE KEY	
{
	char a;
	cin >> a;
	return (int)a;
}

int textDisplay::getSize(char *validkeys)
{
	int size=0;
	while(validkeys[size]!='\0')
	{
		size=size+1;
	}
	return size;
}

bool textDisplay::isValid(int key, char *validkeys, int size)
{
	for(int j=0; j<size;j++)
	{
		if(key==(int)validkeys[j])
		{
			return true;
		}
	}
	return false;
}

int textDisplay::getKey(char *validkeys)
{
	int size=getSize(validkeys);
	int key;
	
	do
	{
		key=getKey();
	}
	while(isValid(key, validkeys, size)==false);
	
	return key;
}

void textDisplay::print(const char * text)
{
	cout << text;
}

void textDisplay::print(char* text)
{
	cout << text;
}

char* textDisplay::getLine(char *defaultvalue, int maxwidth)
{
	string str;
	cin.getline(str);
	if (str=='\n')
		return defaultvalue;
	while (str.size()>maxwidth)
		//remove item at string index maxwidth until it fits
	const char* a=str.c_str();
	return a;
}

void textDisplay::drawBox(int x1, int y1, int x2, int y2)
{
	//DO NOTHING!!!
	
}
