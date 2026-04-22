#pragma warning(disable:4996)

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
	int day[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return(month == 2) ? Isleapyear(year) ? 29 : 28 : day[month - 1];

}

bool IsLastDayinmonth(stdate date)
{
	return(date.day) == checknumberofdays(date.month, date.year);

}

bool Islastmonthinyear(short month)
{
	return(month == 12);
}


bool IsDate1BeforeDate2(stdate date1, stdate date2)
{
	return (date1.year< date2.year) ? true : ((date1.year == date2.year) ? (date1.month < date2.month) ?
		true : (date1.month == date2.month) ? date1.day< date2.day : false : false);
}

stdate increasedateByoneday(stdate date)
{
	if (IsLastDayinmonth(date))
	{
		if (Islastmonthinyear(date.month))
		{
			date.month = 1;
			date.day = 1;
			date.year++;
		}
		else
		{
			date.day = 1;
			date.month++;
		}
	}
	else
	{
		date.day++;
	}
	return date;
}


stdate GetsystemDate()
{
	stdate date;
	time_t t = time(0);
	tm* now = localtime(&t);
	date.year = now->tm_year + 1900;
	date.month = now->tm_mon + 1;
	date.day = now->tm_yday;
	return date;
}

int GetDifferenceindays(stdate date1, stdate date2, bool IncludeEnddey = false)
{
	int days = 0;
	while (IsDate1BeforeDate2(date1, date2))
	{
		days++;
		date1 = increasedateByoneday(date1);

	}
	return  IncludeEnddey ? ++days : days;
}


int main()
{
	stdate date1 = readall();
	cout << endl;
	stdate date2 = GetsystemDate();
	
	cout << "Your age is : " << GetDifferenceindays(date1, date2, true) << " day(s) ";

	system("pause>0");
	return 0;

}
