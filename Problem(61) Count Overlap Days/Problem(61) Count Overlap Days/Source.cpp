#include<iostream>
#include<string>
using namespace std;

struct stdate {
	int year;
	int month;
	int day;

};
struct stperiod
{
	stdate startdate;
	stdate enddate;
};

bool Isdate1BeforeDate2(stdate date1, stdate date2)
{
	return (date1.year < date2.year) ? true : (date1.year == date2.year) ? (date1.month < date2.month) ?
		true : (date1.month == date2.month) ? (date1.day < date2.day) : false : false;
}

bool Isdate1equalDate2(stdate date1, stdate date2)
{
	return  (date1.year == date2.year) ? 
		 (date1.month == date2.month) ? 
		(date1.day == date2.day) ?true:false: false : false;
}

bool Isdate1AfterDate2(stdate date1, stdate date2)
{

	return(!Isdate1BeforeDate2(date1, date2) && Isdate1equalDate2(date1, date2));
}

bool ISleapyear(short year)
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
	return (month == 2) ? (ISleapyear(year) ? 29 : 28) : days[month - 1] ;
}
bool Islastmonthinyear(short month)
{
	return (month == 12);

}

bool Islastdayinmonth(stdate date)
{
	return(date.day == numberofDaysinmonth(date.month, date.year));
}

stdate IncreaseDateByoneDay(stdate date)
{
	if (Islastdayinmonth(date))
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

int GetDifferenceinDays(stdate date1, stdate date2 ,bool IncludeEndday=false)
{
	int days = 0;
	while (Isdate1BeforeDate2(date1, date2))
	{
		date1 = IncreaseDateByoneDay(date1);
	}

	return IncludeEndday ? ++days : days;
}

enum endatecompare{before=-1,equal=0,after=1};

endatecompare comparedate(stdate date1, stdate date2)
{
	if (Isdate1BeforeDate2(date1, date2))
	{
		return   endatecompare::before;
	}
	if (Isdate1equalDate2(date1, date2))
	{
		return   endatecompare::equal;
	}

	else
		return  endatecompare::after;

}
int periodlengthdays(stperiod period1, bool IncludeEndday = false)
{

	return(GetDifferenceinDays(period1.startdate, period1.enddate, IncludeEndday));


}
bool Isoverlapperiods(stperiod period1, stperiod period2)
{

	if (comparedate(period1.startdate, period2.enddate) == endatecompare::before

		||

		comparedate(period1.enddate, period2.startdate) == endatecompare::after
		)

	return false;

	else
		return true;
}

bool IsDateperiod(stdate date, stperiod period)
{

	return (comparedate(date, period.startdate)== endatecompare::before
		||
		comparedate(date, period.enddate) == endatecompare::after
		);
}
int countoverlapdays(stperiod period1, stperiod period2)
{
	int period1length = periodlengthdays( period1, true);
	int period2length = periodlengthdays(period2, true);
	int overlapdays = 0;

	if (!Isoverlapperiods(period1, period2))
	{
		return 0;
	}

	if (period1length < period2length)
	{
		while (Isdate1BeforeDate2(period1.startdate, period2.enddate))
		{
			if (IsDateperiod(period1.startdate, period2))
			{
				overlapdays++;

				period1.startdate = IncreaseDateByoneDay(period1.startdate);
            }
		}
	}
	else
		while (Isdate1BeforeDate2(period2.startdate, period2.enddate))
		{
			if (IsDateperiod(period2.startdate, period1))
			{
				overlapdays++;

				period2.startdate = IncreaseDateByoneDay(period2.startdate);
			}
		}
	return overlapdays;
}

int readday()
{
	int day = 0;
	cout << "please, enter a day ?";
	cin >> day;
	return day;
}

int readmonth()
{
	int month = 0;
	cout << "please, enter a month ?";
	cin >> month;
	return month;
}

int readyear()
{
	int year = 0;
	cout << "please, enter a year ?";
	cin >> year;
	return year;
}
stdate readall()
{
	stdate date;
	date.day = readday();
	date.month = readmonth();
	date.year = readyear();
	return date;
}
stperiod readperiod()
{
	stperiod period;

	cout << "enter start Date ";
	cout << endl;
	period.startdate = readall();
	cout << endl;
	cout << "Enter End Date :";
	cout << endl;
	period.enddate = readall();

	return period;
	cout << endl;
}



int main()
{
	cout << " \n Enter Period 1 :";
	stperiod period1 = readperiod();
	

	cout << " \n Enter Period 2:";
	stperiod period2 = readperiod();

	cout << "\n Overlap Days Count Is :" <<
		countoverlapdays(period1, period2);

	system("pause>0");

	return 0;


}