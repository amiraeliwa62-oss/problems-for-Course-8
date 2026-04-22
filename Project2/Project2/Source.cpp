#include<iostream>
#include<string>
using namespace std;
short readyear()
{
	short year = 0;
	cout << "please,enter year ?";
	cin >> year;
	return year;
}

short readmonth()
{
	short month = 0;
	cout << "please,enter month ?";
	cin >> month;
	return month;
}

bool checkleapyear(short year)
{
	return ((year % 400 == 0 && year % 4 == 0) || (year % 100 != 0));
}

short NumberofDaysinmonth(short month, short year)
{
	if (month < 1 || month>12)
	{
		return 0;
	}

	int  arrnumberofdays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

	return(month == 2) ? (checkleapyear(year) ? 29 : 28) : arrnumberofdays[month - 1];

}

int Dayofweekorder(short day, short month, short year)
{
	short a = (14 - month) / 12;
	short y = year - a;
	short m = month + (12 * a) - 2;

	return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}


string Monthshortname(short monthnumber)
{
	string monthname[12] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","sep","Oct","Nov","Dec" };

	return  monthname[monthnumber - 1];

}

void printmonthCalender(short month,short year)
{
	int current = Dayofweekorder(1, month, year);  //0 to 6

	int numberofday = NumberofDaysinmonth(month, year);  // 28,29,30,31 

	printf("-----------------------%s--------------------\n\n"
		, Monthshortname(month).c_str());

	printf(" Sun  Mon  tue  Wed  Thu  Fri  Sat \n");

	int i;
	for (i = 0;i < current;i++)
	{
		printf("     ");
    }
	for (int j = 0 ; j < numberofday ; j++)
	{
		printf("%5d",j);

		if (++i == 7)
		{
			i = 0;
			printf("\n");
		}
	}

	printf("\n ______________________________________________\n");
}



int main()
{
	short year = readyear();
	short month = readmonth();

	printmonthCalender( month,  year);


	system("pause>0");
	return 0;

}