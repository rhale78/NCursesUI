//Date.h

#ifndef DATE_H
#define DATE_H
#include <string>
using namespace std;

class date
{
  public:
    date();
    date(const date& copy);
    date(int, int, int);
    date(string);
    string getDate();
  private:
    int month, day, year;
};
#endif

