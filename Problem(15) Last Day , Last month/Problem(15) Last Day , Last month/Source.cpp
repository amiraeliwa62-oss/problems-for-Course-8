#include<iostream>
#include<string>
using namespace std;
struct stdate {
	short year;
	short month;
	short day;
};
int readyear()
{
	int year = 0;
	cout << "please,enter year ?";
	cin >> year;
	return year;
}

int readmonth()
{
	int month = 0;
	cout << "please,enter month ?";
	cin >> month;
	return month;
}

int readday()
{
	int day = 0;
	cout << "please,enter day ?";
	cin >> day;
	return day;
}

stdate readall()
{
	stdate date;
	date.year = readyear();
	date.month = readmonth();
	date.day = readday();
	return date;
}

bool Isleapyear(short year)
{
	return (year % 400 == 0 && year % 4 == 0) || (year % 100 != 0);
}
int checknumberofdays(int month, int year)
{
	if (month < 1 && month < 2)
	{
		return 0;
	}
	int day[12] = {31,28,31,30,31,30,31,31,30,31,30,31};

	return(month == 2) ? Isleapyear(year) ? 29 : 28 : day[month - 1];

}
bool IsLastDayinmonth(stdate date)
{
	return(date.day) == checknumberofdays(date.month, date.year);

}

bool Islastmonthinyear(stdate date)
{
	return(date.month == 12);
}


int main()
{
	stdate date;
	date = readall();
	if (IsLastDayinmonth(date))
	{
		cout << " yes ,Day is last day in month ."<<endl;
	}
	else
	{
		cout << "No ,Day is Not last day in month ."<<endl;
	}

	if(Islastmonthinyear( date))
	{
		cout << " yes ,month is last month in year ." << endl;
	}
	else
	{
		cout << "No ,month is Not last month in year ."<<endl;
	}

	system("pause>0");

	return 0;
}