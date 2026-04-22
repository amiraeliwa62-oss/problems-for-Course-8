#include<iostream>
#include<string>
using namespace std;

struct stdate {
	int year;
	int month;
	int day;
};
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

stdate readall()
{
	stdate  date;
	date.day = readday();
	date.month = readmonth();
	date.year = readyear();

	return date;
}

bool checkvaliddate(stdate date)
{

	return (date.day == checknumberdayinmonth(date.month, date.year));

}



bool Isvaliddate(stdate date)
{
	if (date.day < 1 || date.day > 31)
	{
		return false;
	}

	if (date.month < 1 || date.month>21)
	{
		return false;
	}

	if (date.month == 2)
	{
		if (IsLeap(date.year))
		{
			if (date.day > 29)
			{
				return false;
			}
		}

		else
		{
			if(date.day > 28)
			return false;
		}
	}

	short dayinmonth = checknumberdayinmonth(date.month, date.year);

	if (date.day > dayinmonth) 
	{
		return false;
	}

	return true;

}


int main()
{
	stdate date = readall();
	
	/*
	
	if (checkvaliddate(date))
	{
		cout << " Yes ,date is a valid date ." << endl;
	}

	else
		cout << " No ,Date is a not valid date" << endl;

	*/


	if (Isvaliddate(date))
	{
		cout << " Yes ,date is a valid date ." << endl;
	}

	else
		cout << " No ,Date is a not valid date" << endl;


	system("pause>0");
	return 0;

}
















