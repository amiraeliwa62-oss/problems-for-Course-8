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
	cin >> year;
	return year;
}
bool IsLeap(short year)
{
	return((year % 100 != 0 && year % 4 == 0) || year %400== 0);
}

int checknuymberdayinmonth(short month, short year)
{
	if (month < 1 || month>12)
	{
		return 0;
	}

	int  daynumberinmonth[12] = { 31 ,28 ,31 ,30 , 31, 30,31 ,31 ,30 ,31,30,31 };

	return ((month == 2) ? (IsLeap(year) ? 29 : 28) : daynumberinmonth[month - 1]);

}
int CalculatetotalDaysfromtheBEginingoftheyear(int days, int month,int year)
{
	int totaldays = 0;
	for (int i = 0 ; i < month ; i++)
	{
		totaldays += checknuymberdayinmonth(i, year);

	}
	totaldays += days;	
    return totaldays;
}

struct stDate {


	short year;
	short Month;
	short day;
};

stDate GetDatefromDaysorderinyear(short Dayorderinyear, short year)
{

	stDate date;

	short Remainday = Dayorderinyear;
	short Monthday = 0;


	date.year = year;
	date.Month = 1;

	while (true)
	{
		Monthday = checknuymberdayinmonth(date.Month, year);
		
		if (Remainday > Monthday)
		{
			Remainday -= Monthday;
			date.Month++;
		}
		else
		{
			date.day = Remainday;
			break;
		}
	}


	return date;

}


int main()
{
	int days = readday();
	int month = readmonth();
	int year = readyear();
	int totaldays = CalculatetotalDaysfromtheBEginingoftheyear(days, month, year);
	cout << " Number of Days from the begining of the year is " << totaldays << endl;

	cout << " Date for [" << totaldays << "] is :" << days << "/" << month << "/" << year << endl;

	stDate date;
	date = GetDatefromDaysorderinyear( totaldays,  year);

	cout << " Date for [" << totaldays << "] is :" << date.day << "/" << date.Month << "/" << date.year << endl;

	system("pause>0");
	return 0;




}