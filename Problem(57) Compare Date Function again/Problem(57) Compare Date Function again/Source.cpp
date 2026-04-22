#include<iostream>
#include<string>
using namespace std;
enum endate { Before = -1, equal = 0, After = 1 };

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



bool ISDate1BeforeDate2(stdate date1, stdate date2)
{
	return (date1.year < date2.year) ? true : (date1.year == date2.year) ?
		(date1.month < date2.month) ? true : (date1.month == date2.month) ?
		(date1.day < date2.day) : false : false;
}
bool IsDate1equaldate2(stdate date1, stdate date2)
{
	return(date1.year == date2.year) ? (date1.month == date2.month)
		? (date1.day == date2.day) ? true : false : false : false;

}
bool IsDate1AfterDate2(stdate date1, stdate date2)
{
	return(!ISDate1BeforeDate2(date1, date2) && (!IsDate1equaldate2(date1, date2)));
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

endate comparedates(stdate date1, stdate date2)
{
	if (ISDate1BeforeDate2(date1, date2))
	{
		return endate::Before;
	}
	if (IsDate1equaldate2(date1, date2))
	{
		return endate::equal;
	}

	return  endate::After;
}


int main()
{
	//endate date;
	cout << "Enter Date1:" << endl;
	stdate date1 = readall();
	cout << endl;
	cout << "Enter Date2 :" << endl;
	stdate date2 = readall();

	cout << " \n Compare Result =" << comparedates(date1, date2);


	system("pause>0");
	return 0;
}