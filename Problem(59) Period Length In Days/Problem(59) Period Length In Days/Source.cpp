#include<iostream>
#include<string>

using namespace std;

struct stdate {
	int year;
	int month;
	int day;
};

struct stperiod {
	stdate startdate;
	stdate enddate;
};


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

bool isleapyear(short year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}



bool ISDate1BEforeDate2(stdate date1, stdate date2)
{
	return (date1.year < date2.year) ? true : (date1.year == date2.year) ?
		(date1.month < date2.month) ? true : (date1.month == date2.month) ?
		(date1.day < date2.day) : false : false;
}



short numberofdaysinmonth(short month, short year)
{
	if (month < 1 || month>12)
	{
		return 0;

	}
	int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
	return (month == 2) ? (isleapyear(year) ? 29 : 28) : days[month - 1];

}

bool Islastdayinmonth(stdate date)
{
	return (date.day == numberofdaysinmonth(date.month, date.year));
}

bool Islastmonthinyear(short month)
{
	return (month == 12);
}


stdate IncreaseDateByOneDay(stdate date)
{
	if (Islastdayinmonth(date))
	{
		if (Islastmonthinyear(date.month))
		{
			date.day = 1;
			date.month = 1;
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

int GEtDifferenceinday(stdate date1, stdate date2, bool IncludeEnddate = false)
{
	int days = 0;

	while (ISDate1BEforeDate2(date1, date2))
	{
		days++;
		date1=IncreaseDateByOneDay( date1);
	}
	return  IncludeEnddate ? ++days : days;

}
stperiod   readperiod()
{
	stperiod period;
	cout << " Enter Start Period :" << endl;
	period.startdate = readall();

	cout << endl;

	cout << " Enter  End Period :" << endl;
	period.enddate = readall();

	return period;
}
int Isperiodlength(stperiod period, bool IncludeEnddate = false)
{
	
	return GEtDifferenceinday(period.startdate ,  period.enddate , IncludeEnddate);


}

int main()
{
	cout<< "Enter period 1: " << endl;
	stperiod period = readperiod();

	cout << endl;

	cout << "period length :" << Isperiodlength(period, false);

	cout<<" \n Period length (Includeing End date ) is:"<< Isperiodlength(period, true);

	system("pause>0");
	return 0;
}