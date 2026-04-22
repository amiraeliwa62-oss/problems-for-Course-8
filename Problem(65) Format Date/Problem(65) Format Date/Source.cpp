#include<iostream>
#include<string>
#include<vector>
using namespace std;
struct stdate
{
	int year;
	int month;
	int day;
};

string  readingdate(string message)
{
	string datestring;
	cout << message;
	getline(cin >> ws, datestring);
	return datestring;
}

vector<string> splitstring(string s1, string separator)
{
	short pos = 0;
	string sword;

	vector<string>vstring;
	while ((pos = s1.find(separator)) != std::string::npos)
	{
		sword = s1.substr(0, pos);
		if (sword != "")
		{
			vstring.push_back(sword);
		}
		s1.erase(0, pos + separator.length());
	}
	if (s1 != "")
	{
		vstring.push_back(s1);
	}
	return vstring;
}

stdate  stringtodate(string datestring, string separator = "/")
{
	stdate date;
	vector<string>vstring = splitstring(datestring, "/");
	date.day = stoi(vstring[0]);
	date.month = stoi(vstring[1]);
	date.year = stoi(vstring[2]);

	return date;
}

string Replacewordinstring(string s1, string stringtoreplace, string replaceto)
{
	short pos = s1.find(stringtoreplace);

	while (pos != std::string::npos)
	{
		s1 = s1.replace(pos, stringtoreplace.length(), replaceto);

	    pos = s1.find(stringtoreplace);
	}


	return s1;

}
string formatdate(stdate date, string dateformat = "dd/mm/yyyy")
{
	string formatdatestring = "";
	formatdatestring = Replacewordinstring(dateformat, "dd", to_string(date.day));

	formatdatestring = Replacewordinstring(formatdatestring, "mm", to_string(date.month));

	formatdatestring = Replacewordinstring(formatdatestring, "yyyy", to_string(date.year));


	return formatdatestring;
}

int main()
{
	string datestring = readingdate("\n Please,Enter date dd/mm/yyyy : ");

	stdate date = stringtodate(datestring, "/");

	cout << "\n" << formatdate(date);

	cout << "\n" << formatdate(date, "yyyy/dd/mm") << "\n";

	cout << "\n" << formatdate(date, "mm/dd/yyyy") << "\n";

	cout << "\n" << formatdate(date, "mm-dd-yyyy") << "\n";

	cout << "\n" << formatdate(date, "dd-mm-yyyy") << "\n";

	cout << "\n" << formatdate(date, "Day:dd ,Month:mm ,year:yyyy") << "\n";

	system("pause>0");
	return 0;
}