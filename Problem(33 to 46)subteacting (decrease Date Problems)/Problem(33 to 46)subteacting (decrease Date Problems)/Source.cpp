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

stdate DecreaseDateByoneDay(stdate date)
{
	if (date.day==1)
	{
		if (date.month=1)
		{
			date.month = 12;
			date.day = 31;
			date.year--;
		}
		else
		{
			date.month--;
			date.day = numberofDayinmonth(date.month, date.year);
		}
	}
	else
	{
		date.day--;
	}

	return date;
}

stdate DecreaseDateByoneweek(stdate date)
{
	for (int i = 0;i < 7;i++)
	{
		date = DecreaseDateByoneDay(date);
	}

	return date;
}

stdate DecreaseDateByXweek(short weeks, stdate date)
{
	for (int i = 0;i < weeks;i++)
	{
		date = DecreaseDateByoneweek(date);
	}
	return date;
}

stdate DecreaseDateByoneMonth(stdate date)
{
	if (date.month == 1)
	{
		date.month = 12;
		date.year--;
	}
	else
	{
		date.month--;
	}
	short numberofdayincurrenttmonth = numberofDayinmonth(date.month, date.year);
	if (date.day > numberofdayincurrenttmonth)
	{
		date.day = numberofdayincurrenttmonth;
	}
	return date;

}
stdate DecreaseDateByXDays(short days, stdate date)
{
	for (int i = 0;i < days;i++)
	{
		date = DecreaseDateByoneDay(date);
	}

	return date;
}
stdate DecreaseDateByXmonths(short months, stdate date)
{

	for (int i = 0;i < months;i++)
	{
		date = DecreaseDateByoneMonth(date);
	}

	return date;

}
stdate Decreasedatebyoneyear(stdate date)
{
	date.year--;
	return date;
}

stdate DecreasedatebyXyear(short years, stdate date)
{
	for (int i = 0;i < years;i++)
	{
		date = Decreasedatebyoneyear(date);
	}
	return date;
}
stdate DecreasedateByXyearfaster(short years, stdate date)
{
	date.year -= years;
	return date;
}

stdate DecreasedateByoneDecode(stdate date)
{
	date.year -= 10;
	return date;

}
stdate DecreasedateByXDecode(short Decods, stdate date)
{
	for (int i = 0; i < Decods * 10;i++)
	{
		date = DecreasedateByoneDecode(date);
	}
	return date;
}

stdate DecreasedateByXDecodefaster(short Decods, stdate date)
{
	date.year -= Decods * 10;
	return date;
}

stdate DecreaseDateByonecentury(stdate date)
{
	date.year -= 100;
	return date;
}

stdate DecreasedateByXcenturyfaster(short century, stdate date)
{
	date.year -= century * 100;
	return date;
}
stdate DEcreasedateByXDecode(short  century, stdate date)
{
	for (int i = 0; i < century * 100;i++)
	{
		date = DecreaseDateByonecentury(date);
	}
	return date;
}

stdate DecreasedateByoneMillennium(stdate date)
{
	date.year -= 1000;
	return date;
}


stdate DecreasedateByXcenturyfaster(short millennium, stdate date)
{
	date.year -= millennium * 1000;
	return date;
}
stdate DecreasedateByXDecode(short millennium, stdate date)
{
	for (int i = 0; i < millennium * 1000;i++)
	{
		date = DecreasedateByoneMillennium(date);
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