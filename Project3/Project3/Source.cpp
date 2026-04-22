#include<iostream>
#include<string>
using namespace std;
struct stdate
{
	short day;
	short month;
	short year;
};

stdate readfull()
{
	stdate date;
	date.day = readday();
	date.month = readMonth();
	date.year = readyear();
	return date;
}

int readday()
{
	short day = 0;
	cout << "please,enter a day ?";
	cin >> day;
	return day;
}

int readMonth()
{
	short Month = 0;
	cout << "please,enter a Month ?";
	cin >> Month;
	return Month;
}


int readyear()
{
	short year = 0;
	cout << "please,enter a year?";
	cin >> year;
	return year;
}



bool Isleapyear(int year)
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

	return ((month == 2) ? (Isleapyear(year) ? 29 : 28) : daynumberinmonth[month - 1]);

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

void  chekdentalornot(int days, int month, int year)
{

	stdate date1 = readfull();
	stdate date2 = readfull();
	int totalofdays1 = CalculatetotalDaysfromtheBeginingoftheyear(date1.day, date1.month, date1.year);
	int totalofdays2 = CalculatetotalDaysfromtheBeginingoftheyear(date2.day, date2.month, date2.year);

	if (totalofdays1 > totalofdays2)
	{
		cout << " No,Datel 1 is biger than Date 2 " << endl;
	}
	else
		cout << " yes ,Datel 1 is less than Date 2 " << endl;


}

int main()
{
	stdate date;

	chekdentalornot(date.day, date.month, date.year);

	system("pause>0");
	return 0;
}