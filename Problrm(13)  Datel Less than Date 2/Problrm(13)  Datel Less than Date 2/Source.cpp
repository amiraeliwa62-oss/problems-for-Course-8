#include<iostream>
#include<string>
using namespace std;
struct stdate
{
	short day;
	short month;
	short year;
};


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

stdate readfull()
{
	stdate date;
	date.day = readday();
	date.month = readMonth();
	date.year = readyear();
	return date;
}

bool IsDate1BeforeDate2(stdate date1, stdate date2)
{
return (date1.year < date2.year) ? true : ((date1.year == date2.year) ? (date1.month < date2.month) ?
	true : (date1.month == date2.month) ? date1.day <date2.day : false : false);


}




int main()
{
	stdate date1 = readfull();

	cout << endl;

	stdate date2 = readfull();
	
	if (IsDate1BeforeDate2(date1, date2))
		cout << " \n yes,Datel is less than date2 .";

	else
		cout << " \n No,Datel is Not less than date2 .";

	system("pause>0");
	return 0;
}