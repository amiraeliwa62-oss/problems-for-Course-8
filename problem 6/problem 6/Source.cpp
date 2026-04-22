#include<iostream>
#include<string>
using namespace std;
int readyear()
{
	int year = 0;
	cout << "please,enter a year to check ?";
	cin >> year;
	return year;
}


int readmonth()
{
	int month = 0;
	cout << "please,enter a month to check ?";
	cin >> month;
	return month;
}

bool isleapyear(int year)
{
	return ((year % 100 != 0) || (year % 400 == 0 && year % 4 == 0));
}

 int checknumberofmonth(int year,int month)
{
	 if (month < 1 || month>12)
	 {
		 return 0;
	 }

	 int numberofDaysinmonth[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };


	 return (month == 2) ? (isleapyear(year) ? 29: 28) : numberofDaysinmonth[month-1];
	 
	 
}

int main()
{
	int year = readyear();
	int month = readmonth();
	

	cout << "Number of Days in month [" << month << "] is " << checknumberofmonth(year, month);
	
	system("pause>0");
	return 0;