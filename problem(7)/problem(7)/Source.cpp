#include<iostream>
#include<string>
using namespace std;
short Dayofweekorder(short Day, short month, short year)
{
	short a, y, m;
	a = (14 - month) / 12;
	y = year - a;
	m = month + (12 * a) - 2;
	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12))% 7;
}

string Dayshortname(short Dayofweekorder)
{
	string arrdaynames[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

	return arrdaynames[Dayofweekorder  ];
}

short Readday()
{
	short Day = 0;
	cout << " \n Please,enter a Day ?";
	cin >> Day;
	return Day;
}

short Readmonth()
{
	short Month = 0;
	cout << "please,enter Month ?";
	cin >> Month;
	return Month;
}

short readyear()
{
	short year = 0;
	cout << "\n please,enter a year ?";
	cin >> year;
	return year;
}

int main()
{
	short Year = readyear();

	short Month = Readmonth();

	short Day = Readday();

	short Theorderday= Dayofweekorder(Day, Month, Year);

	cout << "\n Date :" << Day << "/" << Month << "/" << Year;
	cout << "\n Day Order :" << Theorderday;
	cout << "\n Day Name :" << Dayshortname(Dayofweekorder(Day, Month, Year));

	system("pause>0");
	return 0;


}








