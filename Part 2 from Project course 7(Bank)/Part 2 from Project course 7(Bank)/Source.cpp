#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<iomanip>
using namespace std;
const string clientfilename = "clients.txt";

void showmainmenue();
void ShowTransactionMenu();

struct sclient
{

	string Accountnumber;
	string pincode;
	string name;
	string phone;
	double Accountbalance;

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

sclient   convertlinetorecord(string line, string separator = "#//#")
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


string convertrecordtoline(sclient client, string separator = "#//#")
{
	string stclientrecord;

	stclientrecord += client.Accountnumber + separator;
	stclientrecord += client.pincode + separator;
	stclientrecord += client.name + separator;
	stclientrecord += client.phone + separator;
	stclientrecord += to_string(client.Accountbalance);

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

void printclientrecordBalanceline(sclient client)
{

	cout << "|" << setw(15) << left << client.Accountnumber;
	
	cout << "|" << setw(40) << left << client.name;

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
			printclientrecordline(client);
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

bool FindclientByAccountnumber(string Accountnumber, vector<sclient>& vclients, sclient& client)
{
	for (sclient& C : vclients)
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

vector<sclient> Saveclientdatetofile(string filename, vector<sclient>& vclients)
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

	} while (toupper(addmore) == 'Y');

}

bool deleteclientByAccountnumber(string Accountnumber, vector<sclient>& vclients)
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
					c = changeclientrecord(Accountnumber);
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
		printclientcard(client);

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







bool DepositBAlancetoclientByAccountnumber(string Accountnumber, double amount, vector<sclient>& vclients)
{

	char Answer = 'y';
	cout << "Are you Sure you want perform this transaction ?y/n?";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sclient& c : vclients)
		{
			if (c.Accountnumber == Accountnumber)
			{
				client.Accountbalance += depositaccount;
				Saveclientdatetofile(clientfilename, vclients);
				cout << "\n\n Done Successfully .New BAlance is :" << c.Accountbalance;
				return true;
			}

		}

		return false;
	}


}

void  Depositscreen()
{
	cout << "\n--------------------------------\n";
	cout << "\t  Deposit Screen ";
	cout << "\n--------------------------------\n";
	vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	string Accountnumber = readclientAccountnumber();
	sclient client;
	int depositaccount = 0;



	while (!FindclientByAccountnumber(Accountnumber, vclients, client))
	{
		cout << "client With Accountnumber[" << Accountnumber << "] is not found !" << endl;

		Accountnumber = readclientAccountnumber();

	}
	printclientcard(client);



	cout << "Please,enter deposit account ?";
	cin >> depositaccount;


	
	DepositBAlancetoclientByAccountnumber(Accountnumber,  amount, vclients);
		
}
void showBAlancelist()
{
	vector<sclient>vclient = LoadclientDatafromfile(clientfilename);

	cout << "\n\t\t\t\t\t Balance list (" << vclient.size() << ") client(s) .";

	cout << "\n_____________________________________________";
	cout << "______________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Account Number ";
	cout << "| " << left << setw(40) << "Name ";
	cout << "| " << left << setw(12) << "Account Balance";

	cout << "\n_____________________________________________";
	cout << "______________________________________________\n" << endl;

	double totalBalances = 0;
	if (vclient.size() == 0)
	{
		cout << " \t\t\t No Clients Avilable In The System !";
	}

	else
	{

		for (sclient client : vclient)
		{
			
			printclientrecordBalanceline(client);
			totalBalances += client.Accountbalance;
			cout << endl;
		}

		cout << "\n_____________________________________________";
		cout << "______________________________________________\n" << endl;

		cout << "\t\t\t\t\t    total Balances = " << totalBalances;

	}
}

void showWithdrawscreen()
{

	cout << "\n--------------------------------\n";
	cout << "\t  Withdraw Screen ";
	cout << "\n--------------------------------\n";
	vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	string Accountnumber = readclientAccountnumber();
	sclient client;


	while (!FindclientByAccountnumber(Accountnumber, vclients, client))
	{
		cout << "client With Accountnumber[" << Accountnumber << "] is not found !" << endl;

		Accountnumber = readclientAccountnumber();

	}
	printclientcard(client);




	int withdraw = 0;
	cout << "please,enter Withdraw amount?";
	cin >> withdraw;

	while (withdraw > client.Accountbalance)
	{
		cout << " Amount Exceeds the balance ,you can withdraw up to "
			<< client.Accountbalance << "please,enter  Withdraw amount?";
		cin >> withdraw;


	}

	DepositBAlancetoclientByAccountnumber(Accountnumber, amount * -1, vclients);


}


enum enMainMenueOptions
{
	elistclient = 1, eaddnewclient = 2,
	edeleteclient = 3, eupdateclient = 4,
	efindclient = 5, eTransaction=6,
	eExit = 7
};

enum entransaction
{
	eDeposit = 1,
	eWithdraw = 2,
	eTotalBalance = 3,
	eMainMenu = 4
};


void Go_Back_to_main_menue()
{
	cout << "\n Press any key to go back to main menue... ";
	system("pause>0");
	showmainmenue();
}

void Go_Back_to_Transaction_menue()
{
	cout << "\n Press any key to go back to transaction menue... ";
	system("pause>0");
	ShowTransactionMenu();
}





short ReadMainMenuOption()
{
	short choice = 0;
	cout << " choose what do you want to do ? [1 to 7 ] ?";
	cin >> choice;
	return choice;
}

short ReadTransactionMenuOption()
{
	short choice = 0;
	cout << " choose what do you want to do ? [1 to 4 ] ?";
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
	
	case enMainMenueOptions::eTransaction:
	{
		system("cls");
		ShowTransactionMenu();
		
		break;

	}

	case  enMainMenueOptions::eExit:
	{
		system("cls");
		ShowEndScreen();
		break;
	}

	}
}

void PerformTransactionMenuOption(entransaction  transaction)
{
	switch (transaction)
	{
	case entransaction::eDeposit:
	{
		system("cls");
		Depositscreen();
		Go_Back_to_Transaction_menue();
	}

	case entransaction::eWithdraw:
	{
		system("cls");
		showWithdrawscreen();
		Go_Back_to_Transaction_menue();
	}

	case entransaction::eTotalBalance:
	{
		system("cls");
		showBAlancelist();
		Go_Back_to_Transaction_menue();
	}

	case entransaction::eMainMenu:
	{
		system("cls");
		showmainmenue();
	}
	}

}


void ShowTransactionMenu()
{
	system("cls");
	cout << "=================================================\n";
	cout << "\t\t Transaction Menue Screen \n";
	cout << "=================================================\n";
	cout << "\t [1] Deposit screen . \n";
	cout << "\t [2] Withdraw screen .\n";
	cout << "\t [3] Total Balance .\n";
	cout << "\t [4] Main Menu .\n";
	cout << "=================================================\n";

	PerformTransactionMenuOption((entransaction)ReadTransactionMenuOption());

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
	cout << "\t [6] Transactions .\n";
	cout << "\t [7] Exit .\n";
	cout << "=================================================\n";

	performMainMenueOption((enMainMenueOptions)ReadMainMenuOption());

}



int main()
{
	showmainmenue();
	system("pause>0");
	return 0;

}