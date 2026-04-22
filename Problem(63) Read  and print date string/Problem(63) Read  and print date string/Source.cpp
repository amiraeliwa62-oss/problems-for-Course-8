#include<iostream>
#include<string>
#include<vector>
using namespace std;
struct stdate {
	int year;
	int month;
	int day;
};

string  readdate()
{
	string date;
	cout << "please,enter Date dd/mm/yyyy ?";
	getline(cin>>ws, date);
	return date;
}
vector<string> splitstring(string s1, string delim)
{
	vector<string>vstring;
	short pos = 0;
	string sword;
	while ((pos=s1.find(delim)) != std::string::npos)
	{
		sword = s1.substr(0, pos);
		if (sword != "")
		{
			vstring.push_back(sword);
		}
		s1.erase(0,pos + delim.length());
	}
	if (s1 != "")
	{
		vstring.push_back(s1);
	}

	return vstring;

}


stdate convert_string_to_date(string s1,string separator="/")
{
	stdate date;
	vector<string>vstring=splitstring(s1, separator);
	date.day = stoi(vstring[0]);
	date.month = stoi(vstring[1]);
	date.year = stoi(vstring[2]);

	return date;
}
 string convert_date_to_string(stdate date,string separator="/")
{

	 string line = "";
	
	 line += to_string( date.day) + separator;

	 line += to_string(date.month) + separator;

	 line += to_string(date.day) ;

	 return line;
}

int main()
{
	string s1 = readdate();

	stdate date = convert_string_to_date(s1, "/");

	cout << "Day :" << date.day << endl;
	cout << "Month :" << date.month<< endl;
	cout << "year:" << date.year << endl;
	cout << endl;

	cout << "you Entered : " << convert_date_to_string(date, "/");


	system("pause>0");
	return 0;
}