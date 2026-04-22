#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<iomanip>
using namespace std;
const string clientfilename = "clients.txt";
const string   userfilename = "users.txt";
stuser currentuser;
void showmainmenue();
void ShowTransactionMenu();
void showmanageusersmenue();
bool checkAccessPermission(enmainmenuepermissions  permission);
void login();

struct sclient
{

	string Accountnumber;
	string pincode;
	string name;
	string phone;
	double Accountbalance;

	bool markdelete = false;
};

struct stuser
{
	string username;
	string password;
	int permission = 0;
	bool markfordelete = false;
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

stuser   convertuserlinetorecord(string line, string separator = "#//#")
{
	stuser user;
	vector<string>vuser = splitstring(line, separator);

	user.username = vuser[0];
	user.password = vuser[1];
	user.permission = stoi(vuser[2]);


	return user;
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

string convertuserrecordtoline(stuser user, string separator = "#//#")
{
	string stclientrecord;
	stclientrecord += user.username + separator;
	stclientrecord += user.password + separator;
	stclientrecord += to_string(user.permission);
	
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

bool userexistbyusernme(string username, string filename)
{
	vector<stuser>vuser;
	fstream myfile;

	myfile.open(filename, ios::in);

	if (myfile.is_open())
	{

		string line;
		stuser user;

		while (getline(myfile, line))
		{
			user = convertuserlinetorecord(line, "#//#");

			if ( user.username== username)
			{
				myfile.close();

				return true;
			}
			//vuser.push_back(user);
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


stuser Readnewuser()
{
	stuser user;
	cout << "Enter Account number ?";

	getline(cin >> ws, user.username);

	while (userexistbyusernme(user.username, userfilename))
	{

		cout << " \n client with [" << user.username <<
			"] already exists , enter another Account number ? ";
		getline(cin >> ws, user.username);

	}

	cout << " Enter Password ?";
	getline(cin, user.password);

	user.permission = readpermissiontoset();

	return user;

}


int readpermissiontoset()
{
	int permissions = 0;
	char answer = 'n';

	cout << "\n Do you want to give full access ? y/n ?";
	cin >> answer;

	if (answer == 'y' || answer == 'Y')
	{
		return -1;

	}

	cout << " \n Do you want to give access to : \n";
	cout << " \n Show Client List ?  y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		return permissions += enmainmenuepermissions::plistclients;

	}

	cout << "\n Add new client ? y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{

		return permissions += enmainmenuepermissions::paddnewclient;
	}

	cout << " Delete Client ? y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		return permissions += enmainmenuepermissions::pdeleteclient;

	}

	cout << " Update Client ? y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		return permissions += enmainmenuepermissions::pupdateclient;

	}

	cout << " find Client ? y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		return permissions += enmainmenuepermissions::pfindclient;

	}


	cout << " Transactions  ? y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		return permissions += enmainmenuepermissions::ptransactions;

	}

	cout << " Manage users? y/n ?";
	cin >> answer;
	if (answer == 'y' || answer == 'Y')
	{
		return permissions += enmainmenuepermissions::pmanageusers;

	}

	return permissions;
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

vector<stuser> LoaduserDatafromfile(string filename)
{
	vector<stuser>vuser;
	fstream myfile;
	myfile.open(filename, ios::in);

	if (myfile.is_open())
	{
		string line;

		stuser user;

		while (getline(myfile, line))
		{
			user = convertuserlinetorecord(line, "#//#");

			vuser.push_back(user);
		}
		myfile.close();

	}
	return vuser;
}

void printclientrecordline(sclient client)
{
	cout << "|" << setw(15) << left << client.Accountnumber;
	cout << "|" << setw(10) << left << client.pincode;
	cout << "|" << setw(40) << left << client.name;
	cout << "|" << setw(12) << left << client.phone;
	cout << "|" << setw(12) << left << client.Accountbalance;

}

void printuserrecordline(stuser user)
{
	cout << "|" << setw(15) << left << user.username;
	cout << "|" << setw(10) << left << user.password;
	cout << "|" << setw(40) << left << user.permission;
	

}



void printclientrecordBalanceline(sclient client)
{

	cout << "|" << setw(15) << left << client.Accountnumber;

	cout << "|" << setw(40) << left << client.name;

	cout << "|" << setw(12) << left << client.Accountbalance;
}

void showaccessdeniedmessage()
{
	cout << "\n-----------------------------------------------\n";
	cout << "Access Denied ,\n you don't have permission to do this,\n please conact your admin .";
	cout << "\n-----------------------------------------------\n";





}

bool checkAccessPermission(enmainmenuepermissions  permission)
{
	if (currentuser.permissions == enmainmenuepermissions::eAll)
	{
		return true;
	}
	if ((permission & currentuser.permissions) == permission)
	{
		return true;
	}

	return false;
}



void showallclientsScreen()
{
	// becoue not any user can show clients ,i will make permissions.

	if (!checkAccessPermission(enmainmenuepermissions::plistclients))
	{
		showaccessdeniedmessage();
		return;
	}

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

void showalluserssScreen()
{
	
	vector<stuser>vusers = LoaduserDatafromfile(userfilename);

	cout << "\n\t\t\t\t\t client list (" << vusers.size() << ") client(s) .";

	cout << "\n_____________________________________________";
	cout << "______________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Account Number ";
	cout << "| " << left << setw(10) << "Pincode ";
	cout << "| " << left << setw(40) << "Name ";
	cout << "| " << left << setw(12) << "Phone ";
	cout << "| " << left << setw(12) << "Account Balance";

	cout << "\n_____________________________________________";
	cout << "______________________________________________\n" << endl;

	if (vusers.size() == 0)
	{
		cout << " \t\t\t No Clients Avilable In The System !";
	}

	else
	{

		for ( stuser &user:vusers)
		{
			printuserrecordline(user);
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

void printusercard(stuser user)
{
	cout << "\n The following are the user details:\n";

	cout << "---------------------------------------------";

	cout << " \n User name :" << user.username;
	cout << "\n Password :" << user.password;
	cout << " \n Permissions:" << user.permission;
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


bool FinduserByUsername(string username, vector<stuser>& vusers, stuser& user)
{
	for (stuser U : vusers)
	{
		if (U.username== username)
		{
			user = U;
			return true;
		}
	}

	return false;
}

bool FinduserByUsernameandpassword(string username, string password, stuser& user)
{
	vector<stuser>vusers = LoaduserDatafromfile(userfilename);

	for (stuser U : vusers)
	{
		if (U.username == username && U.password==password)
		{
			user = U;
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

stuser changeuserrecord(string username)
{
	stuser user;

	user.username = username;
	cout << " please,enter username ?";
	getline(cin >> ws, user.username);

	cout << " Please,enter Password ?";
	getline(cin, user.password);
	user.permission = readpermissiontoset();
	
	return user;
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

bool MarkUserfordeleteByUsername(string Username, vector<stuser>& vusers)
{
	for (stuser&U : vusers)
	{
		if (U.username == Username )
		{
			U.markfordelete = true;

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

vector<stuser> SaveUserdatetofile(string filename, vector<stuser>& vusers)
{
	fstream myfile;
	myfile.open(filename, ios::out); // write;
	string line;
	if (myfile.is_open())
	{
		for (stuser& U : vusers)
		{
			if (U.markfordelete == false)
			{
				line = convertuserrecordtoline(U, "#//#");
				myfile << line << endl;
			}
		}
		myfile.close();
	}
	return vusers;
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

void addnewUser()
{
	stuser user;
	user = Readnewuser();
	Adddatalinetofile(clientfilename, convertuserrecordtoline(user, "#//#"));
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

void addnewusers()
{
	char addmore = 'Y';
	do
	{
		cout << " Adding New user :\n\n";
		addnewUser();

		cout << " \n User Added Successfully ,do you want to add more Users ?Y/N ?";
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


bool deleteUserByUsername(string Username, vector<stuser>& vuser)
{
	stuser user;
	char Answer = 'n';

	if (FinduserByUsername( Username, vuser, user))
	{
		printusercard(user);

		cout << "\n Are you sure you want delete this client ? y/n ?";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkUserfordeleteByUsername(Username, vuser);
			SaveUserdatetofile(userfilename, vuser);
			

			//refresh for users
			vuser = LoaduserDatafromfile(userfilename);

			cout << " \n\n user Deleted Successfully .";

			return true;
		}
	}
	else
	{

		cout << "\n user with Account number (" << Username << ") is not found !";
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

bool updateuserByusername(string username, vector<stuser>& vusers)
{
	stuser user;;
	char Answer = 'n';

	if (FinduserByUsername(username, vusers,user))
	{
		printusercard(user);

		cout << "\n Are you sure you want delete this user ? y/n ?";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{

			for (stuser& U : vusers)
			{
				if (U.username == username)
				{
					U = changeuserrecord(username);
					break;
				}
			}
			SaveUserdatetofile(userfilename, vusers);


			cout << " \n User Updated Successfully .";

			return true;
		}
	}

	else
	{
		cout << "\n user with Username (" << username << ") is not found !";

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

string readuserByusername()
{
	string username= "";
	cout << "\n Please,enter username?";
	cin >> username;
	return username;
}

void showListuserssScreen()
{
	showalluserssScreen();
}

void ShowaddNewusersscreen()
{
	cout << "\n--------------------------------\n";
	cout << "\t Add New Users Screen ";
	cout << "\n--------------------------------\n";

	addnewusers();
}
void showDeleteuserScreen()
{
	cout << "\n--------------------------------\n";
	cout << "\t Delete Users Screen ";
	cout << "\n--------------------------------\n";

	vector<stuser>vusers = LoaduserDatafromfile(userfilename);
	string username= readuserByusername();
    deleteUserByUsername(username, vusers);
}

void showUpdateUserScreen()
{
	cout << "\n--------------------------------\n";
	cout << "\t Update  User Screen ";
	cout << "\n--------------------------------\n";
	vector<stuser>vusers = LoaduserDatafromfile(userfilename);
	string username = readuserByusername();
	updateuserByusername(username, vusers);
}

void  showFindUsersScreen()
{


	cout << "\n--------------------------------\n";
	cout << "\t  Find User  Screen ";
	cout << "\n--------------------------------\n";


	vector<stuser>vusers = LoaduserDatafromfile(userfilename);
	string username = readuserByusername();
	stuser user;
	if (FinduserByUsername(username, vusers, user))
	{
		printusercard(user);

	}
	else
	{
		cout << "client With Accountnumber[" << username << "] is not found !" << endl;

	}
}

void showDeleteclientScreen()
{
	

	if (!checkAccessPermission(enmainmenuepermissions::pdeleteclient))
	{
		showaccessdeniedmessage();
		return;
	}

	cout << "\n--------------------------------\n";
	cout << "\t Delete Client Screen ";
	cout << "\n--------------------------------\n";

	vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	string Accountnumber = readclientAccountnumber();
	deleteclientByAccountnumber(Accountnumber, vclients);
}

void showUpdateClientScreen()
{
	if (!checkAccessPermission(enmainmenuepermissions::pupdateclient))
	{
		showaccessdeniedmessage();
		return;
	}

	cout << "\n--------------------------------\n";
	cout << "\t Update  Client Screen ";
	cout << "\n--------------------------------\n";
	vector<sclient>vclients = LoadclientDatafromfile(clientfilename);
	string Accountnumber = readclientAccountnumber();
	updateclientByAccountnumber(Accountnumber, vclients);
}

void  showAddNewClientsScreen()
{

	if (!checkAccessPermission(enmainmenuepermissions::plistclients))
	{
		showaccessdeniedmessage();
		return;
	}

	cout << "\n--------------------------------\n";
	cout << "\t Add New Clients Screen ";
	cout << "\n--------------------------------\n";

	addnewclients();
}

void  showFindClientsScreen()
{
	if (!checkAccessPermission(enmainmenuepermissions::pfindclient))
	{
		showaccessdeniedmessage();
		return;
	}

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
				c.Accountbalance += amount;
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
	int amount= 0;



	while (!FindclientByAccountnumber(Accountnumber, vclients, client))
	{
		cout << "client With Accountnumber[" << Accountnumber << "] is not found !" << endl;

		Accountnumber = readclientAccountnumber();

	}
	printclientcard(client);



	cout << "Please,enter deposit account ?";
	cin >> amount;



	DepositBAlancetoclientByAccountnumber(Accountnumber, amount, vclients);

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

	DepositBAlancetoclientByAccountnumber(Accountnumber, withdraw * -1, vclients);


}


enum enMainMenueOptions
{
	elistclient = 1, eaddnewclient = 2,
	edeleteclient = 3, eupdateclient = 4,
	efindclient = 5, eTransaction = 6,
	eManageusers=7, eExit = 8
	
};

enum entransaction
{
	eDeposit = 1,
	eWithdraw = 2,
	eTotalBalance = 3,
	eMainMenu = 4
};

enum enmanageusersmenueoptions
{
	elistusers = 1,
	eaddnewuser = 2,
	edeleteuser=3,
	eupdateuser=4,
	efinduser=5,
	emainmenue=6

};

enum enmainmenuepermissions 
{
	eAll=-1,
	plistclients=1,
	paddnewclient=2,
	pdeleteclient=4,
	pupdateclient=8,
	pfindclient=16,
	ptransactions=32,
	pmanageusers=64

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

void Go_Back_to_Manage_Uaers_menue()
{
	cout << "\n Press any key to go back to transaction menue... ";
	system("pause>0");
	ShowManageUsersMenu();
}







short ReadMainMenuOption()
{
	short choice = 0;
	cout << " choose what do you want to do ? [1 to 8] ?";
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
short ReadManageUsersMenuOption()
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

	case enMainMenueOptions::eTransaction:
	{
		system("cls");
		ShowTransactionMenu();

		break;

	}
	case enMainMenueOptions::eManageusers:
	{
		system("cls");
		ShowManageUsersMenu();
		break;

	}

	case  enMainMenueOptions::eExit:
	{
		system("cls");
		login();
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
void PerformManageUsersMenueOption(enmanageusersmenueoptions    manageusersmenueoptions)
{
	//elistusers = 1,
		//eaddnewuser = 2,
		//edeleteuser = 3,
		//eupdateuser = 4,
		//efinduser = 5,
		//emainmenue = 6

	switch (manageusersmenueoptions)
	{
	case   enmanageusersmenueoptions::elistusers:
	{
		system("cls");
		showListuserssScreen();
		Go_Back_to_Manage_Uaers_menue();
		break;
	}


	case   enmanageusersmenueoptions::eaddnewuser:
	{
		system("cls");
		ShowaddNewusersscreen();
		Go_Back_to_Manage_Uaers_menue();
		break;
	}


	case   enmanageusersmenueoptions::edeleteuser:
	{
		system("cls");
		showDeleteuserScreen();
		Go_Back_to_Manage_Uaers_menue();
		break;
	}


	case   enmanageusersmenueoptions::eupdateuser:
	{
		system("cls");
		showUpdateUserScreen();
		Go_Back_to_Manage_Uaers_menue();
		break;
	}


	case   enmanageusersmenueoptions::efinduser:
	{
		system("cls");
		showFindUsersScreen();
		Go_Back_to_Manage_Uaers_menue();
		break;
	}


	case   enmanageusersmenueoptions::emainmenue:
	{
		showmainmenue();
	}

	}
}


void ShowTransactionMenu()
{

	if (!checkAccessPermission(enmainmenuepermissions::ptransactions))
	{
		showaccessdeniedmessage();
		return;
	}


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
	cout << "\t [7] Manage Users .\n";
	cout << "\t [8] Exit .\n";
	cout << "=================================================\n";

	performMainMenueOption((enMainMenueOptions)ReadMainMenuOption());

}

void ShowManageUsersMenu()
{
	system("cls");
	cout << "=================================================\n";
	cout << "\t\t Manage Users Menue  Screen \n";
	cout << "=================================================\n";
	cout << "\t [1] List Users . \n";
	cout << "\t [2] Add New Users .\n";
	cout << "\t [3] Delete Users.\n";
	cout << "\t [4] Update Users .\n";
	cout << "\t [5] Find Users .\n";
	cout << "\t [6] Main Menue .\n";
	
	cout << "=================================================\n";

	PerformManageUsersMenueOption((enmanageusersmenueoptions)ReadManageUsersMenuOption());
}


bool loaduserinfo(string username, string password)
{
	if (FinduserByUsernameandpassword(username, password, currentuser))
	{
		return true;
	}
	else
		return false;

}

void  login()
{
	bool loginfaild = false;

	string username, password;

	do
	{
		system("cls");
		cout << "\n-----------------------------------------------\n";
		cout << "\t Login Screen";
		cout << "\n-----------------------------------------------\n";
		if (loginfaild)
		{
			cout << "Invalid Username / Password !\n";
		}

		cout << "Enter Username ?";
		cin >> username;

		cout << "Enter Password ?";
		cin >> password;

		loginfaild = !loaduserinfo(username, password);  // that use function find username and password.


	} while (loginfaild);

		showmainmenue();

}

int main()
{
	login();
	system("pause>0");
	return 0;

}