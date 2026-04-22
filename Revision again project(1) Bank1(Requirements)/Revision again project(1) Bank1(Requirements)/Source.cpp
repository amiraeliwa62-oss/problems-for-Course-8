#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<iomanip>
using namespace std;
const string clientfilename = "clients.txt";

void showmainmenue();

struct sclient 
{

	string Accountnumber;
	string pincode;
	string name;
	string phone;
	double Accountbalance ;

	bool markdelete = false;
};

vector<string> splitstring(string s1, string delim)
{
	vector<string>vstring;

	short pos = 0;
	string sword;
	while ((pos = s1.find(delim)) != std::string::npos)
	{
		sword = s1.substr(0, pos);
		if (sword != "")
		{
			vstring.push_back(sword);

		}
		s1.erase(0, pos + delim.length());
	}
		if (s1 != "")
		{
			vstring.push_back(s1);
		}
	return vstring;
}

sclient   convertlinetorecord(string line, string separator="#//#")
{
	sclient client;
	vector<string>vclient = splitstring(line, separator);

	client.Accountnumber = vclient[0];
	client.pincode = vclient[1];
	client.name = vclient[2];
	client.phone = vclient[3];
	client.Accountbalance = stod(vclient[4]);


	return client;
}


 string convertrecordtoline(sclient client,string separator="#//#")
{
	string stclientrecord;

    stclientrecord+= client.Accountnumber + separator;
	stclientrecord+= client.pincode + separator;
	stclientrecord+= client.name + separator;
	stclientrecord+= client.phone + separator;
	stclientrecord+= to_string(client.Accountbalance);

	return  stclientrecord;
}

 bool clientexistbyaccountnumber(string Accountnumber, string filename)
 {
	 vector<sclient>vclient;
	 fstream myfile;

	 myfile.open(filename, ios::in);

	 if (myfile.is_open())
	 {

		 string line;
		 sclient client;

		 while (getline(myfile, line))
		 {
			 client = convertlinetorecord(line, "#//#");

			 if (client.Accountnumber == Accountnumber)
			 {
				 myfile.close();

				 return true;
			 }
			 vclient.push_back(client);
		 }
		 myfile.close();
	 }

	 return false;
 }

 sclient Readnewclient()
 {
	 sclient client;
	 cout << "Enter Account number ?";

	 getline(cin >> ws, client.Accountnumber);

	 while (clientexistbyaccountnumber(client.Accountnumber, clientfilename))
	 {

		 cout << " \n client with [" << client.Accountnumber << 
			 "] already exists , enter another Account number ? ";
		 getline(cin >> ws, client.Accountnumber);

	 }

	 cout << " Enter Pincode ?";
	 getline(cin, client.pincode);

	 cout << " Enter Name ?";
	 getline(cin, client.name);

	 cout << " Enter Phone ?";
	 getline(cin, client.phone);

	 cout << " Enter AccountBalance ?";
	 cin >> client.Accountbalance;

	 return client;

 }

 vector<sclient> LoadclientDatafromfile(string filename)
 {
	 vector<sclient>vclient;
	 fstream myfile;
	 myfile.open(filename, ios::in);
	 
	 if (myfile.is_open())
	 {
		 string line;

		 sclient client;

		 while (getline(myfile, line))
		 {
			 client = convertlinetorecord(line, "#//#");

			 vclient.push_back(client);
		 }
		 myfile.close();

	 }
	 return vclient;
 }


 void printclientrecordline(sclient client)
 {
	 cout << "|" << setw(15) << left << client.Accountnumber;
	 cout << "|" << setw(10) << left << client.pincode;
	 cout << "|" << setw(40) << left << client.name;
	 cout << "|" << setw(12) << left << client.phone;
	 cout << "|" << setw(12) << left << client.Accountbalance;

 }

 void showallclientsScreen()
 {


	 vector<sclient>vclient = LoadclientDatafromfile(clientfilename);

	 cout << "\n\t\t\t\t\t client list (" << vclient.size() << ") client(s) .";

	 cout << "\n_____________________________________________";
	 cout << "______________________________________________\n" << endl;

	 cout << "| " << left << setw(15) << "Account Number ";
	 cout << "| " << left << setw(10) << "Pincode ";
	 cout << "| " << left << setw(40) << "Name ";
	 cout << "| " << left << setw(12) << "Phone ";
	 cout << "| " << left << setw(12) << "Account Balance";
	
	 cout << "\n_____________________________________________";
	 cout << "______________________________________________\n" << endl;
	
	 if (vclient.size() == 0)
	 {
		 cout << " \t\t\t No Clients Avilable In The System !";
	 }

	 else
	 {

		 for (sclient client : vclient)
		 {
			 printclientrecordline( client);
			 cout << endl;
		 }

		 cout << "\n_____________________________________________";
		 cout << "______________________________________________\n" << endl;
	 }
	 
 }

 void printclientcard(sclient client)
 {
	 cout << "\n The following are the client details:\n";

	 cout << "---------------------------------------------";

	 cout << " \n Account number :" << client.Accountnumber;
	 cout << "\n Pincode :" << client.pincode;
	 cout << " \n Name :" << client.name;
	 cout << "\n Phone :" << client.phone;
	 cout << " \n AccountBalance :" << client.Accountbalance;

	 cout << "---------------------------------------------";

 }

 bool FindclientByAccountnumber(string Accountnumber, vector<sclient> &vclients, sclient& client)
 {
	 for (sclient & C:vclients)
	 {
		 if (C.Accountnumber == Accountnumber)
		 {
			 client = C;
			 return true;
		 }
	 }

	 return false;
 }

 sclient changeclientrecord(string Accountnumber)
 {
	 sclient client;

	 client.Accountnumber = Accountnumber;

	 cout << " please,enter Pincode ?";
	 getline(cin >> ws, client.pincode);

	 cout << " Please,enter Name ?";
	 getline(cin, client.name);

	 cout << " please,enter Phone ?";
	 getline(cin, client.phone);

	 cout << " Please,enter Account Balance ?";
	 cin >> client.Accountbalance;

	 return client;
 }

 bool MarkclientfordeleteByAccountNumber(string Accountnumber, vector<sclient>& vclients)
 {
	 for (sclient& c : vclients)
	 {
		 if (c.Accountnumber == Accountnumber)
		 {
			 c.markdelete = true;

			 return true;
		 }
	 }
	 return false;
 }

 vector<sclient> Saveclientdatetofile(string filename, vector<sclient>&vclients)
 {
	 fstream myfile;
	 myfile.open(filename, ios::out); // write;
	 string line;
	 if (myfile.is_open())
	 {
		 for (sclient& c : vclients)
		 {
			 if (c.markdelete == false)
			 {
				 line = convertrecordtoline(c, "#//#");
				 myfile << line << endl;
			 }
		 }
		 myfile.close();
     }
	 return vclients;
 }

 void Adddatalinetofile(string filenmae, string stdataline)
 {
	 fstream myfile;

	 string dataline;

	 myfile.open(filenmae, ios::out | ios::app);

	 if (myfile.is_open())
	 {

		 myfile << dataline << endl;

		 myfile.close();
	 }
	 
 }

 void addnewclient()
 {
	 sclient client;
	 client = Readnewclient();
	 Adddatalinetofile(clientfilename, convertrecordtoline(client, "#//#"));
 }

 void addnewclients()
 {
	 char addmore = 'Y';
	 do
	 {
		 cout << " Adding New client :\n\n";
		 addnewclient();

		 cout << " \n Client Added Successfully ,do you want to add more clients ?Y/N ?";
		 cin >> addmore;

	 } while (toupper(addmore) ==  'Y');

 }

 bool deleteclientByAccountnumber(string Accountnumber, vector<sclient>& vclients)
 {
	 sclient client;
	 char Answer = 'n';

	 if (FindclientByAccountnumber(Accountnumber, vclients, client))
	 {
		 printclientcard( client);

		 cout << "\n Are you sure you want delete this client ? y/n ?";
		 cin >> Answer;

		 if (Answer == 'y' || Answer == 'Y')
		 {
			 MarkclientfordeleteByAccountNumber(Accountnumber, vclients);
			 Saveclientdatetofile(clientfilename, vclients);

			 //refresh for clients 
			 vclients = LoadclientDatafromfile(clientfilename);

			 cout << " \n\n client Deleted Successfully .";

			 return true;
		 }
	 }
	 else
	 {

		 cout << "\n client with Account number (" << Accountnumber << ") is not found !";
		 return false;
	 }
 }

 
 bool updateclientByAccountnumber(string Accountnumber, vector<sclient>& vclients)
 {
	 sclient client;
	 char Answer = 'n';
	 
	 if (FindclientByAccountnumber(Accountnumber, vclients, client))
	 {
		 printclientcard(client);

		 cout << "\n Are you sure you want delete this client ? y/n ?";
		 cin >> Answer;

		 if (Answer == 'y' || Answer == 'Y')
		 {

			 for (sclient& c : vclients)
			 {
				 if (c.Accountnumber == Accountnumber)
				 {
					 c = changeclientrecord( Accountnumber);
					 break;
				 }
			 }
			 Saveclientdatetofile(clientfilename, vclients);

			 cout << " \n Client Updated Successfully .";

			 return true;
		 }
	 }

	 else
	 {
		 cout << "\n client with Account number (" << Accountnumber << ") is not found !";

		 return false;
	 }
 }


 string readclientAccountnumber()
 {
	 string Accountnumber = "";
	 cout << "\n Please,enter Accountnumber ?";
	 cin >> Accountnumber;
	 return Accountnumber;
 }

 void showDeleteclientScreen()
 {
	 cout << "\n--------------------------------\n";
	 cout << "\t Delete Client Screen ";
	 cout << "\n--------------------------------\n";

	 vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	 string Accountnumber = readclientAccountnumber();
	 deleteclientByAccountnumber(Accountnumber, vclients);
 }

 void showUpdateClientScreen()
 {
	 cout << "\n--------------------------------\n";
	 cout << "\t Update  Client Screen ";
	 cout << "\n--------------------------------\n";
	 vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	 string Accountnumber = readclientAccountnumber();
	 updateclientByAccountnumber(Accountnumber, vclients);
 }

 void  showAddNewClientsScreen()
 {
	 cout << "\n--------------------------------\n";
	 cout << "\t Add New Clients Screen ";
	 cout << "\n--------------------------------\n";
	 
	 addnewclients();
 }

 void  showFindClientsScreen()
 {
	 cout << "\n--------------------------------\n";
	 cout << "\t  Find Clients Screen ";
	 cout << "\n--------------------------------\n";
	 vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	 string Accountnumber = readclientAccountnumber();
	 sclient client;
	 if (FindclientByAccountnumber(Accountnumber, vclients, client))
	 {
		 printclientcard( client);

	 }
	 else
	 {
		 cout << "client With Accountnumber[" << Accountnumber << "] is not found !" << endl;

	 }
 }
 void ShowEndScreen()
 {
	 cout << "\n--------------------------------\n";
	 cout << "\t   Program Ends ";
	 cout << "\n--------------------------------\n";
 }

 enum enMainMenueOptions
 {
	 elistclient = 1, eaddnewclient = 2,
	 edeleteclient = 3, eupdateclient = 4,
	 efindclient = 5, eExit = 6
 };

 void Go_Back_to_main_menue()
 {
	 cout << "\n Press any key to go back to main menue... ";
	 system("pause>0");
	 showmainmenue();
 }


 short ReadMainMenuOption()
 {
	 short choice = 0;
	 cout << " choose what do you want to do ? [1 to 6 ] ?";
	 cin >> choice;
	 return choice;
 }

 void performMainMenueOption(enMainMenueOptions  MainMenueOption)
 {
	 switch (MainMenueOption)
	 {
	 case enMainMenueOptions::elistclient:
	 {
		 system("cls");
		 showallclientsScreen();
		 Go_Back_to_main_menue();
		 break;
	 }
	 case enMainMenueOptions::eaddnewclient:
	 {
		 system("cls");
		 showAddNewClientsScreen();
		 Go_Back_to_main_menue();
		 break;

	 }

	 case enMainMenueOptions::edeleteclient:
	 {
		 system("cls");
		 showDeleteclientScreen();
		 Go_Back_to_main_menue();
		 break;
	 }

	 case enMainMenueOptions::eupdateclient:
	 {
		 system("cls");
		 showUpdateClientScreen();
		 Go_Back_to_main_menue();
		 break;

	 }


	 case enMainMenueOptions::efindclient:
	 {
		 system("cls");
		 showFindClientsScreen();
		 Go_Back_to_main_menue();
		 break;

	 }


	 case  enMainMenueOptions::eExit:
	 {
		 system("cls");
		 ShowEndScreen();
		// Go_Back_to_main_menue();
		 break;
	 }

	 }
 }

 void showmainmenue()
 {
	 system("cls");
	 cout << "=================================================\n";
	 cout << "\t\t Main Menue Screen \n";
	 cout << "=================================================\n";
	 cout << "\t [1] Show Client List . \n";
	 cout << "\t [2] Add New Client .\n";
	 cout << "\t [3] Delete Client .\n";
	 cout << "\t [4] Update Client Info .\n";
	 cout << "\t [5] Find Client .\n";
	 cout << "\t [6] Exit .\n";
	 cout << "=================================================\n";

	 performMainMenueOption((enMainMenueOptions)ReadMainMenuOption());
	 
 }
 int main()
 {
	 showmainmenue();
	 system("pause>0");
	 return 0;
	 
 }
