#include<iostream>
#include<string>
using namespace std;
enum encomparedate { Before = -1, Equal = 0, After = 1 };
struct stdate
{
	int year;
	int month;
	int day;
};

struct stperiod
{
	stdate startdate;
	stdate enddate;
};
int readday()
{
	int day = 0;
	cout << "please,enter day :";
	cin >> day;
	return day;

}

int readmonth()
{
	int month = 0;
	cout << "please,enter month :";
	cin >> month;
	return month;

}

int readyear()
{
	int year = 0;
	cout << "please,enter year  :";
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

bool Isleapyear(int year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool IsDate1BEforeDate2(stdate date1, stdate date2)
{
	return(date1.year < date2.year) ? true : (date1.year == date2.year) ? (date1.month < date2.month) ?
		true : (date1.month == date2.month) ? (date1.day < date2.day) : false : false;

}
bool IsDate1equalDate2(stdate date1, stdate date2)
{
	return(date1.year == date2.year) ? (date1.month == date2.month) ?
		(date1.day == date2.day) ? true : false : false : false;
}



bool IsDate1AfterDate2(stdate date1, stdate date2)
{

	return ((!IsDate1BEforeDate2(date1, date2)) && (!IsDate1equalDate2(date1, date2)));

}

encomparedate comparedate(stdate date1, stdate date2)
{
	if (IsDate1BEforeDate2(date1, date2))
	{
		return encomparedate::Before;
	}
	if (IsDate1equalDate2(date1, date2))
	{
		return encomparedate::Equal;
	}
	else
		return encomparedate::After;

}


bool IsOverlapPeriod(stperiod period1, stperiod period2)
{
	if (comparedate(period2.startdate, period1.enddate) == encomparedate::After
		||
		(comparedate(period2.enddate, period1.startdate)) == encomparedate::Before)

		return false;
	else
		return true;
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

	cout << "Enter Period 1 :" << endl;
	cout << endl;
	stperiod period1 = readperiod();

	cout << endl;

	cout << " Enter Period2 :" << endl;
	stperiod period2 = readperiod();

	if (IsOverlapPeriod(period1, period2))
	{
		cout << " \n Yes , Period  Overlap \n";
	}
	else
		cout << " \n No , Period  Overlap \n";


	system("pause > 0 ");
	return 0;


	system("pause>0");
	return 0;
}










