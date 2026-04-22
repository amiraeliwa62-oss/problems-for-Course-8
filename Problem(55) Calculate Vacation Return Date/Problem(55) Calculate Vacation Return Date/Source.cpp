#include<iostream>
#include<string>
using namespace std;
struct stdate
{
	short year;
	short  month;
	short day;
};
int readyear()
{
	int year;
	cout << "please,enter year  : ";
	cin >> year;
	return year;
}

int readmonth()
{
	int month;
	cout << "please,enter month : ";
	cin >> month;
	return month;
}

int readday()
{
	int day;
	cout << "please,enter day : ";
	cin >> day;
	return day;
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

short dayofweekorder(short day, short month, short year)
{
	short a, y, m;
	a = (14 - month) / 12;
	y = year - a;
	m = month + (12 * a) - 2;
	return (day + y + (y / 4) - (4 / 100) + (y / 400) + ((31 * m) / 12)) % 7;

}
short Dayofwekorder(stdate date)
{
	return  dayofweekorder(date.day, date.month, date.year);

}


string Dayshortname(short Dayofweekorder)
{
	string arrdays[] = { "Sun","Mo","Tue","Wed","Thu","Fri","Sat" };
	return arrdays[Dayofweekorder];


}

bool IsweeekEnd(stdate date)
{
	short day = Dayofwekorder(date);
	return (day == 5 || day == 6);
}

bool Isbusinessday(stdate date)
{
	return !IsweeekEnd(date);
}




stdate calculateReturndate(stdate datefrom ,short Vacationdays)
{
	short weekendcounter = 0;

	while (IsweeekEnd(datefrom))
	{
	        datefrom = IncreaseDateByOneDay(datefrom);
	}

	for (int i = 0 ; i < Vacationdays+ weekendcounter ; i++)
	{
		if (IsweeekEnd(datefrom))
		{
			weekendcounter++;
			datefrom = IncreaseDateByOneDay(datefrom);
		}
	}

	while (IsweeekEnd(datefrom))
	{
		   datefrom = IncreaseDateByOneDay(datefrom);
	}

	return datefrom;
}

int readVacationdays()
{
	int day = 0;
	cout << "please,enter vacation days :";
	cin >> day;
	return day;
}


int main()
{
	cout << "\n Vacation Starts :\n" << endl;
	stdate datefrom = readall();
	
	cout << endl;

	int Vacationdays = readVacationdays();
	
		
	stdate ReturnDate = calculateReturndate(datefrom, Vacationdays);

	cout << "Return Date : " << Dayshortname(Dayofwekorder(ReturnDate)) << " ," << ReturnDate.day
		<< "/" << ReturnDate.month << "/" << ReturnDate.year << endl;
	

	system("pause>0");
	return 0;
}
