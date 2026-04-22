#pragma warning(disable:4996)
#include<iostream>
#include<string>
using namespace std;

struct stdate 
{
	short year;
	short month;
	short day;
};

bool isleapyear(short year)
{

	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
bool IsDate1BEforeDate2(stdate date1, stdate date2)
{
	return (date1.year < date2.year) ? true : (date1.year == date2.year) ?
		(date1.month < date2.month) ? true : (date1.month == date2.month) ?
		(date1.day < date2.day) : false : false;
}
short numberofdaysinmonth(short month, short year)
{
	if (month < 1 || month >12)
	{
		return 0;
	}
	int days[12] = { 31 , 28 , 31 , 30 , 31 , 30 , 31 , 31 , 30 , 31 , 30 , 31 };

	return (month == 2) ? isleapyear(year) ? 29 : 28 : days[month - 1];
}

bool Islastdayinmonth(stdate date)
{
	return (date.day) == (numberofdaysinmonth(date.month, date.year));
}

bool Islastmonthinyear(short month)
{
	return (month == 12);
}


stdate IncreaseDateByoneDay(stdate date)
{
	if (Islastdayinmonth(date))
	{
		if (Islastmonthinyear(date.month))
		{
			date.month++;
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

int GetDifferenceindays(stdate date1, stdate date2, bool IncludendDay = false)
{
	int Day = 0;
	while (IsDate1BEforeDate2(date1, date2))
	{

		Day++;
		date1 = IncreaseDateByoneDay(date1);

	}
	return  IncludendDay ? ++Day : Day;
}

short dayofweekorder(short day, short month, short year)
{
	short a, y, m;
	a = (14 - month) / 12;
	y = year - a;
	m = month + (12 * a) - 2;
	return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

short Dayofweekorder(stdate date)
{
	return (dayofweekorder(date.day, date.month, date.year));
}

string Dayshortname(short dayofweekorde)
{
	string arrdaynames[] = { "sun","Mon" ,"Tue","Wed","Thu","Fri" ,"Sat" };
	return arrdaynames[dayofweekorde];
}
short Isendofweek(stdate date)
{
	short day = Dayofweekorder(date);

	return (day == 5 || day == 6);
}

bool IsBusinessDay(stdate date)
{
	return !Isendofweek(date);
}

short Dayuntilltheendofweek(stdate date)
{
	return 6 - Dayofweekorder(date);

}

short daysuntilltheendofmonth(stdate date)
{
	stdate endofmonthdate;

	endofmonthdate.day = numberofdaysinmonth(date.month ,date.year);

	endofmonthdate.month = date.month;
	endofmonthdate.year = date.year;

	return  GetDifferenceindays(date, endofmonthdate, true);

}

short Daysuntilltheendofyear(stdate date)
{
	stdate endofyearsdate;
	endofyearsdate.day = 31;
	endofyearsdate.month = 12;
	endofyearsdate.year = date.year;


	return   GetDifferenceindays(date, endofyearsdate, true);

}

short readday()
{
	short day = 0;
	cout << "please,enter a day";
	cin >> day;
	return day;

}

short readmonth()
{
	short month;
	cout << "please,enter a month";
	cin >> month;
	return month;
}

short readyear()
{
	short year;
	cout << "please,enter a year";
	cin >> year;
	return year;
}

stdate  readall()
{
	stdate date;
	date.day = readday();
	date.month = readmonth();
	date.year = readyear();
	return date;
}


stdate getsystem()
{
	stdate date;
	time_t t = time(0);
	tm* now = localtime(&t);

	date.year = now->tm_year;
	date.month = now->tm_mon;
	date.day = now->tm_mday;

	return date;
}


int main()
{
	stdate date = getsystem();

	cout << "\n Today is " << Dayshortname(Dayofweekorder(date))
		<< date.day << "/" << date.month << "/" << date.year << endl;


	cout << "\n Is it End of week ?\n" << endl;
	if (Isendofweek(date))
	{
		cout << " Yes, it is is saturday ,it's a week end " << endl;

	}
	else
		cout << " No ,it is not end of week" << endl;

	
	cout << "\n\n IS it Business day ?" << endl;

	if (IsBusinessDay(date))
	{
		cout << "yes it is Business day ." << endl;
	}
	else
		cout << "No it is not Business day ." << endl;

	cout << "days untill end of week :" <<
		Dayuntilltheendofweek(date) << "(Days)" << endl;

	cout << "Days untill end of month :" <<
		daysuntilltheendofmonth(date) << "(Days)" << endl;

	cout << "Days untill end of year :" <<
		Daysuntilltheendofyear(date) << "(Days)" << endl;

	system("pause>0");
	return 0;

}