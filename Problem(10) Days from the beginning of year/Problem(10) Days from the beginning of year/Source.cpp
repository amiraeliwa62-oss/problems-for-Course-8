#include<iostream>
#include<string>
using namespace std;
bool isleap(short year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
} 
short numberofDaysinmonth(short month, short year)
{
	if (month < 1 || month>12)
	{
		return 0;
	}

	int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return ((month == 2) ? (isleap(year) ? 29 : 28) : days[month-1]);
}

short numberofDaysfromtheBeginingtheyear(short day, short month, short year)
{
	short totalDays = 0;
	for (int i = 0;i <month;i++)
	{
		totalDays += numberofDaysinmonth(i, year);
	}
	
	totalDays += day;

	return  totalDays;
}

short readyear()
{
	short year = 0;
	cout << "Please,enter a year ?";
	cin >> year;
	return year;
}

short readmonth()
{
	short month = 0;
	cout << "Please,enter a Day ?";
	cin >> month;
	return month;
}

short readday()
{
	short day = 0;
	cout << "Please,enter a Day ?";
	cin >> day;
	return day;
}


int main()
{

	short day = readday();
	short month = readmonth();
	short year = readyear();

	cout << " number of days  from the Begining the year :"
		 << numberofDaysfromtheBeginingtheyear(day, month, year);

	system("pause>0");
	return 0;
}






























