#include<iostream>
#include<string>
using namespace std;
struct stdate {
	int year;
	int month;
	int day;
};

bool Isleapyear(short year)
{

	return(year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
short numberofDayinmonth(short month, short year)
{
	if (month < 1 || month >12)
	{
		return 0;

	}
	int days[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return (month == 2) ? (Isleapyear(year) ? 29 : 28) : days[month - 1];
}

bool Islastdayinmonth(stdate date)
{

	return (date.day == numberofDayinmonth(date.month, date.year));
}
bool IsLastmonthinyear(short month)
{
	return(month == 12);
}

stdate IncreaseDateByoneDay(stdate date)
{
	if (Islastdayinmonth(date))
	{
		if (IsLastmonthinyear(date.month))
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

stdate IncreaseDateByoneweek(stdate date)
{
	for (int i = 0;i < 7;i++)
	{
		date = IncreaseDateByoneDay(date);
	}

	return date;
}

stdate IncreaseDateByXweek(short weeks, stdate date)
{
	for (int i = 0;i < weeks;i++)
	{
		date = IncreaseDateByoneweek(date);
	}
	return date;
}

stdate IncreaseDateByoneMonth(stdate date)
{
	if (date.month == 12)
	{
		date.month = 1;
		date.year++;
	}
	else
	{
		date.month++;
	}
	short numberofdayincurrenttmonth = numberofDayinmonth(date.month, date.year);
	if (date.day > numberofdayincurrenttmonth)
	{
		date.day = numberofdayincurrenttmonth;
	}
	return date;

}
stdate IncreaseDateByXDays(short days, stdate date)
{
	for (int i = 0;i < days;i++)
	{
		date = IncreaseDateByoneDay(date);
	}

	return date;
}
stdate IncreaseDateByXmonths(short months, stdate date)
{

	for (int i = 0;i < months;i++)
	{
		date = IncreaseDateByoneMonth(date);
	}

	return date;

}
stdate increasedatebyoneyear(stdate date)
{
	date.year++;
	return date;
}

stdate increasedatebyXyear( short years,stdate date)
{
	for (int i = 0;i < years;i++)
	{
		date = increasedatebyoneyear(date);
	}
	return date;
}
stdate increasedateByXyearfaster(short years, stdate date)
{
	date.year += years;
	return date;
}

stdate increasedateByoneDecode(stdate date)
{
	date.year += 10;
	return date;

}
stdate increasedateByXDecode(short Decods, stdate date)
{
	for (int i = 0 ; i < Decods*10 ;i++)
	{
		date = increasedateByoneDecode(date);
	}
	return date;
}

stdate increasedateByXDecodefaster(short Decods, stdate date)
{
	date.year += Decods * 10;
	return date;
}

stdate IcreaseDateByonecentury(stdate date)
{
	date.year += 100;
	return date;
}

stdate increasedateByXcenturyfaster(short century, stdate date)
{
	date.year += century * 100;
	return date;
}
stdate increasedateByXDecode(short  century, stdate date)
{
	for (int i = 0; i < century * 100;i++)
	{
		date = IcreaseDateByonecentury(date);
	}
	return date;
}

stdate increasedateByoneMillennium( stdate date)
{
	date.year +=1000;
	return date;
}


stdate increasedateByXcenturyfaster(short millennium, stdate date)
{
	date.year += millennium * 1000;
	return date;
}
stdate increasedateByXDecode(short millennium, stdate date)
{
	for (int i = 0; i < millennium * 1000;i++)
	{
		date = increasedateByoneMillennium(date);
	}
	return date;
}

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















int main()
{
	system("pause>0");
	return 0;
}