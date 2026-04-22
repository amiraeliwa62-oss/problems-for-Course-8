#include<iostream>
#include<string>
using namespace std;
int readnumber()
{
	int year = 0;
	cout << "Please,enter the year" << endl;
	cin >> year;
	return year;
}
bool checkleapyearornot(int year)
{
	if ((year % 100 != 0) && (year % 4 == 0 || year % 400 == 0))
	{
		return true;
	}

	return false;
}

int main()
{

	int year = readnumber();
	if (checkleapyearornot(year))
	{
		cout << " yes [ "<< year <<" ] this is leap year" << endl;

	}

	else
		cout << " No [ "<< year <<" ] this is not leap year" << endl;

	system("pause>0");
	return 0;


}







