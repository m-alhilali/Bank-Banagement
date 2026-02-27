#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "MyColor.h";

using namespace std;


class clsShowDeleteClientScreen : protected clsScreen
{
private:

	static void _PrintClientInfo(clsBankClient Client)
	{

		cout << "\n\t Client Card ";
		cout << "\n_____________________________";
		cout << "\nFirstName  : " << Client.FirstName;
		cout << "\nLastName   : " << Client.LastName;
		cout << "\nFull Name  : " << Client.FullName();
		cout << "\nEmail      : " << Client.Email;
		cout << "\nPhone      : " << Client.Phone;
		cout << "\nAcc.Number : " << Client.AccountNumber();
		cout << "\nPassword   : " << Client.PineCode;
		cout << "\nBalance    : " << GREEN << "$ " << Client.Balance << RESET;
		cout << "\n_____________________________\n";
	}

public:
	static void DeleteClient()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pDeleteClient))
		{
			return;
		}
		clsScreen::_DrawScreenHeader("\tDelete Client Screen");
		string AccountNumber = "";
		cout << "Please enter Accountnumber : ";
		AccountNumber = clsInputValidate<string>::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account Number is not found, choose another one : ";
			AccountNumber = clsInputValidate<string>::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		_PrintClientInfo(Client1);

		char Answer; 'Y';
		cout << "\nAre you sure you want to Delete tis client y/n : ";

		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			if (Client1.Delete())
			{
				_PrintClientInfo(Client1);
				cout << "\nClient Delete Successfuly :-)\n";
			}

			else
			{
				cout << "\nError Client Wasn't Deleted :-(\n";
			}
		}

	}


};
