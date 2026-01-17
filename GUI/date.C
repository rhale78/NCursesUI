//date.C
#include"date.h"
#include <string>

date::date()
{
  month = day = year = 0;
}

date::date(int y, int m, int d)//date pattern forced by mysql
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


  year  = ((date_arr[0]-48)* 1000)+((date_arr[1]-48)*100)+
          ((date_arr[2]-48)* 10)  +((date_arr[3]-48));  
  month = ((date_arr[5]-48)* 10)  +((date_arr[6]-48));
  day   = ((date_arr[8]-48)* 10)  +((date_arr[9]-48));
}

string date::getDate()
{
  char cArr[11];
  cArr[0]  = 48+year/1000;
  cArr[1]  = 48+year%1000/100;
  cArr[2]  = 48+year%100/10;
  cArr[3]  = 48+year%10;
  cArr[4]  = '-';
  cArr[5]  = 48+month/10;
  cArr[6]  = 48+month%10; 
  cArr[7]  = '-';
  cArr[8]  = 48+day/10;
  cArr[9]  = 48+day%10;
  cArr[10] = 0;

  string strDate(cArr);
  return strDate;
}
