#include<iostream>
#include<String>
using namespace std;

struct stdate {
	short year;
	short Month;
	short day;
};

bool IsDate1EqualDate2(stdate date1, stdate date2)
{

	return (date1.year == date2.year) ? (date1.Month == date2.Month) ? 
		(date1.day == date2.day) ? true : false: false:false;
}
short readday()
{
	short day = 0;
	cout << "please,enter  a Day ?";
	cin >> day;
	return day;
}

short readmonth()
{
	short month = 0;
	cout << "please,enter  a month ?";
	cin >> month;
	return month;
}

short readyear()
{
	short year = 0;
	cout << "please,enter  a year?";
	cin >> year;
	return year;
}

stdate readfulldate()
{
	stdate date;
	date.day = readday();
	date.Month = readmonth();
	date.year = readyear();

	return date;
}




int main()
{
	stdate date1 = readfulldate();

	cout << endl;

	stdate date2= readfulldate();

	if (IsDate1EqualDate2(date1, date2))
	{
		cout << "\n yes ,Date1 is Equal to date2 .";
	}
	else
	{
		cout << "\n No ,Date1 is Not  Equal to date2 .";
	}
	system("pause>0");

	return 0;

}