#include<iostream>
#include<string>
using namespace std;

string numbertotext(int number)
{
	if (number == 0)
	{
		return "";
	}
	if (number >= 1 && number <= 19)
	{
		string arr[] = { "","one","two","three","four","five","six","seven","Eight","Nine",
								"ten","Eleven","Twelve","Thirteen","fourteen","fifteen",
										   "sixteen","seventeen","Eigthteen","Nineteen" };

		return arr[number] + " ";
	}

	if (number >= 20 && number <= 99)
	{
		string arr[] = { "","","Twentey","Thirty","forty","fifty","sixty","seventy","Eighty","Ninety" };

		return arr[number / 10] + " "+ numbertotext( number % 10);
	}

	if (number >= 100 && number <= 199)
	{

		return "One Hundred" + numbertotext(number % 100);
	}

	if (number >= 200 && number <= 999)
	{
		return numbertotext(number / 100) + "Hundreds " + numbertotext(number % 100);
	}

	if (number >= 1000 && number <= 1999)
	{
		return "one Thousand " + numbertotext(number % 1000);
	}

	if (number >= 2000 && number <= 999999)
	{
		return  numbertotext(number /1000)+ "Thousands " + numbertotext(number % 1000);
	}

	if (number >= 10000 && number <= 1999999)
	{
		return "one million" + numbertotext(number % 1000000);
	}

	if (number >= 2000000 && number <= 999999999)
	{
        return numbertotext(number / 1000000)   +"millions "+ numbertotext(number % 1000000);

	}

	if (number >= 1000000000 && number <= 1999999999)
	{
		return "one Billion "+ numbertotext(number % 1000000000);

	}

	else
	{
		return numbertotext(number / 1000000000) + "Billions" + numbertotext(number % 1000000000);
	}
}
int readnumber()
{

	int number = 0;
	cout << "Enetr a number ?";
	cin >> number;
	return number;

}

int main()
{

	cout<<numbertotext(readnumber())<<endl;


	system("pause>0");
	return 0;
}