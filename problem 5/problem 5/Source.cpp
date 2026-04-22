#include<iostream>
#include<string>
using namespace std;
int readyear()
{
	int year = 0;
	cout << "please,enter year ?" ;
	cin >> year;
	return year;

}

int readmonth()
{
	int month = 0;
	cout << "please,enter month ?" ;
	cin >> month;
	return month;

}
bool isleapyear(int year)
{

	return((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}
short numberofdaysinmonth(short month, short year)
{
	if (month < 1 || month>12)
	{
		return 0;
	}

	if (month == 2)
	{
		return isleapyear(year) ? 29 : 28;
	}

	short arr31Days[7] = { 1,3,5,7,8,10,12 };

	for (short i = 0 ; i < 7 ; i++)
	{
		if (arr31Days[i] == month)
		{
			return 31;
		}
	}
	return 30;
}


short numberofhoursinmonth(short month, short year)
{
	return numberofdaysinmonth(month, year) * 24;

}
short numberofminutesinmonth(short month, short year)
{
	return numberofhoursinmonth(month, year) * 60;

}
short numberofseconds(short month, short year)
{
	return numberofminutesinmonth(month, year) * 60;
}
int main()
{
	short year = readyear();
	short month = readmonth();
	 
	cout << " \n number of days in month [" << month << "] is " << numberofdaysinmonth(month, year) << endl;

	cout << " \n number of hours in month [" << month << "] is " << numberofhoursinmonth(month, year) << endl;

	cout << " \n number of Minutes in month [" << month << "] is " << numberofminutesinmonth(month, year) << endl;

	cout << " \n number of Seconds in month [" << month << "] is " << numberofseconds(month, year) << endl;

	

	
}















