#include<iostream>
#include<string>
#include<iomanip>
using namespace std;
short readyear()
{
	short year = 0;
	cout << "please,enter a year ?";
	cin >> year;
	return year;
}

short readMonth()
{
	short Month = 0;
	cout << "Please,enter a Month ?";
	cin >> Month;
	return Month;
}

bool IsLeapyear(short year)  // check leap year or not. 
{

	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}


short Dayofweekorder(short Day, short month, short year)  //to know the order of day in the week.
{
	short a, y, m;
	a = (14 - month) / 12;
	y = year - a;
	m = month + (12 * a) - 2;
	return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}



string Dayshortname(short Dayofweekorder)   //the name of day.
{
	string arrdaynames[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

	return arrdaynames[Dayofweekorder];
}



int numberofDaysInMonth(int month, int year)   //check if day  28 , 29 , 30 ,31 .
{
	if (month < 1 || month>12)
	{
		return 0;
	}

	int numberofDaysinmonth[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return (month == 2) ? (IsLeapyear(year) ? 29 : 28) : numberofDaysinmonth[month - 1];

}

string Monthshortname(short Monthnumber)      //the name of months .
{
	string Month[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","sep","Oct","Nov","Dec" };

	return(Month[Monthnumber - 1]);

}

void printmonthcalender(short month, short year)
{


	int current = Dayofweekorder(1, month, year);  //the order day in week .
	int numberofDay = numberofDaysInMonth(month, year);  //check if day 28, 29 ,30 ,31 .


	printf("\n____________________________%s__________________________\n\n",
		Monthshortname(month).c_str());   //the name of months .


	printf("  Sun  Mon  Tue  Wed  Thu   Fri  Sat\n ");

	int i;

	for (i = 0;i < current;i++)

		printf("     ");

	for (int j = 1;j <= numberofDay;j++)
	{
		printf("%5d ", j);

		if (++i == 7)
		{
			i = 0;
			printf("\n");
		}

	}
	printf("\n--------------------------------------------\n");

}
void printyearcalender(int year)
{
	printf("\n____________________________________\n\n");
	printf("                Calender - %d \n ", year);
	printf("\n____________________________________\n\n");

	for (int i = 0;i < 12;i++)
	{
		printmonthcalender(i, year);

	}
	return;

}




int main()
{
	short year = readyear();
	short month = readMonth();

	printyearcalender(year);

	system("pause > 0");
	return 0;


}