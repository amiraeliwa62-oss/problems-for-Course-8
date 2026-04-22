#include<iostream>
using namespace std;
bool isleapyear(short year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

short numberofDaysinyear(short year)
{

	return isleapyear(year) ? 366 : 365;
}

short numberofhoursinyear(short year)
{
	return  numberofDaysinyear(year) * 24;
}

short numberofMinutesinyear(short year)
{
	return   numberofhoursinyear(year) * 60;
}


short numberofsecondsinyear(short year)
{
	return  numberofMinutesinyear(year) * 60;
}


short readyear()
{
	short year;
	cout << "\n please ,enter a year to check ?";
	cin >> year;
	return year;
}


int main()
{
	short year = readyear();

	cout << "\n number of days in year [" << year << "] is " << numberofDaysinyear(year);

	cout << "\n number of hours in year [" << year << "] is " << numberofhoursinyear (year);

	cout << "\n number of Minutes in year [" << year << "] is " << numberofMinutesinyear (year);

	cout << "\n number of Seconds in year [" << year << "] is " << numberofsecondsinyear(year);

	system("pause>0");

	return 0;


}