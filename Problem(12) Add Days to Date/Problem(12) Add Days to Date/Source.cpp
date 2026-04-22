#include<iostream>
#include<string>
using namespace std;

short readday()
{
	short day = 0;
	cout << "please,enter a day ?";
	cin >> day;
	return day;
}

short readmonth()
{
	short month = 0;
	cout << "please,enter a Month ?";
	cin >> month;
	return month;
}

short readyear()
{
	short year = 0;
	cout << "please,enter a day ?";
	cin  >> year;
	return year;
}

bool IsLeap(short year)
{
	return((year % 100 != 0 && year % 4 == 0) || year % 400 == 0);
}

int checknumberdayinmonth(short month, short year)
{
	if (month < 1 || month>12)
	{
		return 0;
	}

	int  daynumberinmonth[12] = { 31 ,28 ,31 ,30 , 31, 30,31 ,31 ,30 ,31,30,31 };

	return ((month == 2) ? (IsLeap(year) ? 29 : 28) : daynumberinmonth[month - 1]);

}
int CalculatetotalDaysfromtheBeginingoftheyear(int days, int month, int year)
{
	int totaldays = 0;
	for (int i = 0; i < month; i++)
	{
		totaldays += checknumberdayinmonth(i, year);

	}
	totaldays += days;
	return totaldays;
}

struct stDate {


	short year;
	short Month;
	short day;
};

int readnumberofdays(int days)
{
	
	cout << "How many Days to add ?";
	cin >> days;
	return days;
}

stDate DateAddDays(short days, stDate date)
{
	short Remainingdays = days + CalculatetotalDaysfromtheBeginingoftheyear(days, date.Month, date.year);
	short Monthday = 0;
	date.Month = 0;
	while (true)
	{
		Monthday = checknumberdayinmonth(date.Month, date.year);
		if (Remainingdays > Monthday)
		{
			Remainingdays -= Monthday;
			date.Month++;
			if (date.Month > 12)
			{
				date.Month = 1;
				date.year++;
			}
		}
		else
		{
			date.day = Remainingdays;
			break;
		}
	}
	return date;
}

stDate readfullDate()
{
	stDate date;
	date.day = readday();
	date.Month = readmonth();
	date.year = readyear();
	return date;
}

int main()
{
	stDate date = readfullDate();
	short days = readnumberofdays(days);

	date = DateAddDays(days, date);
	cout << " \n Date after adding [" << days << "] days is :";
	cout << date.day << "/" << date.Month << "/" << date.year;
	system("pause>0");
	return 0;

}