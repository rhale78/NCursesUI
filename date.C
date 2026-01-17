//date.C
#include"date.h"
#include <string>

date::date()
{
  month = day = year = 0;
}

date::date(int m, int d, int y)
{
  month = m;
  day   = d;
  year  = y;
}

date::date(const date& copy){
    this->month = copy.month;
    this->day   = copy.day;
    this->year  = copy.year;
}

date::date(string s_date)
{
  const char * date_arr = s_date.c_str();
  int temp;

  month = ((date_arr[0]-48)* 10)  +((date_arr[1]-48));
  day   = ((date_arr[3]-48)* 10)  +((date_arr[4]-48));
  year  = ((date_arr[6]-48)* 1000)+((date_arr[7]-48)*100)+
          ((date_arr[8]-48)* 10)  +((date_arr[9]-48));  
}

string date::getDate()
{
  char cArr[11];
  cArr[0] = 48+month/10;
  cArr[1] = 48+month%10;
  cArr[2] = '/';
  cArr[3] = 48+day/10;
  cArr[4] = 48+day%10;
  cArr[5] = '/';
  cArr[6] = 48+year/1000;
  cArr[7] = 48+year%1000/100;
  cArr[8] = 48+year%100/10;
  cArr[9] = 48+year%10;
  cArr[10] = 0;

  string strDate(cArr);
  return strDate;
}
